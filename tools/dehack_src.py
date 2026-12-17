#!/usr/bin/env python3
"""tools/dehack.py for the resident ELF: drop workarounds in src/ that do not change the object.

A change is kept when the recompiled object has the same section contents, relocations and
symbols as the object ninja built from the committed source (build/src/<unit>.c.o), which
`tools/m.sh` has checked against the ROM. Run inside the ffx-decomp image after a full build:
    python3 tools/dehack_src.py [--jobs N] [--only SUBSTR]
"""
import os, re, shlex, shutil, subprocess, sys, tempfile
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
sys.path.insert(0, str(ROOT / "tools"))
import dehack as dh  # noqa: E402
dh.STRICT_VOL = True

SKIP_SECTIONS = {".mdebug", ".comment", ".pdr", ".reginfo", ".gnu.attributes", ".mdebug.eabi64", ".mdebug.abi32"}


def command_for(src):
    obj = f"build/{src}.o"
    out = subprocess.run(["ninja", "-t", "commands", obj], capture_output=True, text=True).stdout.strip().split("\n")
    return out[-1] if out and src in out[-1] else None


def signature(obj):
    heads = subprocess.run(["mipsel-linux-gnu-objdump", "-h", obj], capture_output=True, text=True).stdout
    secs = [l.split()[1] for l in heads.split("\n") if re.match(r"\s+\d+\s+\S", l)]
    keep = [s for s in secs if s not in SKIP_SECTIONS]
    args = ["mipsel-linux-gnu-objdump", "-s", "-r"] + [a for s in keep for a in ("-j", s)] + [obj]
    body = subprocess.run(args, capture_output=True, text=True).stdout
    syms = subprocess.run(["mipsel-linux-gnu-objdump", "-t", obj], capture_output=True, text=True).stdout
    body = "\n".join(l for l in body.split("\n")[2:])
    syms = "\n".join(l for l in syms.split("\n")[2:] if " df " not in l)
    return body + "\n" + syms


def make_check(src, cmd, base_sig):
    def check(_units, text, path, wd):
        tmp = path.parent / f".dehack_{os.getpid()}_{path.name}"
        tmp.write_text(text)
        obj = wd / "x.o"
        try:
            c = cmd.replace(f" {src} ", f" {tmp} ").replace(f"build/{src}.o", str(obj))
            r = subprocess.run(c, shell=True, capture_output=True)
            if r.returncode or not obj.exists():
                return False
            return signature(str(obj)) == base_sig
        finally:
            tmp.unlink(missing_ok=True)
            obj.unlink(missing_ok=True)
    return check


def work(src):
    cmd = command_for(src)
    if not cmd:
        return (src, "no-command", 0, {})
    base = f"build/{src}.o"
    if not Path(base).exists():
        return (src, "no-object", 0, {})
    dh.check = make_check(src, cmd, signature(base))
    return dh.work((src, [], False))


def main():
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count()
    only = sys.argv[sys.argv.index("--only") + 1] if "--only" in sys.argv else ""
    todo = []
    for p in sorted(Path("src").rglob("*.c")):
        s = str(p)
        if only and only not in s:
            continue
        t = p.read_text(errors="replace")
        if "__FILE__" in t or s.startswith("src/sdk/"):  # SDK globals may be shared with interrupt handlers
            continue
        if any(dh.PIN.search(l) or dh.BAR.search(l) or dh.VOL.search(l) for l in t.split("\n")):
            todo.append(s)
    print(f"{len(todo)} files with workarounds", flush=True)
    tot = {"pin": 0, "bar": 0, "vol": 0}
    with Pool(jobs) as pool:
        for src, status, n, rem in pool.imap_unordered(work, todo):
            if status == "ok":
                for k, v in rem.items():
                    tot[k] += v
            print(f"{status:14} {n:4} {src} {rem}", flush=True)
    print("TOTAL removed", tot, flush=True)


if __name__ == "__main__":
    main()
