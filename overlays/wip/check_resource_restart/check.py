"""Compare timed resource and countdown messages with retail in three scenes."""
from pathlib import Path
import runpy
import tempfile

WIP = Path(__file__).resolve().parents[1]
dispatch = runpy.run_path(str(WIP / '09208/check_dispatch/check.py'))
ROOT, BASE = dispatch['ROOT'], dispatch['BASE']


def images(scene, entry):
    raw = (ROOT / f'build/overlay-audit/overlay-group11-file{scene}.bin').read_bytes()
    suffix = f'{entry:04x}' if scene == '09614' else f'{BASE + entry:08x}'
    directory = WIP if scene == '09614' else ROOT / 'overlays/group11'
    source = directory / scene / f'ovl_{scene}_{suffix}.c'
    with tempfile.TemporaryDirectory() as work:
        image, size = dispatch['rebuild'](Path(work), source, BASE + entry)
    linked = bytearray(raw)
    linked[entry:entry + len(image)] = image
    return raw, linked, size


def check(scene, entry, length, stop, animate, resource, countdown, node):
    raw, linked, size = images(scene, entry)
    assert size == length and linked[entry:entry + length] == raw[entry:entry + length], scene
    if scene == '09653':
        scale, transform, visit, shift = 0x14b40, 0x16360, 0x163e8, 0
    else:
        scale, transform, visit, shift = 0x14848, 0x16068, 0x160f0, 0x10
    widths = {scale: 2, transform: 6, visit: 2, animate: 6, resource: 6, countdown: 2}
    # State 22 installs a second transform before falling through to the particle sequence.
    widths[0xfa60 if scene == '09653' else 0xf768] = 2
    scale_node = 0x72b0 + shift
    signals = tuple(scale_node + i for i in range(0x20, 0x30, 4))
    traces = [dispatch['trace'](blob, count, 22, 17, entry=BASE + entry,
                                signals=signals, widths=widths)
              for blob, count in ((raw, length), (linked, size))]
    assert traces[0] == traces[1], (scene, 22)
    events, counters, vector, *_ = traces[0]
    assert counters == (52, 0, 1)
    assert vector == tuple(map(dispatch['bits'], (1, 1, 1, 0.03)))
    assert events[:2] == [
        (BASE + scale, (BASE + scale_node, BASE + 0xd00)),
        (BASE + transform, (BASE + 0x7910 + shift, BASE + 0xd00, BASE + 0xac0,
                            BASE + 0x7140 + shift, BASE + 0x7760 + shift, BASE + scale_node)),
    ]
    print(f'{scene} verified state 22 scale and transform through state 52 against retail')

    # From the end of register setup through the first bone lookup in state 12.
    if scene == '09653':
        start = entry + 8 * 4
        assert raw[start:start + 1600] == linked[start:start + 1600], scene
    else:
        # Scene 09657 matches through the position and component address setup in state 13.
        end = entry + 482 * 4
        assert raw[entry:end] == linked[entry:end], scene
        # From the last state 13 transform stores through the state 32 scale setup.
        start, end = entry + 484 * 4, entry + 595 * 4
        assert raw[start:end] == linked[start:end], scene

    bone = 0x10be0 if scene == '09653' else 0x108e8
    widths[bone] = 3
    signals = tuple(offset + shift for offset in (0x73cc, 0x739c))
    traces = [dispatch['trace'](blob, count, 11, 0, entry=BASE + entry,
                                signals=signals, widths=widths)
              for blob, count in ((raw, length), (linked, size))]
    assert traces[0] == traces[1], (scene, 11)
    events, counters, vector, *_ = traces[0]
    assert counters == (52, 0, 1)
    assert vector == (dispatch['bits'](1), dispatch['bits'](1))
    assert [fn - BASE for fn, _ in events[:9]] == [
        scale, transform, scale, scale, bone, transform, scale, bone, transform,
    ]
    assert events[0] == (BASE + scale, (BASE + 0x7280 + shift, BASE + 0xd00))
    assert events[4][1] == (BASE + 0x70a0 + shift, 17, BASE + 0x73c0 + shift)
    assert events[7][1] == (BASE + 0x70a0 + shift, 23, BASE + 0x7390 + shift)
    # State 13 can also start directly, without the state 12 message in the stack slot.
    direct = [dispatch['trace'](blob, count, 13, 0, entry=BASE + entry,
                                signals=signals, widths=widths)
              for blob, count in ((raw, length), (linked, size))]
    assert direct[0] == direct[1], (scene, 13)
    expected = (BASE + 0x7bb0 + shift, BASE + 0xd00, BASE + 0xac0,
                BASE + 0x7370 + shift, BASE + 0x7760 + shift, BASE + 0x73d0 + shift)
    assert direct[0][0][2] == events[8] == (BASE + transform, expected)
    assert direct[0][2][1] == dispatch['bits'](1)
    print(f'{scene} verified state 11 through both bone attachments against retail')

    signals = tuple(0x7420 + shift + i for i in range(0, 16, 4))
    data = 0x1b6f0 if scene == '09653' else 0x1b400
    programs = 0x880800
    # State 32 prepares program 10 before control reaches the state 40 animation.
    block = entry + 4 * (587 if scene == '09653' else 619)
    assert raw[block:block + 64] == linked[block:block + 64], (scene, 32)
    colors = tuple(0x6f40 + shift + offset for offset in range(0x20, 0x40, 4))
    traces = []
    for blob, count in ((raw, length), (linked, size)):
        image = bytearray(blob)
        image[data + 0x2c:data + 0x30] = programs.to_bytes(4, 'little')
        traces.append(dispatch['trace'](image, count, 32, 0, entry=BASE + entry,
                                        signals=signals + colors, widths=widths))
    assert traces[0] == traces[1], (scene, 32)
    assert traces[0][2][-8:] == tuple(map(dispatch['bits'], (255, 255, 255, 128, 255, 255, 255, 0)))
    animations = [args for fn, args in traces[0][0] if fn == BASE + animate]
    assert animations[0] == (BASE + 0x8ec0 + shift, BASE + 0xd40, BASE + 0x7a60 + shift,
                             programs, BASE + data, 10)
    print(f'{scene} verified state 32 program 10 arguments and 64 linked bytes')

    traces = []
    for blob, count in ((raw, length), (linked, size)):
        image = bytearray(blob)
        image[data + 0x2c:data + 0x30] = programs.to_bytes(4, 'little')
        traces.append(dispatch['trace'](image, count, 40, 0, entry=BASE + entry,
                                        signals=signals, widths=widths))
    assert traces[0] == traces[1], scene
    events, _, vector, *_ = traces[0]
    assert vector == tuple(map(dispatch['bits'], (1, 1, 1, 0.12)))
    assert [fn - BASE for fn, _ in events[:4]] == [scale, transform, visit, animate]
    obj = BASE + 0x7e50 + shift
    assert events[1][1] == (obj, BASE + 0xd00, BASE + 0xac0, BASE + 0x6e00 + shift,
                            BASE + 0x7760 + shift, BASE + 0x7400 + shift)
    visited, flags = events[2][1]
    assert visited == obj and (flags >> 8) & 0xff == 0xff
    assert events[3][1] == (BASE + 0x91c0 + shift, BASE + 0xd40, obj, programs, BASE + data, 3)
    # From the last state 40 transform stores through the start of the state 51 resource lookup.
    first, end = (653, 755) if scene == '09653' else (685, 778)
    block = slice(entry + first * 4, entry + end * 4)
    assert raw[block] == linked[block], (scene, 40, 51)
    print(f'{scene} verified state 40 scale, transform, visit and animation against retail')

    widths = {stop: 1, animate: 6, resource: 6, countdown: 2}
    scale_words = tuple(0x72a0 + shift + i for i in range(0, 16, 4))
    # From the resource lookup through the delay slot of the program 4 call.
    block = entry + 4 * (715 if scene == '09653' else 738)
    assert raw[block:block + 152] == linked[block:block + 152], (scene, 51)
    for start in (50, 51):
        traces = []
        for blob, count in ((raw, length), (linked, size)):
            image = bytearray(blob)
            image[data + 0x2c:data + 0x30] = programs.to_bytes(4, 'little')
            traces.append(dispatch['trace'](image, count, start, 17, entry=BASE + entry,
                                            signals=scale_words, widths=widths))
        assert traces[0] == traces[1], (scene, start)
        events, counters, vector, *_ = traces[0]
        assert counters == (52, 0, 1)
        assert vector == tuple(map(dispatch['bits'], (1, 1, 1, 0.0385)))
        assert events[:2] == [(0x2b49a0, (0x880000, 5, 0)), (0x14d3f0, (7, 1, 0x900000))]
        assert [fn - BASE for fn, _ in events[2:]] == [animate, resource, countdown]
        assert events[2][1] == (BASE + 0x8cc0 + shift, BASE + 0xd40, BASE + 0x77c0 + shift,
                                programs, BASE + data, 4)
        first = BASE + 0x9b30 + shift
        assert events[3][1] == (first, BASE + 0xd00, BASE + 0xac0, BASE + 0x7140 + shift, 0x880000, 2)
        assert events[4][1] == (first, 0)
    print(f'{scene} verified scale and resource setup from states 50 and 51 against retail')

    # Include the scale threshold, timer gate and stop call before the slot 4 restart.
    block = entry + 4 * (779 if scene == '09653' else 802)
    assert raw[block:block + 264] == linked[block:block + 264], (scene, 52)
    restart_scale = tuple(0x73f0 + shift + i for i in range(0, 16, 4))
    for timer in (0, 66, 67, 68, 0x7fffffff, 0xffffffff):
        traces = []
        for blob, count in ((raw, length), (linked, size)):
            image = bytearray(blob)
            image[data + 0x2c:data + 0x30] = programs.to_bytes(4, 'little')
            traces.append(dispatch['trace'](image, count, 52, timer, entry=BASE + entry,
                                            signals=restart_scale, widths=widths))
        assert traces[0] == traces[1], (scene, timer)
        events, (state, _, _), vector, *_ = traces[0]
        if 67 <= timer <= 0x7fffffff:
            assert state == 53
            assert [fn - BASE for fn, _ in events] == [stop, animate, resource, countdown]
            assert vector == tuple(map(dispatch['bits'], (1, 1, 1, 0.044999998)))
            animation = BASE + 0x90c0 + shift
            assert events[0][1] == (animation,)
            assert events[1][1] == (animation, BASE + 0xd40, BASE + 0x7d00 + shift,
                                    programs, BASE + data, 6)
            assert events[2][1] == (BASE + node, BASE + 0xd00, BASE + 0xac0,
                                    BASE + 0x5290, 0x880000, 5)
            assert events[3][1] == (BASE + node, 0)
        else:
            assert state == 52 and not events
            assert vector == (400, 401, 402, 403)
    print(f'{scene} verified six resource restart paths against retail')

    # From the last state 51 resource stores through the state 62 fade and shutdown.
    first = 766 if scene == '09653' else 789
    assert size == length
    end = length // 4
    block = slice(entry + first * 4, entry + end * 4)
    assert raw[block] == linked[block], (scene, 51, "return")
    traces = [dispatch['trace'](blob, count, 61, 0, entry=BASE + entry,
                                signals=(), widths=widths)
              for blob, count in ((raw, length), (linked, size))]
    assert traces[0] == traces[1], scene
    events, counters, *_ = traces[0]
    animation = BASE + 0x8fc0 + shift
    component = BASE + 0x7bb0 + shift
    restart = BASE + 0x9b68 + shift
    assert counters == (62, 0, 1)
    assert [fn for fn, _ in events] == [0x2dd0b0, BASE + stop, BASE + animate,
                                        BASE + resource, BASE + countdown]
    assert events[1][1] == (animation,)
    assert events[2][1][:3] == (animation, BASE + 0xd40, component)
    assert events[2][1][5] == 0
    assert events[3][1] == (restart, BASE + 0xd00, component, BASE + 0xa30, 0x880000, 3)
    assert events[4][1] == (restart, 0)
    print(f'{scene} verified state 61 animation, resource and countdown against retail')


def check_state21(raw, linked, size):
    for timer in (1, 2, 3):
        traces = [dispatch['trace'](blob, count, 21, timer, entry=BASE + 0xd248,
                                    signals=(), widths={0x1b160: 2})
                  for blob, count in ((raw, 6312), (linked, size))]
        assert traces[0] == traces[1], timer
        events, (state, _, ticks), *_ = traces[0]
        expected = [(BASE + 0x1b160, (BASE + slot, 0)) for slot in (0x62d0, 0x64d0)]
        assert events == (expected if timer >= 2 else [])
        assert (state, ticks) == (21 + (timer >= 2), timer + 1)
    print('09614 verified both state 21 slot messages at frames 1 to 3')


def check_pair(raw, linked, size):
    # State 91 exit and the scale setup, joint query, animation stores and loop branch.
    for first, end in ((1242, 1278), (1279, 1286), (1288, 1361)):
        start, stop = 0xd248 + first * 4, 0xd248 + end * 4
        assert raw[start:stop] == linked[start:stop], (first, end)
    widths = {0x16a10: 2, 0x12ab0: 3, 0x18230: 6, 0x1b208: 6}
    vector_w = (BASE + 0x502c, BASE + 0x505c)
    scale = BASE + 0x4f40
    scale_words = tuple(scale + 0x20 + 4 * i for i in range(4))
    state_words = tuple(BASE + 0x5c90 + 0x150 * i + 0x14c for i in range(2))
    sentinels = (0x12345678, 0xabcdef98)
    for timer in (31, 32, 33):
        traces = []
        for blob, count in ((raw, 6312), (linked, size)):
            scene = bytearray(blob)
            # Exercise the runtime program pointer independently of the static animation data.
            scene[0x1d5ec:0x1d5f0] = (0x880800).to_bytes(4, 'little')
            for address, word in zip(state_words, sentinels):
                offset = address - BASE
                scene[offset:offset + 4] = word.to_bytes(4, 'little')
            traces.append(dispatch['trace'](scene, count, 92, timer, entry=BASE + 0xd248,
                                            signals=(), widths=widths, observed_words=state_words + scale_words + vector_w))
        assert traces[0] == traces[1], timer
        events, (state, _, ticks), *_ = traces[0]
        if timer < 32:
            assert traces[0][-8:-6] == sentinels
            assert not events and (state, ticks) == (92, 32)
            continue
        assert (state, ticks) == (93, 1)
        assert traces[0][-8:-6] == tuple((word & 0xffffff00) | 1 for word in sentinels)
        assert traces[0][-2:] == (dispatch['bits'](1.0),) * 2
        assert traces[0][-6:-2] == tuple(dispatch['bits'](v) for v in (1.0, 1.0, 1.0, 0.05))
        assert len(events) == 9
        assert events[0] == (BASE + 0x16a10, (scale, BASE + 0xf70))
        for i, joint in enumerate((0xfc, 0x122)):
            vector = BASE + 0x5000 + 0x30 * i
            transform = BASE + 0x5c90 + 0x150 * i
            animation = BASE + 0x66d0 + 0x100 * i
            init, query, link, start = events[1 + 4 * i:5 + 4 * i]
            assert init == (BASE + 0x16a10, (vector, BASE + 0xf70))
            assert query == (BASE + 0x12ab0, (BASE + 0x4b90, joint, vector + 0x20))
            assert link == (BASE + 0x18230, (transform, BASE + 0xf70, BASE + 0xd30,
                                             vector, BASE + 0xd00, scale))
            assert start == (BASE + 0x1b208, (animation, BASE + 0xfb0, transform,
                                             0x880800, BASE + 0x1d5c0, 5))
    print('09614 verified both animation nodes and the state 92 timer boundary')


def check_state32(raw, linked, size):
    # From the end of state 30 through the state 60 fade and into state 61.
    start, stop = 0xd248 + 540 * 4, 0xd248 + 660 * 4
    assert raw[start:stop] == linked[start:stop]
    fields = (*range(0x42d0, 0x42f0, 4), 0x4310, 0x4314)
    bits = dispatch['bits']
    for timer in (89, 90, 91):
        traces = [dispatch['trace'](blob, count, 32, timer, entry=BASE + 0xd248,
                                    signals=fields, widths={0x111d8: 4, 0x11898: 4})
                  for blob, count in ((raw, 6312), (linked, size))]
        assert traces[0] == traces[1], timer
        events, counters, values, *_ = traces[0]
        if timer < 90:
            assert not events and counters == (32, 0, 90) and values == tuple(range(400, 410))
            continue
        assert counters == (60, 0, timer + 1), counters
        assert events == [
            (BASE + 0x111d8, (BASE + 0x42b0, BASE + 0xfb0, BASE + 0x4dc0, BASE + 0xd30)),
            (BASE + 0x11898, (BASE + 0x42b0, 0, bits(0.05), bits(0.05))),
        ], events
        assert values == tuple(map(bits, (64, 64, 64, 0, 128, 128, 128, 64, 1, 0.9)))
    print('09614 verified state 32 colors and rates at frames 89 to 91')


def check_grayscale(raw, linked, size):
    # State 102 parent store, emitter call, fade and resource setup.
    start, stop = 0xd248 + 1034 * 4, 0xd248 + 1041 * 4
    assert raw[start:stop] == linked[start:stop]
    start, stop = 0xd248 + 1045 * 4, 0xd248 + 1132 * 4
    assert raw[start:stop] == linked[start:stop]
    # From the last trail launch through the state 71 and 21 messages to the state 101 matrix setup.
    start, stop = 0xd248 + 776 * 4, 0xd248 + 981 * 4
    assert raw[start:stop] == linked[start:stop]
    widths = {0x11920: 2, 0x11b28: 3, 0x11b78: 3, 0x111b8: 1, 0x1b360: 1,
              0x1a998: 6, 0x1a960: 2, 0xf720: 6}
    channels = tuple(range(0x4a50, 0x4a70, 4))
    bits = dispatch['bits']
    for state, threshold, start, end, rate in ((60, 117, 0, 255, 0.125),
                                               (62, 8, 255, 0, 0.05),
                                               (102, 12, 180, 0, 1/30)):
        for timer in (threshold - 1, threshold, threshold + 1):
            traces = [dispatch['trace'](blob, count, state, timer, entry=BASE + 0xd248,
                                        signals=channels, widths=widths)
                      for blob, count in ((raw, 6312), (linked, size))]
            assert traces[0] == traces[1], (state, timer)
            events, _, values, *_ = traces[0]
            fade = BASE + (0x11b78 if state == 102 else 0x11b28)
            if timer < threshold:
                assert not events
                continue
            assert [args for fn, args in events if fn == fade] == [(BASE + 0x4a30, bits(rate), 1)]
            assert values == tuple(map(bits, (start, start, start, 128, end, end, end, 128)))
            if state == 102:
                assert events[0] == (BASE + 0xf720, (BASE + 0x6ad0, BASE + 0xfb0, 0, 0,
                                                     BASE + 0x4ca0, BASE + 0x56c0))
            if state == 62:
                node = BASE + 0xabc0
                assert events[2] == (BASE + 0x1a998, (node, BASE + 0xf70, BASE + 0xd30,
                                                     BASE + 0x4c80, BASE + 0x1ec70, 2))
                assert events[3] == (BASE + 0x1a960, (node, 0))
                assert traces[0][1] == (40, 0, 1)
    print('09614 verified nine grayscale transitions and timer boundaries')


def check_trail(raw, linked, size):
    # Actor address and translation through the effect call and position setup.
    start, stop = 0xd248 + 658 * 4, 0xd248 + 695 * 4
    assert raw[start:stop] == linked[start:stop]
    # Position call, rotation initialization, scale, transform link and trail launch.
    start, stop = 0xd248 + 697 * 4, 0xd248 + 763 * 4
    assert raw[start:stop] == linked[start:stop]
    widths = {0x19ae8: 5, 0x16ee0: 3, 0xf038: 3, 0x16a10: 2, 0x17578: 2,
              0x18230: 6, 0x1b208: 6, 0x1b128: 2, 0x182b8: 2}
    trail_position = tuple(BASE + 0x4f00 + 4 * axis for axis in range(4))
    trail_scale = tuple(BASE + 0x4f30 + 4 * axis for axis in range(4))
    for timer in (6, 7, 8):
        traces = []
        for blob, count in ((raw, 6312), (linked, size)):
            scene = bytearray(blob)
            scene[0x4be8:0x4bec] = (0x880900).to_bytes(4, "little")
            flag = 0x85 if timer == 7 else 0x42
            scene[0xf6c] = flag
            # Supply the earlier transform's scale node and a nonzero program table.
            scene[0x54a4:0x54a8] = (BASE + 0x4e50).to_bytes(4, 'little')
            scene[0x1d5ec:0x1d5f0] = (0x880800).to_bytes(4, 'little')
            traces.append(dispatch['trace'](scene, count, 61, timer, entry=BASE + 0xd248,
                                            signals=(0x4960, 0x4964, 0x4d00, 0x4d04, 0x4d08, 0x65b0), widths=widths,
                                            observed_words=trail_position + trail_scale + (BASE + 0x59ec, BASE + 0x54a0,
                                                                          BASE + 0x54a8, BASE + 0x4e7c)))
        assert traces[0] == traces[1], timer
        events, (state, _, _), fields, *_ = traces[0]
        if timer < 7:
            assert not events and state == 61 and fields == tuple(range(400, 406))
            continue
        assert fields[:2] == (0x880900, 0x72), fields
        assert fields[2:5] == tuple(map(dispatch['bits'], (0.5, 5, 0)))
        assert fields[5] == BASE + 0x9c0
        assert (BASE + 0x1b128, (BASE + 0x64d0, 0x21)) in events
        assert events[1:3] == [
            (BASE + 0x16ee0, (BASE + 0x4cd0, BASE + 0xf70, BASE + 0x4810)),
            (BASE + 0xf038, (BASE + 0x44f0, BASE + 0xfb0, 255)),
        ]
        # Only byte 5 changes after the preceding 0x21 command.
        assert (BASE + 0x182b8, (BASE + 0x5360, (flag << 8) | 0x21)) in events
        assert events[3:5] == [
            (BASE + 0x16a10, (BASE + 0x4ee0, BASE + 0xf70)),
            (BASE + 0x17578, (BASE + 0x5150, BASE + 0xf70)),
        ]
        assert traces[0][-12:-8] == tuple(map(dispatch['bits'], (0, 0, 5, 1)))
        assert traces[0][-8:-4] == tuple(map(dispatch['bits'], (1, 1, 1, 1.08)))
        assert (BASE + 0x18230, (BASE + 0x58a0, BASE + 0xf70, BASE + 0x5360,
                                 BASE + 0x4ee0, BASE + 0x5150, BASE + 0x4f10)) in events
        active, position, rotation, scale_w = traces[0][-4:]
        assert state == 62 and (active & 0xff) == 1
        assert (position, rotation) == (BASE + 0x4c80, BASE + 0x5120)
        assert scale_w == dispatch['bits'](0.126)
        starts = [args for fn, args in events if fn == BASE + 0x1b208]
        assert starts == [(BASE + node, BASE + 0xfb0, BASE + transform, 0x880800, BASE + 0x1d5c0, index)
                          for node, transform, index in ((0x64d0, 0x58a0, 7), (0x69d0, 0x5360, 4))]
    print('09614 verified both trail messages and the state 61 timer boundary')


def check_motion_reset(raw, linked, size):
    obj = dispatch['OBJ']
    traces = [dispatch['trace'](blob, count, 71, 34, entry=BASE + 0xd248,
                                signals=(), widths={0x12810: 2, 0x12730: 2},
                                observed_words=(obj + 0x1c, obj + 0x20))
              for blob, count in ((raw, 6312), (linked, size))]
    assert traces[0] == traces[1]
    events, counters, *_ = traces[0]
    assert events == [(BASE + 0x12810, (BASE + 0x4b90, 0)),
                      (BASE + 0x12730, (BASE + 0x4b90, 1))]
    assert counters == (72, 0, 35)
    assert traces[0][-2:] == tuple(map(dispatch['bits'], (1, 0.01)))
    print('09614 verified state 71 character flag and motion steps')


    # State 80 position query, timer reset and motion update through the
    # state 91 character ID and position setup through the Z constant.
    start, stop = 0xd248 + 1132 * 4, 0xd248 + 1240 * 4
    assert raw[start:stop] == linked[start:stop]
    bits = dispatch['bits']
    traces = []
    for blob, count in ((raw, 6312), (linked, size)):
        scene = bytearray(blob)
        for offset, value in ((0x4f94, 15), (0x4f98, -30)):
            scene[offset:offset + 4] = bits(value).to_bytes(4, 'little')
        traces.append(dispatch['trace'](scene, count, 80, 23, entry=BASE + 0xd248,
                                        signals=(0x51d0, 0xacc0), widths={0x12e30: 2},
                                        observed_words=(BASE + 0x4f94, BASE + 0x4f98)))
    assert traces[0] == traces[1]
    events, counters, values, *_ = traces[0]
    assert events == [(BASE + 0x12e30, (BASE + 0x4af0, BASE + 0x4f90))]
    assert counters == (81, 0, 1) and values == (0, 800), (counters, values)
    assert traces[0][-2:] == (bits(-45), bits(130))
    print('09614 verified state 80 rotation, motion and controller signal')


    # The rotation address still uses a2 for its high half instead of v1.
    # Check both instructions, including the dependency between them.
    for blob in (raw, linked):
        high = int.from_bytes(blob[stop:stop + 4], 'little')
        low = int.from_bytes(blob[stop + 4:stop + 8], 'little')
        reg = (high >> 16) & 31
        assert reg in (3, 6)
        assert high == 0x3c0001b0 | (reg << 16)
        assert low == 0x240351b0 | (reg << 21)

    widths = {0x1b360: 1, 0x1b258: 1, 0x12ae8: 2}
    for actor in (1, 255):
        traces = []
        for blob, count in ((raw, 6312), (linked, size)):
            scene = bytearray(blob)
            scene[0xb84:0xb88] = actor.to_bytes(4, 'little')
            # Identity plus a translation, with exactly representable coordinates.
            for i, value in enumerate((1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 2, -3, 5, 1)):
                offset = 0x56a0 + 4 * i
                scene[offset:offset + 4] = dispatch['bits'](value).to_bytes(4, 'little')
            traces.append(dispatch['trace'](scene, count, 91, 23, entry=BASE + 0xd248,
                                            signals=(0x4f90, 0x4f94, 0x4f98, 0x4f9c, 0x51d0),
                                            widths=widths))
        assert traces[0] == traces[1], actor
        events, (state, _, timer), values, *_ = traces[0]
        assert (state, timer) == (92, 1)
        assert values == tuple(map(dispatch['bits'], (-10, 0, -60, 1, 0)))
        assert dict(events)[0x2dce08][2] == tuple(map(dispatch['bits'], (2, -3, 35, 1)))
        assert events[-2] == (0x1ce050, (actor, 0xb3))
    print('09614 verified the state 91 transform, rotation reset and motion arguments')


def check_first_animation(raw, linked, size):
    # Controller entry, character setup and the first animation through the next state threshold.
    for first, end in ((0, 177), (272, 279), (282, 411), (419, 451)):
        start, stop = 0xd248 + first * 4, 0xd248 + end * 4
        assert raw[start:stop] == linked[start:stop], (first, end)
    widths = {0x16a10: 2, 0x17578: 2, 0x18230: 6, 0x12fb8: 4, 0x128b8: 2,
              0x12b58: 2, 0x127d8: 2, 0x12730: 2, 0x126c0: 2, 0x12ca8: 2, 0x1b208: 6}
    for timer in (9, 10, 11):
        traces = []
        for blob, count in ((raw, 6312), (linked, size)):
            scene = bytearray(blob)
            scene[0x4cb0:0x4cbc] = b''.join(dispatch['bits'](v).to_bytes(4, 'little') for v in (3, -7, 9))
            scene[0x1d5ec:0x1d5f0] = (0x880800).to_bytes(4, 'little')
            traces.append(dispatch['trace'](scene, count, 12, timer, entry=BASE + 0xd248,
                                            signals=(0x535c, 0x4e10, 0x4e14, 0x4e18, 0x4e1c),
                                            widths=widths,
                                            observed_words=tuple(BASE + 0x4f90 + n * 4 for n in range(4))))
        assert traces[0] == traces[1], timer
        events, counters, values, *_ = traces[0]
        if timer < 10:
            assert not events and counters == (12, 0, 10) and values == tuple(range(400, 405))
            continue
        assert counters == (30, 0, 1) and (values[0] & 0xff) == 1
        assert traces[0][-4:] == tuple(map(dispatch['bits'], (3, -2, 54, 1)))
        assert events[0] == (BASE + 0x16a10, (BASE + 0x4f70, BASE + 0xf70))
        assert values[1:] == tuple(map(dispatch['bits'], (1, 1, 1, 0.175)))
        links = [args for fn, args in events if fn == BASE + 0x18230]
        assert links == [tuple(BASE + addr for addr in row) for row in
                         ((0x5750, 0xf70, 0x5600, 0x4f70, 0x51b0, 0x4fa0),
                          (0x5210, 0xf70, 0xd30, 0x4dc0, 0x5120, 0x4df0))]
        assert events[-1] == (BASE + 0x1b208, (BASE + 0x61d0, BASE + 0xfb0, BASE + 0x5210,
                                               0x880800, BASE + 0x1d5c0, 0))
    print('09614 verified both transforms and the first animation at frames 9 to 11')


def check_transform_start(raw, linked, size):
    # Position initialization call, adjustment, scale and first transform fields.
    start, stop = 0xd248 + 463 * 4, 0xd248 + 476 * 4
    assert raw[start:stop] == linked[start:stop]
    start, stop = 0xd248 + 480 * 4, 0xd248 + 501 * 4
    assert raw[start:stop] == linked[start:stop]
    # State 30 transform call through animation setup and the resource countdown.
    start, stop = 0xd248 + 504 * 4, 0xd248 + 540 * 4
    assert raw[start:stop] == linked[start:stop]
    widths = {0x16a10: 2, 0x12c00: 2, 0x18230: 6, 0x1b208: 6, 0x1a998: 6, 0x1a960: 2}
    signals = (0x4e44, 0x4e4c, 0x4e70, 0x4e74, 0x4e78, 0x4e7c, 0xacc0, 0x54ac)
    for timer in (79, 80, 81):
        traces = []
        for blob, count in ((raw, 6312), (linked, size)):
            scene = bytearray(blob)
            scene[0x1d5ec:0x1d5f0] = (0x880800).to_bytes(4, 'little')
            traces.append(dispatch['trace'](scene, count, 30, timer, entry=BASE + 0xd248,
                                            signals=signals, widths=widths))
        assert traces[0] == traces[1], timer
        events, counters, values, *_ = traces[0]
        if timer < 80:
            assert not events and counters == (30, 0, 80)
            assert values[-1] == 407
            continue
        assert counters == (31, 0, 1)
        assert (values[-1] & 0xff) == 1
        assert values[:-1] == (*map(dispatch['bits'], (-3, 1, 1, 1, 1, 0.35)), 160)
        assert [fn - BASE for fn, _ in events] == [0x16a10, 0x12c00, 0x16a10, 0x18230,
                                                   0x1b208, 0x1a998, 0x1a960]
        assert events[0][1] == (BASE + 0x4e20, BASE + 0xf70)
        assert events[2][1] == (BASE + 0x4e50, BASE + 0xf70)
        transform = BASE + 0x5360
        node = BASE + 0xab88
        assert events[3][1] == (transform, BASE + 0xf70, BASE + 0xd30, BASE + 0x4e20,
                                BASE + 0x5120, BASE + 0x4e50)
        assert events[4][1] == (BASE + 0x62d0, BASE + 0xfb0, transform, 0x880800, BASE + 0x1d5c0, 1)
        assert events[5][1] == (node, BASE + 0xf70, transform, BASE + 0xca0, BASE + 0x1ec70, 1)
        assert events[6][1] == (node, 0)
    print('09614 verified the state 30 transform, animation and resource at frames 79 to 81')


def check_shutdown(raw, linked, size):
    # State 94 animation call and resource setup through the shared epilogue.
    start = 0xd248 + 1411 * 4
    assert size == 6312
    assert raw[start:0xd248 + size] == linked[start:0xd248 + size]
    widths = {fn: 1 for fn in (0x1b360, 0x1b258, 0xf188, 0xf0a0, 0x11830, 0x11260,
                               0x13160, 0x13058, 0x1c260)}
    widths.update({0x12d88: 2, 0x12ae8: 2, 0x15f68: 4})
    channels = (0x49a0, 0x49a4, 0x49a8, 0x49d0, 0x49d4, 0x49d8, 0x49dc)
    for state, timer in ((95, 99), (95, 100), (95, 101), (10002, 0)):
        signals = channels if state == 95 else (0x4bfc,)
        traces = [dispatch['trace'](data, length, state, timer, entry=BASE + 0xd248,
                                    signals=signals, widths=widths)
                  for data, length in ((raw, 6312), (linked, size))]
        assert traces[0] == traces[1], (state, timer)
        events, _, values, *_ = traces[0]
        if state == 95:
            if timer < 100:
                assert not events
            else:
                assert events == [(BASE + 0x15f68, (BASE + 0x4970, 0, dispatch['bits'](0.05),
                                                   dispatch['bits'](1.0)))]
                assert values == (dispatch['bits'](1.0),) * len(channels)
        else:
            assert len(events) == 15 and values == (0,)
            position = dispatch['SP'] - 0x190 + 0x40
            for index, character in ((6, 0x4af0), (10, 0x4b90)):
                args = (BASE + character, position)
                assert events[index:index + 2] == [(BASE + 0x12d88, args), (BASE + 0x12ae8, args)]
    print('09614 verified the light fade at frames 99–101 and all 15 shutdown calls')


def check_animation_restart(raw, linked, size):
    # From the X store through both actor messages, the two restarts
    # and the first instructions of state 102. Includes the sp+0x60 argument.
    start, stop = 0xd248 + 985 * 4, 0xd248 + 1031 * 4
    assert raw[start:stop] == linked[start:stop]
    widths = {0x12768: 2, 0x12ae8: 2, 0x1b160: 2}
    for timer in (0, 1, 2):
        traces = [dispatch['trace'](blob, count, 101, timer, entry=BASE + 0xd248,
                                    signals=(), widths=widths)
                  for blob, count in ((raw, 6312), (linked, size))]
        assert traces[0] == traces[1], timer
        events, counters, *_ = traces[0]
        if timer == 0:
            assert not events and counters == (101, 0, 1)
            continue
        assert counters == (102, 0, timer + 1)
        assert events[0][0] == 0x2dce08 and events[0][1][0] == BASE + 0x56a0
        assert events[1] == (BASE + 0x12768, (BASE + 0x4af0, 0))
        assert events[2][0] == BASE + 0x12ae8 and events[2][1][0] == BASE + 0x4af0
        assert events[3:5] == [(BASE + 0x1b160, (BASE + slot, 1)) for slot in (0x62d0, 0x64d0)]
        assert events[5][0] == 0x1ce050 and events[5][1][1] == 0xb1
    print('09614 verified state 101 position and both animation restarts at frames 0 to 2')


def check_09614():
    raw, linked, size = images('09614', 0xd248)
    # State 0 initializes the translation before falling through to the light fade.
    start, stop = 0xd248 + 153 * 4, 0xd248 + 264 * 4
    assert raw[start:stop] == linked[start:stop]
    widths = {0x16ee0: 3, 0x1a998: 6, 0x1a960: 2, 0x15d58: 2, 0x15e88: 3}
    traces = [dispatch['trace'](blob, count, 0, 0, entry=BASE + 0xd248,
                                signals=(0x4cb0, 0x4cb4, 0x4cb8), widths=widths)
              for blob, count in ((raw, 6312), (linked, size))]
    assert traces[0] == traces[1]
    events, counters, values, *_ = traces[0]
    assert counters == (11, 0, 1)
    assert events[2] == (BASE + 0x16ee0, (BASE + 0x4c80, BASE + 0xf70, BASE + 0x5600))
    assert values == tuple(map(dispatch['bits'], (0, -50, 70)))
    print('09614 verified state 0 translation and fallthrough to state 11')
    check_first_animation(raw, linked, size)
    check_transform_start(raw, linked, size)
    check_motion_reset(raw, linked, size)
    check_trail(raw, linked, size)
    check_state32(raw, linked, size)
    check_grayscale(raw, linked, size)
    check_state21(raw, linked, size)
    check_pair(raw, linked, size)
    check_shutdown(raw, linked, size)
    check_animation_restart(raw, linked, size)
    widths = {0xf720: 6, 0x11b78: 3, 0x1a998: 6, 0x1a960: 2, 0x1b208: 6}
    # State 93 index, target and header stores through the start of state 94.
    start, stop = 0xd248 + 1365 * 4, 0xd248 + 1404 * 4
    assert raw[start:stop] == linked[start:stop]
    for state, threshold, index in ((93, 53, 5), (94, 60, 4), (102, 12, 3)):
        signals = (0x5350, 0x4d04, 0x4e10, 0x4e14, 0x4e18, 0x4e1c) if state == 94 else ()
        for timer in (threshold - 1, threshold, threshold + 1):
            traces = []
            for blob, count in ((raw, 6312), (linked, size)):
                scene = bytearray(blob)
                if state == 94:
                    # The animation table is populated at runtime.
                    scene[0x1d5ec:0x1d5f0] = (0x880800).to_bytes(4, 'little')
                traces.append(dispatch['trace'](scene, count, state, timer, entry=BASE + 0xd248,
                                                signals=signals, widths=widths))
            assert traces[0] == traces[1], (state, timer)
            events, (next_state, _, _), *_ = traces[0]
            if timer < threshold:
                assert next_state == state and not events
            else:
                assert next_state == state + 1
                node = BASE + 0xab50 + 0x38 * index
                assert events[-2][0] == BASE + 0x1a998
                assert events[-2][1][0] == node and events[-2][1][5] == index
                if state == 93:
                    assert events[-2][1][1:5] == (BASE + 0xf70, BASE + 0x5210, BASE + 0xca0, BASE + 0x1ec70)
                if state == 94:
                    values = tuple(map(dispatch['bits'], (2.5, 1, 1, 1, 0.122499995)))
                    assert traces[0][2] == (BASE + 0x4cd0, *values)
                    animation = (BASE + 0x61d0, BASE + 0xfb0, BASE + 0x5210, 0x880800, BASE + 0x1d5c0, 8)
                    assert events[0] == (BASE + 0x1b208, animation)
                    assert events[-2][1][1:4] == (BASE + 0xf70, BASE + 0x5210, BASE + 0xca0)
                if state == 102:
                    emitter = dict(events)[BASE + 0xf720]
                    target = events[-2][1][3]
                    assert target == BASE + 0x4c80
                    assert emitter[4:] == (target + 0x20, BASE + 0x56c0)
                assert events[-1] == (BASE + 0x1a960, (node, 0))
    print('09614 verified nine resource paths in states 93, 94 and 102 against retail')


if __name__ == '__main__':
    check_09614()
    check('09653', 0xb938, 5080, 0x19388, 0x19338, 0x18ac8, 0x18a90, 0x9ba0)
    check('09657', 0xb4a0, 5220, 0x19090, 0x19040, 0x187d0, 0x18798, 0x9bb0)
