"""Run from the repository root in the ffx-decomp container.
Compare retail and independently linked WIP state updates. Most calls are deterministic
fixtures. The direct cases execute the original three-axis camera callee on each side.
"""

import re, sys, struct, subprocess, tempfile
from pathlib import Path
from fields import message_reads
from ee import execute, stream

sys.path.insert(0, "overlays/wip/check_ribbon_battle_scene")
from check_symbols import externals

B = 0x1B00000


def cmd(*args):
    return subprocess.check_output(args, text=True)


def check(d, cid, off):
    name = f"ovl_{cid:05}_{off:x}"
    src = Path("overlays/wip") / f"{cid:05}" / (name + ".c")
    if cid == 9614:
        src = Path("overlays/group11/09614") / (name + ".c")
    cmd(
        "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc",
        "-O2",
        "-G0",
        "-g0",
        "-Ioverlays",
        "-Iinclude",
        "-c",
        src,
        "-o",
        d / "o",
    )
    cmd("mipsel-linux-gnu-objcopy", d / "o", d / "fixed.o")
    external = externals(d / "fixed.o")
    labels = {v: k for k, v in external.items() if not k.startswith("D_")}
    data = Path(f"build/overlay-audit/overlay-group11-file{cid:05}.bin").read_bytes()
    rom = stream(data[: len(data) // 4 * 4], B)
    (d / "ld").write_text(
        "SECTIONS {. = 0x100000; .text : {*(.text) *(.rodata*)} /DISCARD/ : {*(*)}}\n"
        + "\n".join(f"{k} = {v:#x};" for k, v in external.items())
    )
    cmd("mipsel-linux-gnu-ld", "-T", d / "ld", "-EL", d / "fixed.o", "-o", d / "x")
    cmd("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", d / "x", d / "b")
    ours = stream((d / "b").read_bytes(), 0x100000)
    tab = rom | ours
    addr, w = 0x500000, 0x510000
    states = [
        int(x) for x in re.findall(r"^    case (\d+):", src.read_text(), re.M)
    ] + [88, 0xFFFFFFFF]
    fields = {addr: message_reads(rom, addr) for addr in labels if addr >= B}
    print(
        cid,
        "packet slots",
        sum(len(v) for v in fields.values()),
        "callbacks",
        len(fields),
    )
    failures = {}
    assert len(set(states)) == 45
    for state in states:
        try:
            for n, fr in enumerate(
                [0, 4, 10, 20, 25, 30, 65, 70, 100, 0x80000000, 0x7FFFFFFF] * 3
            ):
                i = n % 11
                seed = n // 11
                cfg = dict(
                    ret=i % 2,
                    arg=addr,
                    event=[0x2350000, 0x2360000, 0x2370000, 0x2380000, 0x18B0046, 0][
                        i % 6
                    ],
                    fields=fields,
                    vectorMessages={B + 0x13AE0, B + 0x12AE8},
                )
                initial = {
                    addr: 0x502400,
                    addr + 4: w,
                    w + 0x18: state,
                    w + 0x34: 17,
                    w + 0x38: fr,
                    w + 0x3C: (0x7FFFFFFC, 0x80000002, 80)[i % 3],
                    w + 0x1C: 0x3ED00000,
                    0x550000: 0x030201,
                }
                initial.update(
                    {
                        p: (0x3F000000 + (p & 0xFFF))
                        if seed == 1
                        else (0x4AB00000 ^ (p >> 2))
                        if seed == 2
                        else 0
                        for p in range(0x7FFC00, 0x800000, 4)
                    }
                )
                a = execute(rom, B + off, labels, cfg, initial, rom)[1:]
                b = execute(ours, 0x100000, labels, cfg, initial, tab)[1:]
                assert a == b, (
                    [x for x in zip(a[0], b[0]) if x[0] != x[1]][:1],
                    a[1].items() - b[1].items(),
                    b[1].items() - a[1].items(),
                    len(a[0]),
                    len(b[0]),
                )
        except Exception as e:
            failures[state] = str(e)[:180]
    if cid == 9114:
        # State 150 reads back the character position, angles and scale after
        # supplying the initial position and a zero floating-point argument.
        arguments = {
            0x13AE0: "stack",
            0x13F08: 0,
            0x13E28: B + 0x4ED0,
            0x13F40: B + 0x5140,
            0x136B8: B + 0x1040,
        }
        expected = [(labels[B + fn], [B + 0x4AF0, value]) for fn, value in arguments.items()]
        callbacks = {name for name, _ in expected}
        character_fields = dict(fields)
        character_fields.update({B + fn: [(0, 4), (4, 4)] for fn in arguments})
        character_fields[B + 0x18468] = [(0, 4), (4, 4), (8, 4)]
        initial = {addr: 0x502400, addr + 4: w, w + 0x18: 150}
        for event in (0x02350000, 0x02360000, 0x02370000, 0x02380000, 0x018B0046, 0):
            cfg = dict(ret=0, arg=addr, event=event, fields=character_fields, vectorMessages=set())
            for code, entry, table in ((rom, B + off, rom), (ours, 0x100000, tab)):
                calls = execute(code, entry, labels, cfg, initial, table)[1]
                assert [call for call in calls if call[0] in callbacks] == expected, (cid, event)
                translation = (labels[B + 0x18468], [B + 0x4D20, B + 0xF90, B + 0x5600])
                project = (labels[0x2DCE08], ["stack", B + 0x56A0, "stack"])
                assert calls.index(translation) < calls.index(project), (cid, event)
        print(cid, "character messages, translation source and camera matrix matched across six scenes")
        camera = B + 0x11280
        camera_fields = {**fields, camera: [(0, 4), (5, 1)]}
        cfg = dict(ret=0, arg=addr, event=0, fields=camera_fields, vectorMessages=set())
        for code, entry, table in ((rom, B + off, rom), (ours, 0x100000, tab)):
            for flag in (0, 1, 0x80, 0xFF):
                initial = {
                    addr: 0x502400, addr + 4: w, w + 0x18: 151,
                    B + 0x964: 0xABCDEF00 | flag,
                    B + 0x429C: 0x123456FF, B + 0x42A4: 0xFFFFFFFF,
                }
                _, calls, mem = execute(code, entry, labels, cfg, initial, table)
                assert [args for fn, args in calls if fn == labels[camera]] == [[B + 0x43B0, flag]]
                assert mem[B + 0x429C] == 0x12345600
                assert mem[B + 0x42A0] == 0x3F800000 and mem[B + 0x42A4] == 0
            initial = {addr: 0x502400, addr + 4: w, w + 0x18: 161, w + 0x38: 25}
            _, _, mem = execute(code, entry, labels, cfg, initial, table)
            white = [0x437F0000] * 3
            assert [mem[B + 0x4AB0 + i * 4] for i in range(8)] == white + [0x43000000] + white + [0]
        print(cid, "camera flag bytes, camera reset and color endpoints verified")
        fade = B + 0x12890
        fade_fields = {**fields, fade: [(0, 4), (4, 4), (8, 4), (12, 4)]}
        cfg = dict(ret=0, arg=addr, event=0, fields=fade_fields, vectorMessages=set())
        for frame in (9, 10, 11):
            for code, entry, table in ((rom, B + off, rom), (ours, 0x100000, tab)):
                initial = {
                    addr: 0x502400, addr + 4: w, w + 0x18: 1002, w + 0x38: frame,
                    B + 0x435C: 0x3F800000, B + 0x436C: 0x40000000,
                }
                _, calls, mem = execute(code, entry, labels, cfg, initial, table)
                fades = [args for fn, args in calls if fn == labels[fade]]
                alpha = mem[B + 0x435C], mem[B + 0x436C]
                if frame < 10:
                    assert not fades and alpha == (0x3F800000, 0x40000000)
                else:
                    assert fades == [[B + 0x4330, 0, 0x3D4CCCCD, 0x3F800000]]
                    assert alpha == (0, 0x42A00000)
                assert (labels[0x2DD0B0], ["stack", B + 0x4CB0]) in calls
        print(cid, "state 1002 fade threshold and state 1004 translation source verified")
    linear = B + (0x10FB8 if cid == 9114 else 0x107E0)
    directLabels = dict(labels)
    del directLabels[linear]
    direct = 0
    cases = [(200, 0), (411, 10), (900, 0), (700, 0)]
    if cid == 9114:
        cases.append((411, 65))
    executed = 0
    for state, fr in cases:
        for seed in range(3):
            cfg = dict(
                ret=1, arg=addr, event=0x2370000, fields=fields, vectorMessages=set()
            )
            initial = {
                addr: 0x502400,
                addr + 4: w,
                w + 0x18: state,
                w + 0x34: 17,
                w + 0x38: fr,
                w + 0x3C: 1,
                w + 0x1C: 0,
            }
            initial.update(
                {
                    p: [0, 0x3F000000 + (p & 0xFFF), 0x4AB00000 ^ (p >> 2)][seed]
                    for p in range(0x7FFC00, 0x800000, 4)
                }
            )
            a = execute(rom, B + off, directLabels, cfg, initial, rom)[1:]
            b = execute(tab, 0x100000, directLabels, cfg, initial, tab)[1:]
            assert a == b, (cid, state, seed)
            if cid == 9614 or state != 700:
                executed += 1
                assert B + 0x43B0 + 0xF8 in a[1] and B + 0x43B0 + 0xC8 in a[1]
            else:
                assert B + 0x43B0 + 0xF8 not in a[1]
            direct += 1
    assert executed == 12
    print(
        cid,
        executed,
        "direct linear-camera cases,",
        direct - executed,
        "absent-call cases",
    )
    assert not failures, (cid, failures)
    print(cid, len(states) * 33, "paired controller cases")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as temp:
        for cid, off in [(9114, 0xB778), (9614, 0xB6F8)]:
            check(Path(temp), cid, off)
