"""Check all particle-start messages from the eight 09114:D258 controller states."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import struct
import tempfile

spec = spec_from_file_location("d258_resources", Path(__file__).resolve().parents[1] / "check_resources/check.py")
fixtures = module_from_spec(spec)
spec.loader.exec_module(fixtures)
BASE, ENTRY, ROOT = fixtures.BASE, fixtures.ENTRY, fixtures.ROOT
rebuild, trace_state = fixtures.rebuild, fixtures.trace_state
SIZES = {BASE + 0x1c790: 6}


def constructor(raw):

    def word(pc):
        return struct.unpack_from('<I', raw, pc)[0]
    # Follow the wrapper through both program and initial-vector lookups.
    instructions = {
        0x1c7bc: 0x0c6c72dc,                     # jal 01b1cb70
        0x1cbac: 0x8e030008, 0x1cbb0: 0xac430050, # transform -> object+0x50
        0x1cbb8: 0x8e030010, 0x1cbbc: 0xac430054, # data -> object+0x54
        0x1cbe8: 0x8e03000c, 0x1cbec: 0x8e040014, # definitions and program index
        0x1cbf4: 0x00052080, 0x1cbf8: 0x8c650010, # index*4 and definitions->programs
        0x1cbfc: 0x00851821, 0x1cc08: 0x8c660000, 0x1cc10: 0x0c099d96,
        0x1cc18: 0x8e020014, 0x1cc20: 0x00031100, # index*16
        0x1cc24: 0x24430020, 0x1cc28: 0x8e02000c, 0x1cc2c: 0x00431821,
        0x1cc38: 0x24620020, 0x1cc44: 0x0c0b742c, # copy vector to object+0x20
        0x1cc58: 0xac4000e0,
    }
    for pc, expected in instructions.items():
        assert word(pc) == expected, hex(pc)


if __name__ == '__main__':
    orig = (ROOT / 'build/overlay-audit/overlay-group11-file09114.bin').read_bytes()
    constructor(orig)
    with tempfile.TemporaryDirectory() as name:
        linked = rebuild(Path(name))
    ours = bytearray(orig)
    ours[ENTRY - BASE:ENTRY - BASE + len(linked)] = linked
    node, component, bind = (BASE + x for x in (0x17a08, 0x197b8, 0x136b8))
    widths = {node: 2, component: 6, bind: 2}
    # State 12 finishes the first component and binds the character.
    start = ENTRY - BASE + 317 * 4
    assert orig[start:start + 47 * 4] in linked
    expected_setup = [
        (node, (0x4f70, 0xf70)),
        (node, (0x4fa0, 0xf70)),
        (component, (0x5750, 0xf70, 0x5600, 0x4f70, 0x51b0, 0x4fa0)),
        (bind, (0x4b90, 0x4fc0)),
        (node, (0x4dc0, 0xf70)),
        (node, (0x4df0, 0xf70)),
        (component, (0x5210, 0xf70, 0xd30, 0x4dc0, 0x5120, 0x4df0)),
    ]
    # Distinct coordinates expose swapped Y and Z loads or offsets in state 12.
    translation = tuple(BASE + 0x4cb0 + i * 4 for i in range(3))
    position = tuple(BASE + 0x4f90 + i * 4 for i in range(4))
    rotation = tuple(BASE + 0x51d0 + i * 4 for i in range(3))
    scale = tuple(BASE + 0x4e10 + i * 4 for i in range(4))
    observed = position + rotation + scale
    initial = dict(zip(translation, struct.unpack('<3I', struct.pack('<3f', 7, -3, 12))))
    initial.update(dict.fromkeys(observed, 0xdeadbeef))
    expected_position = struct.unpack('<4I', struct.pack('<4f', 7, 2, 57, 1))
    expected_rotation = (-0x1800 & 0xffffffff, 0, 0)
    expected_scale = struct.unpack('<4I', struct.pack('<4f', 1, 1, 1, 0.175))
    expected = expected_position + expected_rotation + expected_scale
    for ready in (False, True):
        a = trace_state(orig, 12, 0, 8224, ready, widths, initial, observed)
        b = trace_state(ours, 12, 0, len(linked), ready, widths, initial, observed)
        assert a[-1] == (expected if ready else (0xdeadbeef,) * len(observed)), a[-1]
        assert a == b, (ready, a, b)
        setup = [(fn, tuple(x - BASE for x in args)) for fn, _, args in a[0]]
        assert setup == (expected_setup if ready else []), setup

    # State 30 initializes slot 1 with a uniform scale of 0.35.
    # Position setup through the scale call and first transform stores.
    start = ENTRY - BASE + 459 * 4
    assert orig[start:start + 43 * 4] in linked
    # Transform attachment through the particle start and resource address loads.
    start = ENTRY - BASE + 513 * 4
    assert orig[start:start + 88] in linked
    scale = tuple(BASE + 0x4e70 + i * 4 for i in range(4))
    position_y, position_w = BASE + 0x4e44, BASE + 0x4e4c
    one = 0x3f800000
    for timer in (79, 80, 81):
        # Start Y at 8.0 so the three-unit drop is visible at the threshold.
        initial = dict.fromkeys(scale + (position_w,), 0)
        initial[position_y] = 0x41000000
        args = dict(state=30, timer=timer, message_sizes={component: 6, **SIZES},
                    observed_words=scale + (position_y, position_w), initial_words=initial)
        retail = trace_state(orig, code_size=8224, **args)
        assert trace_state(ours, code_size=len(linked), **args) == retail
        assert retail[-1][:4] == ((one, one, one, 0x3eb33333) if timer >= 80 else (0,) * 4)
        assert retail[-1][4:] == ((0x40a00000, one) if timer >= 80 else (0x41000000, 0))
        transforms = [args for fn, _, args in retail[0] if fn == component]
        expected = tuple(BASE + x for x in (0x5360, 0xf70, 0xd30, 0x4e20, 0x5120, 0x4e50))
        assert transforms == ([expected] if timer >= 80 else [])

    # State 40 links two translations to transform 1 once the transition completes.
    # Particle release through joint initialization and the first translation setup.
    start = ENTRY - BASE + 1140 * 4
    assert orig[start:start + 31 * 4] in linked
    # Rotation address, link values and the scale store.
    start = ENTRY - BASE + 1211 * 4
    assert orig[start:start + 10 * 4] in linked
    # Attachment flag through the slot 1 particle start and its delay slot.
    start = ENTRY - BASE + 1230 * 4
    assert orig[start:start + 18 * 4] in linked
    words = tuple(BASE + x for x in (0x45f0, 0x45f4, 0x45f8, 0x4f6c, 0x455c, 0x45b0, 0x54a0, 0x54a8))
    values = struct.unpack('<4I', struct.pack('<4f', 120, 0.5, 60, 0.126))
    links = tuple(BASE + x for x in (0x45c0, 0x4cd0, 0x4c80, 0x5120))
    attach = BASE + 0x19840
    joint_init = BASE + 0x1b070
    attach_sizes = {attach: ((0, 0xffffffff), (5, 0xff)), joint_init: 5, **SIZES}
    for ready in (False, True):
        for progress in (0x3f7fffff, one, 0x3f800001):
            initial = dict.fromkeys(words, 0)
            initial[BASE + 0x4694] = progress
            initial[BASE + 0x964] = 0x123456a5
            args = dict(state=40, timer=0, ready=ready, message_sizes=attach_sizes,
                        observed_words=words, initial_words=initial)
            retail = trace_state(orig, code_size=8224, **args)
            assert trace_state(ours, code_size=len(linked), **args) == retail
            active = ready and progress >= one
            joints = [fields for fn, _, fields in retail[0] if fn == joint_init]
            expected_joint = tuple(BASE + x for x in (0x4810, 0xf70, 0xca0, 0xd00, 0xcd0))
            assert joints == ([expected_joint] if active else [])
            assert retail[-1] == (values + links if active else (0,) * len(words)), retail[-1]
            attachments = [args for fn, _, args in retail[0] if fn == attach]
            assert attachments == ([(BASE + 0x5360, 0xa5)] if active else [])

    # State 52 rotates the first effect by half a turn and starts three particles.
    # Z rotation store through slots 2 and 4 and the following position copy.
    start = ENTRY - BASE + 866 * 4
    assert orig[start:start + 84 * 4] in linked
    # Trail position argument through the reload of position 6 after initialization.
    start = ENTRY - BASE + 970 * 4
    assert orig[start:start + 8 * 4] in linked
    # Rotation initialization through the quarter-turn store and scale address load.
    start = ENTRY - BASE + 985 * 4
    assert orig[start:start + 8 * 4] in linked
    # Trail scale and transform stores through the next program table load.
    start = ENTRY - BASE + 1006 * 4
    assert orig[start:start + 22 * 4] in linked
    rotation = tuple(BASE + 0x51a0 + i * 4 for i in range(3))
    flags = tuple(BASE + 0x5210 + slot * 0x150 + 0x14c for slot in (2, 6, 5))
    # The trail uses position 6, rotation 1 and scale 7. Seed nonzero values
    # so omitted zero stores cannot pass the comparison.
    trail = tuple(BASE + offset + i * 4
                  for offset, count in ((0x4f00, 4), (0x5170, 3), (0x4f30, 4))
                  for i in range(count))
    expected_trail = (0, 0, 0x40a00000, one, 0x4000, 0, 0, one, one, one, 0x3f8a3d71)
    # Each activation is a byte store. Keep the three surrounding bytes distinct.
    inactive = (0x12345600, 0xabcdef00, 0x98765400)
    initial = dict.fromkeys(rotation, 0)
    initial.update(zip(flags, inactive))
    initial.update(dict.fromkeys(trail, 0xdeadbeef))
    initial.update({BASE + 0x5140: 123, BASE + 0x5148: 456})
    scale = tuple(BASE + 0x4ff0 + i * 4 for i in range(4))
    initial.update(dict.fromkeys(scale, 0))
    slot = BASE + 0x64d0
    start_trail = BASE + 0x1c6b0
    fade = BASE + 0xf810
    joint_init, link_init = BASE + 0x1b070, BASE + 0x11ce0
    weapon = (BASE + 0x46b0 + 336, BASE + 0x46b0 + 340)
    initial.update(dict.fromkeys(weapon, 0xdeadbeef))
    initial[slot + 0xe0] = 0
    initial[BASE + 0x1eb7c] = 0x851234
    # Exercise both unsigned wraparound and the signed boundary for the half-turn.
    for timer, angle in ((32, 0), (33, 0xffff9000), (34, 0x7fffffff),
                         (33, 0x7fff7fff), (33, 0x7fff8000), (33, 0xffff7fff), (33, 0xffff8000)):
        initial[BASE + 0x5144] = angle
        args = dict(state=52, timer=timer, message_sizes={
                        component: 6, start_trail: 2, joint_init: 5, link_init: 4, fade: 3, **SIZES},
                    observed_words=rotation + flags + trail + weapon + scale + (slot + 0xe0,), initial_words=initial)
        retail = trace_state(orig, code_size=8224, **args)
        assert trace_state(ours, code_size=len(linked), **args) == retail
        rotated = (123, (angle + 0x8000) & 0xffffffff, 456)
        assert retail[-1][:3] == (rotated if timer >= 33 else (0,) * 3)
        assert retail[-1][3:6] == (tuple(word | 1 for word in inactive) if timer >= 33 else inactive)
        animations = [args for fn, _, args in retail[0] if fn in SIZES]
        expected_starts = [(BASE + node, BASE + 0xfb0, BASE + transform, 0x851234, BASE + 0x1eb50, index)
                           for node, transform, index in ((0x63d0, 0x54b0, 6), (0x65d0, 0x59f0, 3),
                                                          (0x64d0, 0x58a0, 7))]
        assert animations == (expected_starts if timer >= 33 else [])
        fades = [words for fn, _, words in retail[0] if fn == fade]
        assert fades == ([(BASE + 0x44f0, BASE + 0xfb0, 0xff)] if timer >= 33 else [])
        assert retail[-1][6:-7] == (expected_trail if timer >= 33 else (0xdeadbeef,) * len(trail))

        assert retail[-1][-5:-1] == ((one, one, one, 0x3d75c28f) if timer >= 33 else (0,) * 4)
        assert retail[-1][-1] == (BASE + 0x9c0 if timer >= 33 else 0)
        trail_links = [args for fn, _, args in retail[0] if fn == component and args[0] == BASE + 0x58a0]
        expected = tuple(BASE + x for x in (0x58a0, 0xf70, 0x5360, 0x4ee0, 0x5150, 0x4f10))
        assert trail_links == ([expected] if timer >= 33 else [])
        assert retail[-1][-7:-5] == ((0x900000, 0) if timer >= 33 else (0xdeadbeef,) * 2)
        attachments = [(fn, args) for fn, _, args in retail[0] if fn in (joint_init, link_init)]
        expected_links = [
            (joint_init, tuple(BASE + x for x in (0x46b0, 0xf70, 0xca0, 0xd00, 0xcd0))),
            (link_init, (BASE + 0x4570, BASE + 0xf70, BASE + 0x4650, 0)),
        ]
        assert attachments == (expected_links if timer >= 33 else [])
        starts = [args for fn, _, args in retail[0] if fn == start_trail]
        assert starts == ([(slot, 0x21)] if timer >= 33 else [])

    # State 62 attaches transform 11 to slot 8 and signals the other controller.
    start = ENTRY - BASE + 654 * 4
    assert orig[start:start + 57 * 4] in linked
    scale = tuple(BASE + 0x5110 + i * 4 for i in range(4))
    words = scale + (BASE + 0x6080 + 0x14c, BASE + 0xaca8 + 0x18)
    for timer in (7, 8, 9):
        args = dict(state=62, timer=timer, message_sizes={component: 6, **SIZES},
                    observed_words=words, initial_words=dict.fromkeys(words, 0))
        retail = trace_state(orig, code_size=8224, **args)
        assert trace_state(ours, code_size=len(linked), **args) == retail
        assert retail[-1] == ((one, one, one, 0x3d4ccccd, 1, 180) if timer >= 8 else (0,) * 6)
        transforms = [args for fn, _, args in retail[0] if fn == component]
        expected = tuple(BASE + x for x in (0x6080, 0xf70, 0x5600, 0x50c0, 0xd00, 0x50f0))
        assert transforms == ([expected] if timer >= 8 else [])

    # State 71 attaches transform 10 to slot 7 before the motion starts.
    start = ENTRY - BASE + 1309 * 4
    assert orig[start:start + 69 * 4] in linked
    first, second = BASE + 0x13808, BASE + 0x13728
    scale = tuple(BASE + 0x50b0 + i * 4 for i in range(4))
    active = BASE + 0x5f30 + 0x14c
    for timer in (53, 54, 55):
        args = dict(state=71, timer=timer, message_sizes={first: 2, second: 2, component: 6, **SIZES},
                    observed_words=scale + (active,), initial_words=dict.fromkeys(scale + (active,), 0))
        retail = trace_state(orig, code_size=8224, **args)
        assert trace_state(ours, code_size=len(linked), **args) == retail
        commands = [(fn, msg) for fn, _, msg in retail[0] if fn in (first, second)]
        expected_commands = [(first, (BASE + 0x4b90, 0)), (second, (BASE + 0x4b90, 1))]
        assert commands == (expected_commands if timer >= 54 else [])
        assert retail[-1] == ((one, one, one, 0x3d75c290, 1) if timer >= 54 else (0,) * 5)
        transforms = [args for fn, _, args in retail[0] if fn == component]
        expected = tuple(BASE + x for x in (0x5f30, 0xf70, 0xd30, 0x4cd0, 0x5120, 0x5090))
        assert transforms == ([expected] if timer >= 54 else [])

    # State 80 motion through state 92 scale setup, then the joint and transform calls
    # and the loop exit. The two address additions still appear in reverse order.
    for first, end in ((1604, 1751), (1753, 1791), (1800, 1804), (1805, 1819)):
        start = ENTRY - BASE + first * 4
        assert orig[start:start + (end - first) * 4] == linked[first * 4:end * 4], (first, end)

    # State 92 activates the two transforms for particle slots 5 and 6.
    flags = tuple(BASE + 0x5210 + slot * 0x150 + 0x14c for slot in (8, 9))
    # Position nodes are 0x30 bytes apart, with the homogeneous coordinate at +0x2c.
    coordinates = (BASE + 0x502c, BASE + 0x505c)
    lookup = BASE + 0x13aa8
    ids = {BASE + 0xb78: 17, BASE + 0xb7c: 23}
    # Only the activation byte may change in each transform's final word.
    inactive = (0x12345600, 0xabcdef00)
    active_flags = tuple(word | 1 for word in inactive)
    setup_sizes = {lookup: 3, component: 6, **SIZES}
    for timer in (31, 32, 33):
        args = dict(state=92, timer=timer, message_sizes=setup_sizes, observed_words=flags + coordinates,
                    initial_words={**ids, **dict(zip(flags, inactive)), **dict.fromkeys(coordinates, 0)})
        retail = trace_state(orig, code_size=8224, **args)
        assert trace_state(ours, code_size=len(linked), **args) == retail
        assert retail[-1] == (active_flags + (one, one) if timer >= 32 else inactive + (0, 0))
        transforms = [args for fn, _, args in retail[0] if fn == component]
        expected = [tuple(BASE + addr for addr in
                          (0x5c90 + i * 0x150, 0xf70, 0xd30, 0x5000 + i * 0x30, 0xd00, 0x4f40))
                    for i in range(2)]
        assert transforms == (expected if timer >= 32 else [])
        lookups = [args for fn, _, args in retail[0] if fn == lookup]
        expected = [(BASE + 0x4b90, value, BASE + 0x5020 + i * 0x30)
                    for i, value in enumerate(ids.values())]
        assert lookups == (expected if timer >= 32 else []), lookups
    for st, th in [(12, 0), (30, 80), (62, 8), (52, 33), (40, 0), (71, 54), (92, 32), (94, 60)]:
        for timer in (th - 1, th, th + 1):
            for ready in (False, True):
                a = trace_state(orig, st, timer, 8224, ready, SIZES)
                b = trace_state(ours, st, timer, len(linked), ready, SIZES)
                assert a == b, (st, timer, a, b)
                if timer == th and ready:
                    expected = {12: [(0, 0, 0)], 30: [(1, 1, 1)], 62: [(8, 11, 10), (0, 0, 2)], 52: [(2, 2, 6), (4, 6, 3), (3, 5, 7)], 40: [(1, 1, 4)], 71: [(7, 10, 9)], 92: [(5, 8, 5), (6, 9, 5)], 94: [(0, 0, 8)]}[st]
                    assert [e[2] for e in a[0]] == [(BASE + 0x61d0 + 0x100 * slot, BASE + 0xfb0, BASE + 0x5210 + 0x150 * transform, 0x850000, BASE + 0x1eb50, index) for slot, transform, index in expected]
    print('48 particle state/frame/ready trials passed')
