#!/usr/bin/env python3
"""Remove codegen workarounds that no longer affect the output bytes.

For every registered overlay source file it tries to drop register pins
(`register T x __asm__("$N")`), empty asm barriers (`__asm__("" ...)`) and
`volatile` qualifiers used only to steer ee-gcc, one at a time, and keeps a
change only when every container the file is linked into still matches the
original bytes (.text and .rodata). DEBT comments that described a removed
workaround are dropped with it.

Runs inside the ffx-decomp image (uses the same toolchain as
overlays/verify_overlays.py):
    python3 tools/dehack.py [--jobs N] [--only SUBSTR] [--dry-run]
"""
import json, os, re, subprocess, sys, tempfile, shutil
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "overlays"))
os.chdir(ROOT)
import verify_overlays as vo  # noqa: E402

BASE = vo.BASE
CC = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
FUNCS = vo.load_funcs_txt()
ORIG = {}

PIN = re.compile(r'register\s+([^;=()]*?)\s*__asm__\s*\(\s*"\$?\w+"\s*\)')
BAR = re.compile(r'__asm__\s*(?:__volatile__|volatile)?\s*\(\s*""\s*(?::[^;]*)?\)\s*;')
LV = r'(?:\(\s*\(\s*[\w\s]+\*\s*\)\s*\w+\s*\)|[A-Za-z_]\w*)(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\[[^\]\[]+\])*'
VOLCAST = re.compile(r'\*\s*\(\s*[\w\s\*]*?\bvolatile\b[\w\s\*]*?\*\s*\)\s*&\s*(?:\(\s*(?P<p>' + LV + r')\s*\)|(?P<q>' + LV + r'))(?![\w\[(]|\s*(?:->|\.))')
VOL = re.compile(r'\bvolatile\b')
REORDER = "--reorder" in sys.argv
STRICT_VOL = False  # src/: only `*(volatile T *)&object` casts and non-pointer locals (never MMIO pointers)
NONPTR_DECL = re.compile(r'^\s*volatile\s+[A-Za-z_][\w ]*?\s+[A-Za-z_]\w*\s*(=|;)')
HW = re.compile(r'0x1[0-9A-Fa-f]{7}|0x7000|D_1[0-9A-Fa-f]{7}')
DEBT_INLINE = re.compile(r'\s*/\*\s*DEBT\((?:REG|FAKE|ORDER|CSE|CODEGEN)\)(?:[^*]|\*(?!/))*\*/')
DEBT_LINE = re.compile(r'^\s*/\*\s*DEBT\((?:REG|FAKE|ORDER|CSE|CODEGEN)\)(?:[^*]|\*(?!/))*\*/\s*$')


def hacky(line):
    return bool(PIN.search(line) or BAR.search(line) or
                (VOL.search(line) and "asm" not in line and not HW.search(line)))


def candidates(lines):
    """(line index, kind, start, end, replacement) for every removable workaround."""
    out = []
    for i, l in enumerate(lines):
        code = l.split("/*")[0] if "/*" in l and "DEBT" in l else l
        for m in PIN.finditer(code):
            out.append((i, "pin", m.start(), m.end(), m.group(1)))
        for m in BAR.finditer(code):
            out.append((i, "bar", m.start(), m.end(), ""))
        if "asm" in code or HW.search(code) or "typedef" in code:
            continue
        for m in VOL.finditer(code):
            # prefer dropping a whole `*(volatile T *)&lvalue` cast, fall back to the qualifier
            full = None
            for c in VOLCAST.finditer(code):
                if c.start() <= m.start() < c.end():
                    full = (c.start(), c.end(), c.group('p') or c.group('q'))
            if STRICT_VOL and full is None and not NONPTR_DECL.match(code):
                continue
            if STRICT_VOL and full is not None:
                pass
            a, b = m.start(), m.end()
            while b < len(code) and code[b] == " ":
                b += 1
            out.append((i, "vol", a, b, "", full))
    return out


def apply(lines, cand, use_full=False):
    i, kind, a, b, rep = cand[:5]
    l = lines[i]
    if use_full:
        a, b, rep = cand[5]
    new = l[:a] + rep + l[b:]
    new = re.sub(r"\*\s+\*", "**", new)
    if kind == "bar" and not new.split("/*")[0].strip():
        new = None  # the barrier was alone on its line
    out = list(lines)
    out[i] = new
    return out


def tidy(orig, lines):
    """Drop removed lines and DEBT comments that only described a removed workaround."""
    res = []
    n = len(lines)
    for i, l in enumerate(lines):
        if l is None:
            # a standalone DEBT comment right above a deleted barrier goes too
            if res and DEBT_LINE.match(res[-1]) and (i + 1 >= n or lines[i + 1] is None or not hacky(lines[i + 1] or "")):
                res.pop()
            continue
        if l != orig[i] and hacky(orig[i]) and not hacky(l):
            l = DEBT_INLINE.sub("", l).rstrip()
            if res and DEBT_LINE.match(res[-1]):
                nxt = next((x for x in lines[i + 1:] if x is not None), "")
                if not hacky(nxt):
                    res.pop()
        res.append(l)
    return res


def check(unit_list, path_text, src, workdir):
    """Compile `path_text` as `src` for each unit; True if every layout matches."""
    tmp = src.parent / f".dehack_{os.getpid()}_{src.name}"
    tmp.write_text(path_text)
    try:
        for unit in unit_list:
            obj = workdir / "u.o"
            r = subprocess.run([unit.get("cc", CC), "-c", *unit.get("cflags", ["-O2"]), "-G0", "-g0",
                                "-Iinclude", "-Ioverlays", str(tmp), "-o", str(obj)],
                               capture_output=True)
            if r.returncode:
                return False
            subprocess.run(["mipsel-linux-gnu-objcopy", str(obj), str(obj)], check=True)
            und = subprocess.run(["mipsel-linux-gnu-nm", "-u", str(obj)], check=True,
                                 capture_output=True, text=True).stdout.split()
            resident = {}
            for name in und:
                if name != "U":
                    a = vo.resident_symbol(name, FUNCS)
                    if a is not None:
                        resident[name] = a
            seen = {}
            for item in vo.unit_layouts(unit):
                cid, ts, te = item["cid"], item["text_start"], item["text_end"]
                rs = item.get("rodata_start", unit.get("rodata_start"))
                key = (ts, te, rs, tuple(sorted(item["syms"].items())))
                if key not in seen:
                    syms = {**vo.RESIDENT_SYMS, **resident, **item["syms"]}
                    ro = f"    . = 0x{rs:08x};\n    .rodata : {{ {obj}(.rodata) }}\n" if rs is not None else ""
                    (workdir / "u.ld").write_text(
                        "SECTIONS\n{\n" f"    . = 0x{ts:08x};\n    .text : {{ {obj}(.text) }}\n{ro}"
                        "    /DISCARD/ : { *(*) }\n}\n" + "\n".join(f"{k} = 0x{v:08x};" for k, v in sorted(syms.items())) + "\n")
                    r = subprocess.run(["mipsel-linux-gnu-ld", "-EL", "-T", str(workdir / "u.ld"), "-o", str(workdir / "u.elf")],
                                       capture_output=True)
                    if r.returncode:
                        return False
                    subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", str(workdir / "u.elf"),
                                    str(workdir / "t.bin")], check=True)
                    rob = None
                    if rs is not None:
                        subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", str(workdir / "u.elf"),
                                        str(workdir / "r.bin")], check=True)
                        rob = (workdir / "r.bin").read_bytes()
                    seen[key] = ((workdir / "t.bin").read_bytes(), rob)
                text, rob = seen[key]
                if cid not in ORIG:
                    ORIG[cid] = (ROOT / "build/overlay-audit" / f"overlay-group11-file{cid:05d}.bin").read_bytes()
                orig = ORIG[cid]
                if text != orig[ts - BASE:te - BASE]:
                    return False
                if rob is not None and orig[rs - BASE:rs - BASE + len(rob)] != rob:
                    return False
        return True
    finally:
        tmp.unlink(missing_ok=True)


def _func_ranges(lines):
    import degoto
    dep = degoto.depths(lines)
    return degoto.functions(lines, dep)


def _var(lines, c):
    l = lines[c[0]]
    seg = l[c[2]:c[3]]
    if c[1] == "pin":
        m = re.search(r"([A-Za-z_]\w*)\s*$", c[4])
        return m.group(1) if m else None
    if c[1] == "bar":
        v = re.findall(r'"[+=]?[rfl]"\s*\(\s*([A-Za-z_]\w*)', seg)
        return v[0] if v else None
    m = re.search(r"&\s*\(?\s*([A-Za-z_]\w*)", l[c[2]:])
    return m.group(1) if m else None


def _apply_group(cur, orig, group):
    trial = list(cur)
    for c in sorted(group, key=lambda c: (c[0], -c[2])):
        if trial[c[0]] is None or trial[c[0]][c[2]:c[3]] != orig[c[0]][c[2]:c[3]]:
            return None
        trial = apply(trial, c)
    return trial


LAST_FINAL = {}
DECL = re.compile(r"^(\s*)(?!return\b|goto\b|case\b|else\b|do\b)(?:(?:const|unsigned|signed|struct|union|register|static)\s+)*"
                  r"[A-Za-z_]\w*[\s\*]+\**[A-Za-z_]\w*\s*(?:\[[^\]]*\])?\s*(?:=\s*([^;]+))?;\s*(?:/\*.*\*/)?\s*$")
CONST_INIT = re.compile(r"^\s*-?\s*(?:0[xX][0-9A-Fa-f]+[uUlL]*|\d+(?:\.\d*)?[fFuUlL]*|'.')\s*$")


def reorder_variants(trial, i):
    """Move declaration line i to every other slot of its declaration block."""
    m = DECL.match(trial[i] or "")
    if not m or (m.group(2) and not CONST_INIT.match(m.group(2))):
        return []
    ind = m.group(1)
    def ok(j):
        l = trial[j]
        mm = l is not None and DECL.match(l)
        return bool(mm) and mm.group(1) == ind and not hacky(l) and "DEBT(" not in l
    a = i
    while a - 1 >= 0 and ok(a - 1):
        a -= 1
    b = i
    while b + 1 < len(trial) and ok(b + 1):
        b += 1
    out = []
    line = trial[i]
    for k in range(a, b + 1):
        if k == i:
            continue
        v = list(trial)
        del v[i]
        v.insert(k, line)
        out.append(v)
    return out[:10]


def work(job):
    src, unit_list, dry = job
    src = Path(src)
    wd = Path(tempfile.mkdtemp(prefix="dehack-"))
    try:
        text = src.read_text()
        orig = text.split("\n")
        if not check(unit_list, text, src, wd):
            return (str(src), "baseline-fail", 0, {})
        cur = list(orig)
        cands = candidates(cur)
        if not cands:
            return (str(src), "none", 0, {})
        removed = {"pin": 0, "bar": 0, "vol": 0}
        # quick win: everything at once
        allc = list(cur)
        for c in sorted(cands, key=lambda c: (c[0], -c[2])):
            if allc[c[0]] is not None:
                allc = apply(allc, c)
        if check(unit_list, "\n".join(x for x in tidy(orig, allc)), src, wd):
            cur = allc
            for c in cands:
                removed[c[1]] += 1
        else:
            # groups first: every workaround of a function, then those naming one variable
            gone = set()
            groups = []
            for fs, fe in _func_ranges(orig):
                g = [c for c in cands if fs <= c[0] <= fe]
                if len(g) > 1:
                    groups.append(g)
                byvar = {}
                for c in g:
                    v = _var(orig, c)
                    if v:
                        byvar.setdefault(v, []).append(c)
                groups += [x for x in byvar.values() if len(x) > 1]
            for g in groups:
                g = [c for c in g if id(c) not in gone]
                if len(g) < 2:
                    continue
                trial = _apply_group(cur, orig, g)
                if trial is not None and check(unit_list, "\n".join(tidy(orig, trial)), src, wd):
                    cur = trial
                    for c in g:
                        gone.add(id(c))
                        removed[c[1]] += 1
            # then one by one, right to left inside a line so earlier offsets stay valid
            for c in sorted(cands, key=lambda c: (c[0], -c[2])):
                if id(c) in gone:
                    continue
                if cur[c[0]] is None:
                    continue
                l = cur[c[0]]
                # offsets refer to the original line; skip if the line already changed right of it
                if l[c[2]:c[3]] != orig[c[0]][c[2]:c[3]]:
                    continue
                tries = []
                if c[1] == "vol" and c[5] is not None and l[c[5][0]:c[5][1]] == orig[c[0]][c[5][0]:c[5][1]]:
                    tries.append(True)
                tries.append(False)
                for full in tries:
                    trial = apply(cur, c, full)
                    if check(unit_list, "\n".join(x for x in tidy(orig, trial) if True), src, wd):
                        cur = trial
                        removed[c[1]] += 1
                        break
                else:
                    if c[1] == "pin" and REORDER:
                        base = list(trial)
                        if base[c[0]] is not None:
                            base[c[0]] = DEBT_INLINE.sub("", base[c[0]]).rstrip()
                        for v in reorder_variants(base, c[0]):
                            if check(unit_list, "\n".join(tidy(orig, v)), src, wd):
                                cur = v
                                removed["pin"] += 1
                                break
        if sum(removed.values()) == 0:
            return (str(src), "kept", 0, removed)
        final = "\n".join(tidy(orig, cur))
        if not check(unit_list, final, src, wd):
            return (str(src), "final-fail", 0, removed)
        if not dry:
            src.write_text(final)
        else:
            LAST_FINAL[str(src)] = final
        return (str(src), "ok", sum(removed.values()), removed)
    except Exception as e:  # keep going on odd files
        return (str(src), f"error {e!r}", 0, {})
    finally:
        shutil.rmtree(wd, True)


def verify_one(job):
    src, unit_list = job
    wd = Path(tempfile.mkdtemp(prefix="dehack-"))
    try:
        p = ROOT / src
        return (src, check(unit_list, p.read_text(), p, wd))
    except Exception as e:
        return (src, False)
    finally:
        shutil.rmtree(wd, True)


def units_by_src():
    by_src = {}
    for u in vo.OVERLAY_UNITS:
        by_src.setdefault(u["src"], []).append(u)
    return by_src


def includers():
    """file -> set of unit srcs that #include it (transitively)."""
    direct = {}
    files = list(ROOT.glob("overlays/**/*.c")) + list(ROOT.glob("overlays/**/*.h")) + list(ROOT.glob("include/**/*.h"))
    for p in files:
        for inc in re.findall(r'#include\s+"([^"]+)"', p.read_text(errors="replace")):
            for base in (p.parent, ROOT / "overlays", ROOT / "include"):
                q = (base / inc)
                if q.exists():
                    direct.setdefault(q.resolve(), set()).add(p.resolve())
                    break
    by_src = units_by_src()
    out = {}
    for s in by_src:
        seen, stack = set(), [(ROOT / s).resolve()]
        while stack:
            x = stack.pop()
            if x in seen:
                continue
            seen.add(x)
            # x includes ...: walk forward instead
        out[s] = seen
    return direct


def main():
    if "--shared" in sys.argv:
        return shared_main(int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count())
    if "--verify" in sys.argv:
        jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count()
        lst = [l.strip() for l in open(sys.argv[sys.argv.index("--verify") + 1]) if l.strip()]
        by_src = units_by_src()
        todo = [(s, by_src[s]) for s in lst if s in by_src]
        print(f"verifying {len(todo)} sources ({len(lst) - len(todo)} not registered units)", flush=True)
        bad = 0
        with Pool(jobs) as pool:
            for src, ok in pool.imap_unordered(verify_one, todo):
                if not ok:
                    bad += 1
                    print("FAIL", src, flush=True)
        print("VERIFY DONE", len(todo) - bad, "ok", bad, "fail", flush=True)
        return
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count()
    only = sys.argv[sys.argv.index("--only") + 1] if "--only" in sys.argv else ""
    dry = "--dry-run" in sys.argv
    by_src = {}
    for u in vo.OVERLAY_UNITS:
        by_src.setdefault(u["src"], []).append(u)
    # files #included by other sources are shared text: leave them alone
    included = set()
    for p in list(ROOT.glob("overlays/**/*.c")) + list(ROOT.glob("overlays/**/*.h")):
        for inc in re.findall(r'#include\s+"([^"]+\.c)"', p.read_text(errors="replace")):
            included.add((p.parent / inc).resolve())
    todo = []
    for s, us in sorted(by_src.items()):
        p = (ROOT / s)
        if only and only not in s:
            continue
        if p.resolve() in included:
            continue
        t = p.read_text(errors="replace")
        if any(PIN.search(l) or BAR.search(l) or VOL.search(l) for l in t.split("\n")):
            todo.append((s, us, dry))
    print(f"{len(todo)} files with workarounds", flush=True)
    tot = {"pin": 0, "bar": 0, "vol": 0}
    with Pool(jobs) as pool:
        for src, status, n, rem in pool.imap_unordered(work, todo):
            for k, v in rem.items():
                if status == "ok":
                    tot[k] += v
            print(f"{status:14} {n:4} {src} {rem}", flush=True)
    print("TOTAL removed", tot, flush=True)



def shared_main(jobs):
    """Workarounds in headers and .inc.c files: edit in place, verify every unit that includes them."""
    by_src = units_by_src()

    def incs(f):
        out = []
        for inc in re.findall(r'#include\s+"([^"]+)"', Path(f).read_text(errors="replace")):
            for base in (Path(f).parent, ROOT / "overlays", ROOT / "include"):
                q = (base / inc)
                if q.exists():
                    out.append(str(q.resolve().relative_to(ROOT)))
                    break
        return out
    users = {}
    for s in by_src:
        seen, st = set(), [s]
        while st:
            x = st.pop()
            if x in seen:
                continue
            seen.add(x)
            st += incs(x)
        for x in seen - {s}:
            users.setdefault(x, set()).add(s)
    shared = sorted(f for f in users if f.startswith("overlays/") and
                    any(PIN.search(l) or BAR.search(l) or VOL.search(l) for l in Path(f).read_text(errors="replace").split("\n")))
    print(f"{len(shared)} shared files with workarounds", flush=True)
    global check
    pool = Pool(jobs)
    tot = 0
    for f in shared:
        us = sorted(users[f])
        path = ROOT / f
        orig_text = path.read_text()

        def chk(_u, text, _p, _wd, path=path, us=us, orig_text=orig_text):
            path.write_text(text)
            try:
                res = pool.map(verify_one, [(s, by_src[s]) for s in us])
                return all(ok for _, ok in res)
            finally:
                path.write_text(orig_text)
        check = chk
        src, status, n, rem = work((f, [], True))
        if status == "ok":
            path.write_text(LAST_FINAL[f])
        print(f"{status:14} {n:4} {f} users={len(us)} {rem}", flush=True)
        tot += n if status == "ok" else 0
    print("TOTAL removed", tot, flush=True)


if __name__ == "__main__":
    main()
