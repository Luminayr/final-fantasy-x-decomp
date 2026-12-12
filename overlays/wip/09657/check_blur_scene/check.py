"""Check the B4A0 particle handoff and both scenes' blur fades against retail."""
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
dispatch = runpy.run_path(str(HERE.parents[1] / "09208/check_dispatch/check.py"))
ROOT, BASE, bits = (dispatch[key] for key in ("ROOT", "BASE", "bits"))


def check_handoff(raw, linked, size):
    # State 32 signals the companion and redirects the particle transform before
    # dispatching through the next two groups of animation and resource calls.
    signals = (0x9C38, 0x7D00, 0x7400, 0x7404, 0x7408, 0x740C,
               0x7430, 0x7434, 0x7438, 0x743C, 0x7340, 0x7344, 0x7348, 0x734C)
    widths = {0xF768: 2, 0x14848: 2, 0x16068: 6, 0x19040: 6,
              0x160F0: 2, 0x187D0: 6, 0x18798: 2}
    for state in (31, 32, 33, 40, 41, 42, 43, 44, 50, 51):
        for timer in (0, 1, 7, 30, 0x7FFFFFFF):
            def trace(data, length):
                return dispatch["trace"](data, length, state, timer, entry=BASE + 0xB4A0,
                                         signals=signals, widths=widths)

            retail = trace(raw, 5220)
            assert trace(linked, size) == retail, (state, timer)
            if state in (31, 32):
                assert retail[2][:6] == (10, BASE + 0x7150, bits(1), bits(1), bits(1), bits(0.4))
                assert retail[2][10:] == tuple(map(bits, (1, 1, 1, 0.048)))
                transforms = [args for fn, args in retail[0] if fn == BASE + 0x16068]
                assert transforms[0] == tuple(BASE + x for x in
                                              (0x7A70, 0xD00, 0xAC0, 0x7150, 0x7770, 0x7320))
            if state == 40:
                assert retail[2][6:10] == (bits(1), bits(1), bits(1), bits(0.12))
                transforms = [args for fn, args in retail[0] if fn == BASE + 0x16068]
                assert transforms == [tuple(BASE + x for x in
                                            (0x7E60, 0xD00, 0xAC0, 0x6E10, 0x7770, 0x7410))]
    print("50 retail/linked paths verified the particle handoff and scene transitions")


def check_scene(scene, offset, length, node, position, setup, fade):
    raw = (ROOT / f"build/overlay-audit/overlay-group11-file{scene}.bin").read_bytes()
    with tempfile.TemporaryDirectory() as tmp:
        source = HERE.parents[1] / scene / f"ovl_{scene}_01b0{offset:04x}.c"
        image, size = dispatch["rebuild"](Path(tmp), source, BASE + offset)
    linked = bytearray(raw)
    linked[offset:offset + len(image)] = image
    if scene == "09657":
        check_handoff(raw, linked, size)
    channels = [node + i for i in (*range(0x20, 0x40, 4), 0x60, 0x64)]
    for timer in (0, 7, 8, 29, 30, 0x7FFFFFFF, 0x80000000):
        def trace(data, length):
            return dispatch["trace"](data, length, 62, timer, entry=BASE + offset,
                                     signals=channels, widths={setup: 4, fade: 4})

        retail = trace(raw, length)
        assert trace(linked, size) == retail, timer
        calls, (state, _, ticks), values = retail[:3]
        if 8 <= timer <= 0x7FFFFFFF:
            assert calls == [(BASE + setup, tuple(BASE + a for a in (node, 0xD40, position, 0xAC0))),
                             (BASE + fade, (BASE + node, 0, bits(1 / 29), bits(1 / 29)))]
            assert values == tuple(map(bits, (64, 64, 64, 0, 128, 128, 128, 64, 1, 0.9)))
            assert (state, ticks) == (63, 1)
        else:
            assert not calls and values == tuple(range(400, 410))
            assert (state, ticks) == (62, (timer + 1) & 0xFFFFFFFF)
    print(f"{scene} 7 retail/linked cases verified the blur threshold, both messages and ten fade channels")

    # Both white fades use 22 instructions from the first color load through the call delay slot.
    calls = (1071, 1227) if scene == "09657" else (1044, 1188)
    for state, call in zip((63, 72), calls):
        start = offset + (call - 20) * 4
        end = offset + (call + 2) * 4
        assert raw[start:end] == linked[start:end], (scene, state)

    transition = node + 0x100
    callback = 0xf9b0 if scene == "09657" else 0xfca8
    fields = tuple(range(transition + 0x20, transition + 0x40, 4))
    for timer in (0, 29, 30, 31, 0x7fffffff, 0x80000000):
        traces = [dispatch["trace"](image, count, 63, timer, entry=BASE + offset,
                                    signals=fields, widths={callback: 3})
                  for image, count in ((raw, length), (linked, size))]
        assert traces[0] == traces[1], (scene, timer)
        events, (state, _, ticks), values = traces[0][:3]
        assert ticks == (timer + 1) & 0xffffffff
        if 30 <= timer <= 0x7fffffff:
            assert state == 64
            assert events == [(BASE + callback, (BASE + transition, bits(1 / 30), 1))]
            assert values == tuple(map(bits, (255, 255, 255, 0, 255, 255, 255, 128)))
        else:
            assert state == 63 and not events
            assert values == tuple(range(400, 408))
    print(f"{scene} verified state 63 color channels and transition at frame 30")


    for timer in (0, 1, 2, 3, 0x7fffffff, 0x80000000):
        traces = [dispatch["trace"](image, count, 72, timer, entry=BASE + offset,
                                    signals=fields, widths={callback: 3, 0x13da0: 4})
                  for image, count in ((raw, length), (linked, size))]
        assert traces[0] == traces[1], (scene, timer)
        events, (state, _, ticks), values = traces[0][:3]
        assert ticks == (timer + 1) & 0xffffffff
        if 2 <= timer <= 0x7fffffff:
            assert state == 73
            assert events[0] == (BASE + callback, (BASE + transition, bits(0.1), 1))
            assert values == tuple(map(bits, (255, 255, 255, 128, 255, 255, 255, 0)))
        else:
            assert state == 72 and not events
            assert values == tuple(range(400, 408))
    print(f"{scene} verified state 72 white fade-out at frame 2")


def main():
    check_scene("09657", 0xB4A0, 5220, 0x6E50, 0x7380, 0xF020, 0xF6E0)
    check_scene("09653", 0xB938, 5080, 0x6E40, 0x7370, 0xF318, 0xF9D8)


if __name__ == "__main__":
    main()
