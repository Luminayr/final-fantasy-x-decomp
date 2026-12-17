#!/usr/bin/env python3
"""Merge the partial views of one IOP sound-driver struct into a single full definition.

Each source used to declare only the fields it touches, padding the rest. The fields of every
view that agrees on type at each offset are collected into iop/iopsound/types/<Name>.h; each
such view is replaced by an include of that header, and its field names are changed to the
shared ones (a descriptive name wins over unkXX/fXX). Views with a conflicting type at some
offset are left alone. usage: tools/unify_iop_views.py Name [--apply]
"""
import collections, re, sys
from pathlib import Path

SZ = {"u8": 1, "s8": 1, "char": 1, "u16": 2, "s16": 2, "short": 2, "u32": 4, "s32": 4, "int": 4, "float": 4}
GENERIC = re.compile(r"^(unk|f|field|flags?)_?[0-9A-Fa-f]+$|^unk$")


def parse(body):
    body = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    off, out = 0, []
    for decl in [d.strip() for d in body.split(";") if d.strip()]:
        m = re.fullmatch(r"((?:(?:unsigned|signed|struct)\s+)*[A-Za-z_]\w*)\s*(\*+)?\s*(\w+)\s*((?:\[[^\]]+\])*)", decl)
        if not m:
            return None
        t, ptr, name, arr = m.groups()
        if ptr:
            size = align = 4
            t = t + " " + ptr
        elif t in SZ:
            size = align = SZ[t]
        else:
            return None
        n = 1
        for a in re.findall(r"\[([^\]]+)\]", arr):
            n *= eval(a, {})
        off = (off + align - 1) // align * align
        out.append(dict(off=off, size=size * n, t=t, name=name, arr=arr, pad=name.startswith("pad")))
        off += size * n
    return out, off


def main():
    name = sys.argv[1]
    apply = "--apply" in sys.argv
    views = []
    excl = set(sys.argv[sys.argv.index("--exclude") + 1].split(",")) if "--exclude" in sys.argv else set()
    for p in sorted(Path("iop/iopsound").glob("*.c")):
        if p.name in excl:
            continue
        t = p.read_text(errors="replace")
        ms = list(re.finditer(r"typedef\s+struct\s*(\w*)\s*\{(.*?)\}\s*" + name + r"\s*;", t, re.S))
        if len(ms) == 1:
            r = parse(ms[0].group(2))
            if r:
                views.append((p, ms[0], r[0], r[1]))
    # majority (size, type, arr) per offset among real fields
    votes = collections.defaultdict(collections.Counter)
    for p, m, fs, end in views:
        for f in fs:
            if not f["pad"]:
                votes[f["off"]][(f["size"], f["t"], f["arr"])] += 1
    canon = {o: c.most_common(1)[0][0] for o, c in votes.items()}
    # drop canonical fields that overlap an earlier one
    keep, last = {}, 0
    for o in sorted(canon):
        if o >= last:
            keep[o] = canon[o]
            last = o + canon[o][0]
    ok = []
    for v in views:
        p, m, fs, end = v
        if all(not f["pad"] and keep.get(f["off"]) == (f["size"], f["t"], f["arr"]) or f["pad"] for f in fs):
            ok.append(v)
    names = collections.defaultdict(collections.Counter)
    for p, m, fs, end in ok:
        for f in fs:
            if not f["pad"]:
                names[f["off"]][f["name"]] += 1
    used = {o for p, m, fs, end in ok for f in fs if not f["pad"] for o in [f["off"]]}
    final = {}
    taken = set()
    for o in sorted(used):
        cands = sorted(names[o].items(), key=lambda kv: (bool(GENERIC.match(kv[0])), -kv[1], kv[0]))
        nm = next((n for n, _ in cands if n not in taken), f"unk{o:03X}")
        taken.add(nm)
        final[o] = nm
    size = max(end for p, m, fs, end in ok)
    lines, cur = [], 0
    for o in sorted(used):
        sz, t, arr = keep[o]
        if o > cur:
            lines.append(f"    u8 pad{cur:03X}[0x{o - cur:X}];")
        lines.append(f"    {t + (' ' if not t.endswith('*') else '')}{final[o]}{arr};".replace("* ", "*") + f" /* 0x{o:03X} */")
        cur = o + sz
    if size > cur:
        lines.append(f"    u8 pad{cur:03X}[0x{size - cur:X}];")
    tag = ok[0][1].group(1)
    hdr = Path("iop/iopsound/types") / f"{name}.h"
    guard = f"IOP_TYPES_{name.upper()}_H"
    text = (f"#ifndef {guard}\n#define {guard}\n\n/* Uses the fixed-width types from common.h. Fields gathered from every module that\n"
            f" * touches a {name}; offsets the driver never names stay padding. */\n"
            f"typedef struct{' ' + tag if tag else ''} {{\n" + "\n".join(lines) + f"\n}} {name};\n\n#endif\n")
    print(text)
    print(f"{len(ok)}/{len(views)} parsed views agree")
    if not apply:
        return
    old_hdr = hdr.read_text() if hdr.exists() else None
    hdr.write_text(text)
    for p, m, fs, end in ok:
        t = p.read_text()
        renames = {f["name"]: final[f["off"]] for f in fs if not f["pad"] and f["name"] != final[f["off"]]}
        i = t.find(m.group(0))
        t = t[:i] + f'#include "types/{name}.h"' + t[i + len(m.group(0)):]
        if renames:
            alt = "|".join(sorted(map(re.escape, renames), key=len, reverse=True))
            t = re.sub(r"(->|\.)(\s*)(" + alt + r")\b", lambda mm: mm.group(1) + mm.group(2) + renames[mm.group(3)], t)
        p.write_text(t)
        print("changed", p, renames)


if __name__ == "__main__":
    main()
