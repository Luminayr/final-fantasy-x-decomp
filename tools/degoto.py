#!/usr/bin/env python3
"""Rewrite simple `goto` patterns as structured C when the bytes stay identical.

Patterns, each only when its label is used by exactly one goto in the function and the
statements involved contain no labels:
  skip     `if (c) goto L;  S...  L:`            ->  `if (!(c)) { S... }`
  loop     `L:  S...  if (c) goto L;`            ->  `do { S... } while (c);`
  next     `goto L;  L:`                          ->  (both removed)
  else     `if (c) { ... goto L; }  T...  L:`     ->  `if (c) { ... } else { T... }`
Every rewrite is compiled and compared byte for byte (overlays: every container the unit
is linked into; src/: the object built from the committed source) and kept only if it matches.

usage (inside the ffx-decomp image): python3 tools/degoto.py overlays|src [--jobs N] [--only S]
"""
import os, re, sys, tempfile, shutil
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
sys.path.insert(0, str(ROOT / "tools"))
import dehack as dh  # noqa: E402
from tidy_negations import negate, balanced

GOTO = re.compile(r"\bgoto\s+([A-Za-z_]\w*)\s*;")
LABEL = re.compile(r"^(\s*)([A-Za-z_]\w*)\s*:(?!:)\s*(.*)$")
IFGOTO = re.compile(r"^(\s*)if\s*\((.*)\)\s*goto\s+([A-Za-z_]\w*)\s*;\s*(/\*.*\*/)?\s*$")
KEYWORDS = {"default", "case", "public", "private"}


def strip(l):
    l = re.sub(r'"(\\.|[^"\\])*"', '""', l)
    l = re.sub(r"'(\\.|[^'\\])*'", "''", l)
    l = re.sub(r"/\*.*?\*/", "", l)
    return l.split("//")[0]


def depths(lines):
    """brace depth before each line; None inside block comments or macros."""
    out, d, inc = [], 0, False
    for l in lines:
        out.append(d)
        s = l
        if inc:
            if "*/" in s:
                s = s.split("*/", 1)[1]
                inc = False
            else:
                continue
        s = strip(s)
        if "/*" in s:
            s = s.split("/*")[0]
            inc = True
        d += s.count("{") - s.count("}")
    return out


def balanced_cond(text):
    """`if (` ... `)` -> condition if the parens close exactly before `goto`."""
    return text


def functions(lines, dep):
    """(start, end) line ranges of top-level bodies (depth 0 -> 1 ... back to 0)."""
    res, start = [], None
    for i, l in enumerate(lines):
        if dep[i] == 0 and start is None and "{" in strip(l) and not strip(l).rstrip().endswith("\\"):
            start = i
        if start is not None and i + 1 < len(lines) and dep[i + 1] == 0 and i > start:
            res.append((start, i))
            start = None
        elif start is not None and i + 1 == len(lines):
            res.append((start, i))
    return res


def indent_block(block, by="    "):
    return [(by + l) if l.strip() else l for l in block]


def labels_in(block):
    return any(LABEL.match(strip(l)) and LABEL.match(strip(l)).group(2) not in KEYWORDS
               and not strip(l).strip().startswith(("case ", "default")) for l in block)


def cond_ok(c):
    s = strip(c)
    d = 0
    for ch in s:
        d += {"(": 1, ")": -1}.get(ch, 0)
        if d < 0:
            return False
    return d == 0


def loop_binding_ok(lines, body, gotos, d):
    """No goto inside an inner loop; no break/continue that would bind to the new loop."""
    stack = []  # (kind, depth) of open loops/switches inside body
    pend = None
    cur = d
    for i in body:
        s = strip(lines[i])
        st = s.strip()
        kw = re.match(r"(?:\}\s*)?(for|while|do|switch)\b", st)
        if kw:
            pend = "switch" if kw.group(1) == "switch" else "loop"
            if re.match(r"(?:\}\s*)?while\b.*\)\s*;\s*$", st):
                pend = None  # tail of do/while
        # statements at this line are inside stack[-1] if any
        inner_loop = any(k == "loop" for k, _ in stack)
        inner_any = bool(stack)
        if i in gotos and (inner_loop or (pend == "loop" and "{" not in s and kw)):
            return False
        if re.search(r"\bcontinue\s*;", s) and not inner_loop and not (pend == "loop" and kw):
            return False
        if re.search(r"\bbreak\s*;", s) and not inner_any and not (pend and kw):
            return False
        opens, closes = s.count("{"), s.count("}")
        for ch in s:
            if ch == "{":
                cur += 1
                if pend:
                    stack.append((pend, cur))
                    pend = None
            elif ch == "}":
                if stack and stack[-1][1] == cur:
                    stack.pop()
                cur -= 1
        if pend and kw and "{" not in s and s.rstrip().endswith(";"):
            pend = None  # single-statement loop body on the same line
    return True


def candidates(lines):
    dep = depths(lines)
    out = []
    for fs, fe in functions(lines, dep):
        body = range(fs, fe + 1)
        if any(lines[i].rstrip().endswith("\\") for i in body):
            continue
        refs = {}
        labs = {}
        for i in body:
            s = strip(lines[i])
            for m in GOTO.finditer(s):
                refs.setdefault(m.group(1), []).append(i)
            m = LABEL.match(s)
            if m and m.group(2) not in KEYWORDS and "?" not in s and not s.strip().startswith(("case", "default")):
                labs.setdefault(m.group(2), []).append(i)
        for name, gl in refs.items():
            if len(gl) != 1 or len(labs.get(name, [])) != 1:
                continue
            g, L = gl[0], labs[name][0]
            mg = IFGOTO.match(lines[g])
            lm = LABEL.match(lines[L])
            if L > g:
                mid = lines[g + 1:L]
                if dep[L] != dep[g] or any(dep[i] < dep[g] for i in range(g + 1, L)) or labels_in(mid):
                    # else-pattern: goto is the last statement of an if-block closed right after it
                    continue
                if strip(lines[g]).strip().startswith("goto") and not any(strip(x).strip() for x in mid):
                    out.append(("next", g, L, name))
                elif mg and cond_ok(mg.group(2)) and any(strip(x).strip() for x in mid):
                    out.append(("skip", g, L, name))
            else:
                mid = lines[L + 1:g]
                if mg and dep[L] == dep[g] and not any(dep[i] < dep[g] for i in range(L + 1, g)) \
                        and not labels_in(mid) and cond_ok(mg.group(2)) and not lm.group(3).strip():
                    # `continue`/`break` inside would change meaning once wrapped in do/while
                    if any(re.search(r"\b(continue|break)\b", strip(x)) for x in mid):
                        continue
                    out.append(("loop", g, L, name))
        # state-machine loop: `L:` followed by the rest of its block, every goto L after it
        for name, ls in labs.items():
            gl = refs.get(name, [])
            if len(ls) != 1 or len(gl) < 2:
                continue
            L = ls[0]
            if any(g <= L for g in gl) or LABEL.match(lines[L]).group(3).strip() not in ("", ";"):
                continue
            d = dep[L]
            end = L + 1
            while end <= fe and dep[end] >= d and not (dep[end] == d and strip(lines[end]).strip().startswith("}")):
                end += 1
            # end: line holding the `}` that closes the label's block
            if end > fe or any(g >= end for g in gl):
                continue
            body = list(range(L + 1, end))
            if labels_in([lines[i] for i in body]):
                continue
            if loop_binding_ok(lines, body, gl, d):
                out.append(("forever", gl[0], L, name, end))
        # `goto L; ... L: return x;` -> `return x;`
        for name, gl in refs.items():
            if len(labs.get(name, [])) != 1:
                continue
            L = labs[name][0]
            lm = LABEL.match(lines[L])
            if lm.group(3).strip() not in ("", ";") or L + 1 > fe:
                continue
            nxt = strip(lines[L + 1]).strip()
            if re.fullmatch(r"return\b[^;{}]*;", nxt):
                for g in gl:
                    out.append(("ret", g, L, name))
        # else pattern
        for name, gl in refs.items():
            if len(gl) != 1 or len(labs.get(name, [])) != 1:
                continue
            g, L = gl[0], labs[name][0]
            if L <= g or not strip(lines[g]).strip().startswith("goto"):
                continue
            j = g + 1
            while j < L and not strip(lines[j]).strip():
                j += 1
            if j >= L or strip(lines[j]).strip() != "}" or dep[j + 1] != dep[L] or dep[j] != dep[L] + 1:
                continue
            mid = lines[j + 1:L]
            if not any(strip(x).strip() for x in mid) or labels_in(mid) or any(dep[i] < dep[L] for i in range(j + 1, L)):
                continue
            if strip(mid[0]).strip().startswith("else"):
                continue
            out.append(("else", g, L, name, j))
    return out


def rewrite(lines, c):
    kind, g, L, name = c[:4]
    lines = list(lines)
    lm = LABEL.match(lines[L])
    label_rest = lm.group(3).strip()
    label_line = [lm.group(1) + label_rest] if label_rest and label_rest != ";" else []
    if kind == "ret":
        ret = strip(lines[L + 1]).strip()
        lines[g] = re.sub(r"\bgoto\s+" + name + r"\s*;", ret, lines[g], count=1)
        if not any(re.search(r"\bgoto\s+" + name + r"\s*;", strip(x)) for x in lines):
            del lines[L]
        return lines
    if kind == "next":
        return lines[:g] + lines[g + 1:L] + label_line + lines[L + 1:]
    if kind == "skip":
        mg = IFGOTO.match(lines[g])
        ind, cond = mg.group(1), mg.group(2).strip()
        neg = negate(cond)
        new = [f"{ind}if ({neg}) {{"] + indent_block(lines[g + 1:L]) + [f"{ind}}}"]
        return lines[:g] + new + label_line + lines[L + 1:]
    if kind == "loop":
        mg = IFGOTO.match(lines[g])
        ind, cond = mg.group(1), mg.group(2).strip()
        lab_ind = lm.group(1) if lm.group(1) else ind
        new = [f"{ind}do {{"] + indent_block(lines[L + 1:g]) + [f"{ind}}} while ({cond});"]
        return lines[:L] + new + lines[g + 1:]
    if kind == "forever":
        end = c[4]
        body = lines[L + 1:end]
        ind = next((re.match(r"\s*", l).group(0) for l in body if l.strip()), lm.group(1))
        body = [GOTO.sub(lambda m: "continue;" if m.group(1) == name else m.group(0), l) for l in body]
        last = next((l for l in reversed(body) if l.strip()), "")
        tail = [] if (last.startswith(ind + "return") or last.startswith(ind + "goto ")) else [f"{ind}    break;"]
        return lines[:L] + [f"{ind}for (;;) {{"] + indent_block(body) + tail + [f"{ind}}}"] + lines[end:]
    if kind == "else":
        j = c[4]
        close = lines[j]
        ind = re.match(r"\s*", close).group(0)
        body = lines[g + 1:j]
        opener = g - 1
        while opener >= 0 and not lines[opener].strip():
            opener -= 1
        mo = re.match(r"^(\s*)if \((.*)\) \{\s*$", lines[opener]) if opener >= 0 else None
        if mo and not any(x.strip() for x in body) and balanced(mo.group(2)) and mo.group(1) == ind:
            # `if (c) { goto L; } T... L:` -> `if (!c) { T... }`
            return lines[:opener] + [f"{ind}if ({negate(mo.group(2))}) {{"] + indent_block(lines[j + 1:L]) + [f"{ind}}}"] + label_line + lines[L + 1:]
        new = lines[:g] + body + [f"{ind}}} else {{"] + indent_block(lines[j + 1:L]) + [f"{ind}}}"] + label_line + lines[L + 1:]
        return new
    return lines


def work(job):
    src, unit_list = job
    src = Path(src)
    wd = Path(tempfile.mkdtemp(prefix="degoto-"))
    try:
        text = src.read_text()
        if not dh.check(unit_list, text, src, wd):
            return (str(src), "baseline-fail", 0)
        cur = text.split("\n")
        failed = set()
        done = 0
        while True:
            cs = [c for c in candidates(cur) if (c[0], c[3], strip(cur[c[1]]).strip()) not in failed]
            if not cs:
                break
            c = cs[0]
            trial = rewrite(cur, c)
            if dh.check(unit_list, "\n".join(trial), src, wd):
                cur = trial
                done += 1
            else:
                failed.add((c[0], c[3], strip(cur[c[1]]).strip()))
        if done:
            final = "\n".join(cur)
            if not dh.check(unit_list, final, src, wd):
                return (str(src), "final-fail", 0)
            src.write_text(final)
            return (str(src), "ok", done)
        return (str(src), "kept", 0)
    except Exception as e:
        return (str(src), f"error {e!r}", 0)
    finally:
        shutil.rmtree(wd, True)


def main():
    area = sys.argv[1]
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count()
    only = sys.argv[sys.argv.index("--only") + 1] if "--only" in sys.argv else ""
    todo = []
    if area == "overlays":
        included = set()
        for p in list(ROOT.glob("overlays/**/*.c")) + list(ROOT.glob("overlays/**/*.h")):
            for inc in re.findall(r'#include\s+"([^"]+\.c)"', p.read_text(errors="replace")):
                included.add((p.parent / inc).resolve())
        for s, us in sorted(dh.units_by_src().items()):
            p = ROOT / s
            if (only and only not in s) or p.resolve() in included:
                continue
            if GOTO.search(p.read_text(errors="replace")):
                todo.append((s, us))
        fn = work
    else:
        import dehack_src as ds
        for p in sorted(Path("src").rglob("*.c")):
            s = str(p)
            if (only and only not in s) or s.startswith("src/sdk/") or "__FILE__" in p.read_text(errors="replace"):
                continue
            if GOTO.search(p.read_text(errors="replace")):
                todo.append((s, []))
        fn = src_work
    print(f"{len(todo)} files with goto", flush=True)
    tot = 0
    with Pool(jobs) as pool:
        for src, status, n in pool.imap_unordered(fn, todo):
            tot += n if status == "ok" else 0
            print(f"{status:14} {n:4} {src}", flush=True)
    print("TOTAL rewritten", tot, flush=True)


def src_work(job):
    import dehack_src as ds
    src = job[0]
    cmd = ds.command_for(src)
    if not cmd or not Path(f"build/{src}.o").exists():
        return (src, "no-object", 0)
    dh.check = ds.make_check(src, cmd, ds.signature(f"build/{src}.o"))
    return work(job)


if __name__ == "__main__":
    main()
