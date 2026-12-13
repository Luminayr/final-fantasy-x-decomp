"""Compare the controller's single-precision movement and state transitions with retail."""
from importlib.util import module_from_spec, spec_from_file_location
from itertools import product
from pathlib import Path
import struct
import tempfile

spec = spec_from_file_location("d258_resources", Path(__file__).resolve().parents[1] / "check_resources/check.py")
fixtures = module_from_spec(spec)
spec.loader.exec_module(fixtures)
BASE, ENTRY, ROOT = fixtures.BASE, fixtures.ENTRY, fixtures.ROOT
POSITION = BASE + 0x4F70 + 0x20
STATE = 0x810000
ADDRESSES = (STATE + 0x20, STATE + 0x24, POSITION, POSITION+4, POSITION+8, POSITION+12, BASE+0xACC0)


def bits(f):
    return struct.unpack("<I", struct.pack("<f", f))[0]


def f32(f):
    return struct.unpack("<f", struct.pack("<f", f))[0]


def check(retail, linked, length, state, timer, ready, z_step, y_step):
    x, y, z, w = -7.0, 40.5, -32.25, 4.0
    signal = 0x0717
    initial = dict(zip(ADDRESSES, [bits(v) for v in (z_step, y_step, x, y, z, w)] + [signal]))
    args = dict(state=state, timer=timer, ready=ready, initial_words=initial, observed_words=ADDRESSES)
    before = fixtures.trace_state(retail, code_size=8224, **args)
    after = fixtures.trace_state(linked, code_size=length, **args)
    assert before == after, (state, timer, ready, before, after)

    end_state = state
    if state in (72, 73):
        if state == 72 and timer >= 112:
            end_state = 73
        z_step = f32(z_step * f32(0.95))
        z = f32(z - z_step)
        if timer >= 116:
            end_state, timer = 20, 0
    elif state == 80:
        y -= 60.0
        z += 160.0
        signal, end_state, timer = 800, 81, 0
    elif state == 81:
        z -= 6.0
        if ready:
            end_state = 90
    elif state == 103 and timer >= 12:
        z_step, y_step, end_state, timer = 2.0, -0.5, 104, 0
    elif state == 104:
        y = f32(y + y_step)
        z = f32(z - z_step)
        if timer >= 30:
            # Retry dispatches state 90 in this update, before the frame increment.
            signal, end_state = 900, 91
    assert before[2:5] == (end_state, (timer+1) & 0xFFFFFFFF, 0)
    assert before[6] == tuple(bits(v) for v in (z_step, y_step, x, y, z, w)) + (signal,)


def check_release(retail, linked, length):
    release = ((0x1c8e8, 0x62d0), (0x1c7e0, 0x62d0),
               (0x1c8e8, 0x68d0), (0x1c7e0, 0x68d0),
               (0x1c8e8, 0x65d0), (0x1c7e0, 0x65d0),
               (0x11c78, 0x4510), (0x11a98, 0x4510), (0x13648, 0x4af0))
    widths = {BASE + fn: 1 for fn, _ in release}
    words = (POSITION, POSITION + 4, POSITION + 8, POSITION + 12,
             BASE + 0x51d0, BASE + 0x1010, BASE + 0x1014, BASE + 0x1018)
    args = dict(state=91, timer=37, message_sizes=widths, observed_words=words,
                initial_words={address: bits(4.5) for address in words})
    before = fixtures.trace_state(retail, code_size=8224, **args)
    assert before == fixtures.trace_state(linked, code_size=length, **args)
    messages, calls, state, timer, frames, _, values = before
    assert [(fn, payload) for fn, _, payload in messages] == [
        (BASE + fn, (BASE + node,)) for fn, node in release]
    assert calls == [BASE + fn for fn, _ in release[:8]] + [
        0x1ce050, 0x110a88, BASE + 0x13648, 0x1ce050, 0x110a88]
    assert values == tuple(map(bits, (-10, 0, -60, 1, 0, 0, 0, 30)))
    assert (state, timer, frames) == (92, 1, 0)


def check_particle_commands(retail, linked, length):
    command = BASE + 0x1c6e8
    for state, threshold, flag in ((21, 2, 0), (101, 1, 1)):
        actors = (0x12345678, 0xffffffff) if state == 101 else (0,)
        for timer, actor in product((threshold - 1, threshold, threshold + 1), actors):
            args = dict(state=state, timer=timer, message_sizes={command: 2},
                        initial_words={BASE + 0xb90: 0x27, BASE + 0xb84: actor})
            expected, actual = [], []
            before = fixtures.trace_state(retail, code_size=8224, motion_calls=expected, **args)
            after = fixtures.trace_state(linked, code_size=length, motion_calls=actual, **args)
            active = timer >= threshold
            motions = [(0x27, 0xdf), (actor, 0xb1)] if state == 101 and active else []
            assert expected == motions
            assert actual == expected, (state, timer, actual, expected)
            slots = (0x62d0, 0x64d0) if active else ()
            assert [payload for _, _, payload in before[0]] == [(BASE + slot, flag) for slot in slots]
            assert before[2:4] == (state + active, timer + 1)
            assert after == before, (state, timer, after, before)


def check_color_gate(retail, linked, length, state, timer, ready):
    widths = {BASE + 0x121d0: 4, BASE + 0x12890: 4, BASE + 0x12918: 2, BASE + 0x12b20: 3}
    obj = BASE + (0x42b0 if state == 32 else 0x4a30)
    offsets = (0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c)
    if state == 32:
        offsets += (0x60, 0x64)
    words = [obj + offset for offset in offsets]
    initial = {word: bits(-7.0) for word in words}
    args = dict(state=state, timer=timer, ready=ready, message_sizes=widths,
                initial_words=initial, observed_words=words)
    before = fixtures.trace_state(retail, code_size=8224, **args)
    assert before == fixtures.trace_state(linked, code_size=length, **args)
    messages, calls, new_state, clock, frames, _, values = before
    if state == 32:
        active = timer >= 90
        assert new_state == (60 if active else 32)
        assert [m[2] for m in messages] == ([(obj, BASE+0xfb0, BASE+0x4dc0, BASE+0xd30),
                                              (obj, 0, bits(0.05), bits(0.05))] if active else [])
        expected = [64,64,64,0,128,128,128,64,1,0.9]
    else:
        active = timer >= 117
        # The motion-ready check runs even below the color threshold.
        assert 0x001ce1a8 in calls and (0x001ce050 in calls) == ready
        assert new_state == state + active + ready
        assert [m[2] for m in messages] == ([(obj, BASE+0xfb0), (obj,bits(0.125),1)] if active else [])
        expected = [0,0,0,128,255,255,255,128]
        if active:
            timer = 0
    assert (clock, frames) == ((timer + 1) & 0xFFFFFFFF, 0)
    assert values == tuple(bits(v) for v in (expected if active else [-7.0] * len(words)))


def check_light_fade(retail, linked, length):
    light = BASE + 0x4970
    words = tuple(light + offset for offset in (48, 52, 56, 96, 100, 104, 108))
    position = tuple(BASE + 0x4cb0 + 4 * i for i in range(3))
    for state in (0, 10):
        args = dict(state=state, timer=0, message_sizes={BASE + 0x16e80: 3},
                    observed_words=position + words, initial_words=dict.fromkeys(position + words, bits(-7.0)))
        before = fixtures.trace_state(retail, code_size=8224, **args)
        assert before == fixtures.trace_state(linked, code_size=length, **args)
        assert before[2] == 11
        assert [m[2] for m in before[0]] == [(light, 0, bits(0.02))]
        xyz = (0, -50, 70) if state == 0 else (-7,) * 3
        assert before[-1] == tuple(map(bits, xyz + (0.5,) * 7))
    # State 80 resets only rotation 3 and offsets the battle position.
    rotations = tuple(BASE + 0x5120 + n * 0x30 + 0x20 for n in range(4))
    coordinates = (BASE + 0x4f94, BASE + 0x4f98)
    observed = rotations + coordinates
    args = dict(state=80, timer=7, observed_words=observed,
                initial_words=dict.fromkeys(observed, bits(5.0)))
    before = fixtures.trace_state(retail, code_size=8224, **args)
    assert before == fixtures.trace_state(linked, code_size=length, **args)
    assert before[-1] == (bits(5.0),) * 3 + (0, bits(-55.0), bits(165.0))
    for timer in (99, 100, 101):
        args = dict(state=95, timer=timer, message_sizes={BASE + 0x16f60: 4},
                    observed_words=words, initial_words=dict.fromkeys(words, bits(-7.0)))
        before = fixtures.trace_state(retail, code_size=8224, **args)
        assert before == fixtures.trace_state(linked, code_size=length, **args)
        messages, _, state, clock, frames, _, values = before
        active = timer >= 100
        assert (state, clock, frames) == (95 + active, timer + 1, 0)
        assert [m[2] for m in messages] == ([(light, 0, bits(0.05), bits(1.0))] if active else [])
        assert values == (bits(1.0 if active else -7.0),) * len(words)


if __name__ == "__main__":
    retail = (ROOT / "build/overlay-audit/overlay-group11-file09114.bin").read_bytes()
    with tempfile.TemporaryDirectory() as name:
        code = fixtures.rebuild(Path(name))
    linked = bytearray(retail)
    linked[ENTRY-BASE:ENTRY-BASE+len(code)] = code
    # State 0 initializes the translation and falls through to the state 10 light fade.
    start = ENTRY - BASE + 181 * 4
    assert retail[start:start + 87 * 4] in code
    # State 32 prepares the blur message and initializes the fade channels.
    start = ENTRY - BASE + 564 * 4
    assert retail[start:start + 43 * 4] in code
    # State 60 sets up the fade to white and falls through to the motion check.
    start = ENTRY - BASE + 608 * 4
    assert retail[start:start + 39 * 4] in code
    # State 73 compares the timer, decays the step and subtracts it from Z.
    start = ENTRY - BASE + 1393 * 4
    assert retail[start:start + 5 * 4] in code
    # State 91 releases slots 1, 7 and 4, detaches the effect and starts motion 0xDF.
    start = ENTRY - BASE + 1643 * 4
    assert retail[start:start + 260] in code
    check_release(retail, linked, len(code))
    print("State 91 release messages, motion calls and coordinates match retail")
    # Check branch destinations as well as calls across the state 41 and 100 resets.
    # The second span includes both state 101 particle commands and motion 0xB1.
    for first, end in ((1230, 1388), (1425, 1575)):
        start = ENTRY - BASE + first * 4
        assert retail[start:start + (end - first) * 4] == code[first * 4:end * 4]
    check_particle_commands(retail, linked, len(code))
    print("State 21 and 101 particle commands and motion IDs match retail")
    count = 0
    for state, timers in {72: (111, 112, 115, 116), 73: (-1, 115, 116), 80: (0, 24),
                          81: (0, 29), 103: (11, 12, 13),
                          104: (-0x80000000, -1, 0, 1, 29, 30, 31, 0x7fffffff)}.items():
        steps = [(0.0, 0.0), (1.625, -2.25), (-9.75, 4.375)]
        if state == 104:
            # State 103 starts this movement with Z step 2 and Y step -0.5.
            steps.append((2.0, -0.5))
        for timer, ready, (z_step, y_step) in product(timers, (False, True), steps):
            check(retail, linked, len(code), state, timer, ready, z_step, y_step)
            count += 1
    print(f"{count} movement cases match retail calls, coordinates, steps, clocks, signal and dispatch")
    for state, threshold in ((32, 90), (60, 117)):
        for timer, ready in product((threshold-1, threshold, threshold+1), (False, True)):
            check_color_gate(retail, linked, len(code), state, timer, ready)
    print("12 color gate cases match retail messages, channels, clocks and motion fallthrough")
    check_light_fade(retail, linked, len(code))
    print("State 95 light fade message, RGB and factors match at frames 99–101")
