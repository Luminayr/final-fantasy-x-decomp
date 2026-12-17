#!/usr/bin/env python3
"""Give IOP typedefs that differ only in how integer types are spelled one shared definition.

`u16` vs `unsigned short`, `const`, comments and whitespace are ignored when comparing. The shared
header spells fields with built-in C types so it needs no typedefs of its own; it goes to
iop/sdk/types/ (SDK modules) or iop/iopsound/types/ (the sound driver) and replaces each copy.
"""
import collections, re, sys
from pathlib import Path

N = [(r"\bunsigned\s+short\b", "u16"), (r"\bunsigned\s+int\b", "u32"), (r"\bunsigned\s+char\b", "u8"),
     (r"\bsigned\s+char\b", "s8"), (r"\bunsigned\s+long\b", "u32"), (r"\bshort\b", "s16"), (r"\bunsigned\b", "u32"),
     (r"\bint\b", "s32"), (r"\blong\b", "s32"), (r"\bconst\b", "")]
BUILTIN = {"u8": "unsigned char", "s8": "signed char", "u16": "unsigned short", "s16": "short",
           "u32": "unsigned int", "s32": "int"}
TD = re.compile(r"typedef\s+(struct|union)\s*(\w*)\s*\{(.*?)\}\s*(\w+)\s*;", re.S)


def norm(b):
    b = re.sub(r"/\*.*?\*/|//[^\n]*", "", b, flags=re.S)
    for a, r in N:
        b = re.sub(a, r, b)
    return re.sub(r"\s+", " ", b).strip()


def builtin(b):
    for a, r in N[:-1]:
        b = re.sub(a, r, b)
    return re.sub(r"\b(u8|s8|u16|s16|u32|s32)\b", lambda m: BUILTIN[m.group(1)], b)


def main():
    apply = "--apply" in sys.argv
    defs = collections.defaultdict(lambda: collections.defaultdict(list))
    for p in sorted(Path("iop").rglob("*")):
        if p.suffix not in (".c", ".h") or "/types/" in str(p):
            continue
        t = p.read_text(errors="replace")
        for m in TD.finditer(t):
            area = "iop/sdk" if str(p).startswith("iop/sdk/") else "iop/iopsound"
            defs[(area, m.group(4))][norm(m.group(3))].append((p, m))
    changed = set()
    n = 0
    for (area, name), v in sorted(defs.items()):
        for body, copies in v.items():
            if len(copies) < 2 or len({p for p, _ in copies}) != len(copies):
                continue
            # a header per (area, name); a second distinct body gets a numbered file is not supported: skip
            hdr = Path(area) / "types" / f"{name}.h"
            if hdr.exists() and norm(TD.search(hdr.read_text()).group(3)) != body:
                continue
            p0, m0 = copies[0]
            kind, tag = m0.group(1), m0.group(2)
            guard = re.sub(r"\W", "_", f"{area}_types_{name}_h").upper()
            text = (f"#ifndef {guard}\n#define {guard}\n\n/* Shared by {len(copies)} modules; built-in types only, so it needs no typedefs. */\n"
                    f"typedef {kind}{' ' + tag if tag else ''} {{{builtin(m0.group(3))}}} {name};\n\n#endif\n")
            rel = f"types/{name}.h"
            if apply:
                hdr.parent.mkdir(exist_ok=True)
                hdr.write_text(text)
                for p, m in copies:
                    t = p.read_text()
                    i = t.find(m.group(0))
                    # include path relative to the source's own dir
                    inc = Path("../" * (len(p.parent.relative_to(area).parts))) / rel
                    t = t[:i] + f'#include "{inc.as_posix()}"' + t[i + len(m.group(0)):]
                    p.write_text(t)
                    changed.add(str(p))
            n += len(copies) - 1
            print(f"{name:24} {len(copies)} copies -> {hdr}")
    print("removed", n, "copies;", len(changed), "files changed")


if __name__ == "__main__":
    main()
