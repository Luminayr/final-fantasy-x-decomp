"""Compare C000 resource setup, fades, termination and timer rollover with retail."""
import runpy
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
dispatch = runpy.run_path(str(HERE.parents[1] / "09208/check_dispatch/check.py"))
ROOT, BASE, bits = (dispatch[k] for k in ("ROOT", "BASE", "bits"))
ENTRY = BASE + 0xc000
signals = (0x9e58, 0x9dd8, 0x9be0, 0x9e10)
scale_fields = (0x7290, 0x7294, 0x7298, 0x729c)
widths = {0xfd50: 4, 0x10410: 4, 0x106e0: 3, 0x14ad0: 4,
          0x11cc8: 1, 0x11bc0: 1, 0x1adc8: 1}


def main():
    raw = (ROOT / 'build/overlay-audit/overlay-group11-file09199.bin').read_bytes()
    with tempfile.TemporaryDirectory() as work:
        image, size = dispatch['rebuild'](Path(work), HERE.parent / 'ovl_09199_c000.c', ENTRY)
    linked = bytearray(raw)
    linked[0xc000:0xc000 + len(image)] = image
    # AFE8 takes six registers directly. Only its call order matters for this check.
    initial = {0x11b20: 4, 0x148c0: 2, 0x149f0: 3, 0xde30: 3, 0x18650: 5,
               0x15a48: 3, 0xfb08: 4, 0xf7f8: 7, 0xdc20: 3, 0xafe8: 0,
               0x19500: 6, 0x194c8: 2}
    # First transform tail through the first resource and into the state 11 transform.
    start, stop = 0xc000 + 213 * 4, 0xc000 + 440 * 4
    assert raw[start:stop] == linked[start:stop]
    for summon in (255, 0, 7):
        traces = [dispatch['trace'](blob, length, 0, 0, summon, entry=ENTRY,
                                    signals=signals + (0x71b0, 0x71b4, 0x71b8), widths=initial)
                  for blob, length in ((raw, 6032), (linked, size))]
        assert traces[0] == traces[1], summon
        calls = traces[0][0]
        assert [args[2] for fn, args in calls if fn == BASE + 0x11b20] == [1 if summon == 255 else summon]
        transform = tuple(BASE + off for off in (0x6bd0, 0xcf0, 0xa20, 0x7750, 0xa50))
        assert [args for fn, args in calls if fn == BASE + 0x18650] == [transform]
        assert traces[0][2][-3:] == tuple(map(bits, (-0.55, 15, -0.1)))
        assert [args for fn, args in calls if fn == BASE + 0xfb08] == [
            (BASE + 0x51e0, BASE + 0xcf0, BASE + 0x6df0, 0),
            (BASE + 0x5230, BASE + 0xcf0, BASE + 0x7180, BASE + 0x51e0),
        ]
        assert [args for fn, args in calls if fn == BASE + 0x19500] == [
            (BASE + 0x9ab0, BASE + 0xcf0, BASE + 0xab0, BASE + 0x7330, 0x880000, 0)]
        assert [args for fn, args in calls if fn == BASE + 0x194c8] == [(BASE + 0x9ab0, 0)]
    print("Verified initial characters, transforms, linked effects and resource 0 for three summoners")
    setup = {0x10498: 2, 0x10690: 3, 0x15578: 2, 0x16d98: 6,
             0x19dc0: 1, 0x19d70: 6, 0x19500: 6, 0x194c8: 2}
    # State 32 prepares programs 2 and 9 before starting the resource.
    start = 0xc000 + 791 * 4
    assert raw[start:start + 232] == linked[start:start + 232]
    # The countdown and state transition follow the resource call delay slot.
    start = 0xc000 + 852 * 4
    assert raw[start:start + 144] == linked[start:start + 144]
    # State 40 transform tail through state 51 resource setup, shutdown and return.
    start = 0xc000 + 898 * 4
    assert size == 6032
    assert raw[start:0xc000 + size] == linked[start:0xc000 + size]
    programs = 0x880800
    restart_images = []
    for blob, length in ((raw, 6032), (linked, size)):
        image = bytearray(blob)
        image[0x1c15c:0x1c160] = programs.to_bytes(4, 'little')
        restart_images.append((image, length))
    for state, timer, index in ((32, 8, None), (32, 9, 1), (51, 0, 2),
                                (52, 66, None), (52, 67, 5), (61, 0, 3)):
        observed = signals + scale_fields if state == 51 else signals
        traces = [dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                    signals=observed, widths=setup)
                  for blob, length in restart_images]
        assert traces[0] == traces[1], (state, timer)
        calls = traces[0][0]
        if state == 32:
            animations = [args for fn, args in calls if fn == BASE + 0x19d70]
            expected = [(BASE + 0x8eb0, BASE + 0xd30, BASE + 0x7a50, programs, BASE + 0x1c130, 2),
                        (BASE + 0x8fb0, BASE + 0xd30, BASE + 0x7ba0, programs, BASE + 0x1c130, 9)]
            assert animations == (expected if timer >= 9 else [])
        if state == 51:
            assert [args for fn, args in calls if fn == BASE + 0x19dc0] == [(BASE + 0x8cb0,)]
            assert traces[0][2][0] == 410
            assert traces[0][2][-4:] == tuple(map(bits, (1, 1, 1, 0.0385)))
            animations = [args for fn, args in calls if fn == BASE + 0x19d70]
            assert animations == [(BASE + 0x8cb0, BASE + 0xd30, BASE + 0x77b0,
                                   programs, BASE + 0x1c130, 4)]
        if state == 52 and timer == 67:
            states = traces[0][2]
            assert (states[0], states[1], states[3]) == (400, 60, 30)
            animations = [args for fn, args in calls if fn == BASE + 0x19d70]
            assert animations == [(BASE + 0x90b0, BASE + 0xd30, BASE + 0x7cf0,
                                   programs, BASE + 0x1c130, 6)]
        resources = [args for fn, args in calls if fn == BASE + 0x19500]
        assert [args[5] for args in resources] == ([] if index is None else [index])
        if state == 52 and timer == 67:
            assert resources == [(BASE + 0x9b90, BASE + 0xcf0, BASE + 0xab0,
                                  BASE + 0x5280, 0x880000, 5)]
        if state == 61:
            animations = [args for fn, args in calls if fn == BASE + 0x19d70]
            assert animations == [(BASE + 0x8fb0, BASE + 0xd30, BASE + 0x7ba0,
                                   programs, BASE + 0x1c130, 0)]
            assert resources == [(BASE + 0x9b58, BASE + 0xcf0, BASE + 0x7ba0,
                                  BASE + 0xa20, 0x880000, 3)]
        if resources:
            assert calls[-1] == (BASE + 0x194c8, (resources[0][0], 0))
    print("Verified six resource setup and timer boundary cases")
    # State 53 releases slot 4 and its transform only when bit zero is set.
    release = ((0x19ec8, 0x90b0), (0x19dc0, 0x90b0), (0x16e90, 0x7cf0), (0x16de8, 0x7cf0))
    release_widths = {**setup, **{fn: 1 for fn, _ in release}}
    for flags in range(4):
        traces = []
        for blob, length in ((raw, 6032), (linked, size)):
            data = bytearray(blob)
            data[0x52b8:0x52bc] = flags.to_bytes(4, 'little')
            traces.append(dispatch['trace'](data, length, 53, 4, entry=ENTRY,
                                            signals=signals, widths=release_widths))
        assert traces[0] == traces[1], flags
        events, counters, *_ = traces[0]
        if flags & 1:
            assert events[:4] == [(BASE + fn, (BASE + obj,)) for fn, obj in release]
            assert counters == (62, 0, 1)
        else:
            assert not events and counters == (53, 0, 5)
    print("Verified four slot 4 release flag combinations")
    # End of the state 11 transform through the state 12 bone lookup.
    start = 0xc000 + 441 * 4
    assert raw[start:start + 292] == linked[start:start + 292]
    # State 12 transform arguments through the state 13 position address setup.
    start, stop = 0xc000 + 520 * 4, 0xc000 + 581 * 4
    assert raw[start:stop] == linked[start:stop]
    # State 13 parent and program stores through the start of the state 22 transform.
    start = 0xc000 + 594 * 4
    assert raw[start:start + 208] == linked[start:start + 208]
    # State 22 transform tail through the state 32 fade and the next scale setup.
    start = 0xc000 + 656 * 4
    assert raw[start:start + 488] == linked[start:start + 488]
    setup[0x11618] = 3
    for state, timer, program in ((11, 24, None), (11, 25, 5), (12, 52, None),
                                  (12, 53, 8), (13, 53, None), (13, 54, 8),
                                  (22, 19, None), (22, 20, 7),
                                  (40, 0, 3)):
        observed = signals + scale_fields if state == 11 else signals
        if state == 12:
            observed += (0x73e0, 0x73e4, 0x73e8, 0x73ec, 0x73bc)
        traces = [dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                    signals=observed, widths=setup)
                  for blob, length in ((raw, 6032), (linked, size))]
        assert traces[0] == traces[1], (state, timer)
        animations = [args for fn, args in traces[0][0] if fn == BASE + 0x19d70]
        assert [args[5] for args in animations] == ([] if program is None else [program])
        if state == 11:
            transforms = [args for fn, args in traces[0][0] if fn == BASE + 0x16d98]
            scale = traces[0][2][-4:]
            if timer == 24:
                assert not transforms and scale == (404, 405, 406, 407)
            else:
                assert transforms == [tuple(BASE + addr for addr in
                                            (0x77b0, 0xcf0, 0xab0, 0x7130, 0x7750, 0x7270))]
                assert scale == tuple(map(bits, (1, 1, 1, 0.08000000566244125)))
        if state == 12:
            scale = traces[0][2][-5:-1]
            position_w = traces[0][2][-1]
            transforms = [args for fn, args in traces[0][0] if fn == BASE + 0x16d98]
            if timer == 52:
                assert scale == (404, 405, 406, 407)
                assert position_w == 408 and not transforms
            else:
                assert position_w == bits(1.0)
                assert transforms == [tuple(BASE + addr for addr in
                                            (0x7cf0, 0xcf0, 0xab0, 0x7390, 0x7750, 0x73c0))]
                assert scale == tuple(map(bits, (1, 1, 1, 0.05)))
                nodes = [args for fn, args in traces[0][0] if fn == BASE + 0x15578]
                assert nodes == [(BASE + 0x73c0, BASE + 0xcf0), (BASE + 0x7390, BASE + 0xcf0)]
        if state == 13 and timer == 54:
            for blob, length in restart_images:
                calls = dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                          signals=observed, widths=setup)[0]
                assert [args for fn, args in calls if fn == BASE + 0x19d70] == [
                    (BASE + 0x8fb0, BASE + 0xd30, BASE + 0x7ba0, programs, BASE + 0x1c130, 8)]
            transforms = [args for fn, args in traces[0][0] if fn == BASE + 0x16d98]
            assert transforms == [tuple(BASE + addr for addr in
                                        (0x7ba0, 0xcf0, 0xab0, 0x7360, 0x7750, 0x73c0))]
        if state == 22 and program == 7:
            assert animations[0][:3] == (BASE + 0x8db0, BASE + 0xd30, BASE + 0x7900)
            assert animations[0][4] == BASE + 0x1c130
    print("Verified nine animation setup and timer boundary cases")
    cases = [(62, 7), (62, 8), (62, 30), (63, 29), (63, 30),
             (72, 1), (72, 2), (73, 89), (73, 90), (10000, 0),
             (999, 0x7fffffff), (999, 0xffffffff)]
    for state, timer in cases:
        def trace(blob, length):
            return dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                     signals=signals, widths=widths, total=0x7fffffff)
        retail = trace(raw, 6032)
        assert trace(linked, size) == retail, (state, timer)
        events, (next_state, total, ticks), flags, *_ = retail
        assert total == 0x80000000
        assert ticks == (1 if state == 62 and timer >= 8 else (timer + 1) & 0xffffffff)
        calls = [(fn - BASE, args) for fn, args in events]
        if state == 62 and timer >= 8:
            assert next_state == 63 and calls[-1] == (0x10410, (BASE + 0x6e30, 0, bits(1/29), bits(1/29)))
        elif (state, timer) in [(63, 30), (72, 2)]:
            assert next_state == state + 1
            assert calls == [(0x106e0, (BASE + 0x6f30, bits(1/30 if state == 63 else 0.1), 1))]
        elif state == 10000 or (state, timer) == (73, 90):
            assert next_state == 10000 and flags == (10000,) * 4
            assert calls[0] == (0x14ad0, (BASE + 0x6d30, 0, bits(0.1), bits(1)))
            assert [fn for fn, _ in calls[1:]] == [0x11cc8, 0x11bc0, 0x1adc8]
        else:
            assert next_state == state and calls == []
    blur_fields = tuple(0x6e30 + off for off in (*range(0x20, 0x40, 4), 0x60, 0x64))
    color_fields = tuple(range(0x6f50, 0x6f70, 4))
    fade_out = (255, 255, 255, 128, 255, 255, 255, 0)
    fade_in = (255, 255, 255, 0, 255, 255, 255, 128)
    blur = (64, 64, 64, 0, 128, 128, 128, 64, 1, 0.9)
    for state, threshold, values in ((32, 9, fade_out), (62, 8, blur),
                                     (63, 30, fade_in), (72, 2, fade_out)):
        fields = blur_fields if state == 62 else color_fields
        for timer in (threshold - 1, threshold):
            traces = [dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                        signals=fields, widths=setup if state == 32 else widths)
                      for blob, length in ((raw, 6032), (linked, size))]
            assert traces[0] == traces[1], (state, timer)
            expected = tuple(map(bits, values)) if timer == threshold else tuple(range(400, 400 + len(fields)))
            assert traces[0][2] == expected, (state, timer)
            if state == 62 and timer == threshold:
                assert traces[0][0][0] == (BASE + 0xfd50, tuple(BASE + off for off in
                                                             (0x6e30, 0xd30, 0x7360, 0xab0)))
    print("Verified blur setup and all fade channels at four timer boundaries")
    # Verify both the timer transition and direct entry into the shutdown fade.
    # Seed the fourth color channel as well. Only RGB and the four ambient factors change.
    light_words = tuple(0x6d30 + offset for offset in (*range(0x30, 0x40, 4), *range(0x60, 0x70, 4)))
    for state, timer in ((73, 89), (73, 90), (10000, 0)):
        expected = tuple(range(400, 408)) if (state, timer) == (73, 89) else (
            bits(1), bits(1), bits(1), 403, bits(1), bits(1), bits(1), bits(1))
        for blob, length in ((raw, 6032), (linked, size)):
            result = dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                       signals=light_words, widths=widths)
            assert result[2] == expected, (state, timer, result[2])
    print("Verified shutdown light color and ambient factors at the frame 90 boundary")
    # State 63 branches to the common call, while state 72 calls it directly.
    for state, last in ((63, 1303), (72, 1434)):
        start = ENTRY - BASE + (last - 20) * 4
        assert raw[start:start + 88] == linked[start:start + 88], state
    color_words = tuple(range(0x6f50, 0x6f70, 4))
    for state, timer, alpha in ((63, 30, (0, 128)), (72, 2, (128, 0))):
        for blob, length in ((raw, 6032), (linked, size)):
            result = dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                       signals=color_words, widths=widths)
            assert result[2] == tuple(map(bits, (255, 255, 255, alpha[0],
                                                 255, 255, 255, alpha[1])))
    cleanup = ((0x6e30, 0x103a8, 0xfdd8), (0x91b0, 0x19ec8, 0x19dc0),
               (0x8fb0, 0x19ec8, 0x19dc0), (0x5280, 0xddc8, 0xdca0),
               (0x52c0, 0xddc8, 0xdca0), (0x5120, 0xfaa0, 0xf8b8),
               (0x5180, 0xfaa0, 0xf8b8), (0x51e0, 0xfcc8, 0xfb78),
               (0x5230, 0xfcc8, 0xfb78))
    expected = [(BASE + fn, (BASE + obj,)) for obj, first, second in cleanup
                for fn in (first, second)]
    cleanup_widths = {fn - BASE: 1 for fn, _ in expected}
    for timer in (0, 1, 2, 0xffffffff):
        traces = [dispatch['trace'](blob, length, 71, timer, entry=ENTRY,
                                    signals=signals, widths=cleanup_widths)
                  for blob, length in ((raw, 6032), (linked, size))]
        assert traces[0] == traces[1]
        assert traces[0][0] == (expected if timer in (1, 2) else [])
    print("Verified 16 retail/linked scene cases, both RGBA endpoints and all 18 cleanup calls")


if __name__ == '__main__':
    main()
