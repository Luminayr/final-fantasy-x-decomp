"""Trace the six resource-node states from the real controller entry in ffx-decomp."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import struct
import tempfile

# Both focused fixtures link the same controller with retail symbol addresses.
spec = spec_from_file_location("d258_build", Path(__file__).resolve().parents[1] / "check_cleanup/check.py")
build = module_from_spec(spec)
spec.loader.exec_module(build)
BASE, ENTRY, ROOT, rebuild = build.BASE, build.ENTRY, build.ROOT, build.rebuild

def trace_state(blob, state, timer, code_size, ready=True, message_sizes=None,
                initial_words=None, observed_words=(), motion_calls=None, snapshots=None):
    sp = 0x800000
    obj = 0x810000
    arg = 0x820000
    reg = [0] * 32
    fp = [0] * 32
    reg[4] = arg
    reg[29] = sp
    mem = {BASE + 68: 4, arg + 4: obj, obj + 24: state, obj + 48: timer & 0xffffffff, obj + 44: 0xffffffff, BASE + 2400: 0x830000}
    mem.update({BASE + 0x1eb7c: 0x850000, BASE + 0x4694: 0x3f800000,
                BASE + 0x5360 + 0x144: BASE + 0x4f40})
    if initial_words is not None:
        mem.update(initial_words)
    if message_sizes is None:
        message_sizes = {BASE + 0x1bf20: 6, BASE + 0x1bee8: 2}
    condition = False
    calls = []
    ev = []
    pc = ENTRY

    def snapshot(fn):
        if snapshots is None:
            return
        # Skip saved registers at frame offsets 244..432, retain local messages.
        words = {k: v for k, v in mem.items() if not sp - 188 <= k <= sp}
        two_args = (0x1ce050, 0x14d3f0, 0x2b49a0, 0x2dd0b0, 0x2dd0c0, 0x2dce08, 0x110a88)
        snapshots.append((fn, reg[4] if fn else None, reg[5] if fn in two_args else None, words))

    def get(a):
        if a in mem:
            return mem[a]
        if BASE <= a < BASE + len(blob) and a % 4 == 0:
            return struct.unpack_from('<I', blob, a - BASE)[0]
        return 0

    def field(address, mask):
        return (get(address & ~3) >> (8 * (address & 3))) & mask

    def signed(x):
        return (x ^ 0x80000000) - 0x80000000

    def step(p):
        assert ENTRY <= p < ENTRY + code_size, hex(p)
        nonlocal condition
        w = get(p)
        op = w >> 26
        s = w >> 21 & 31
        t = w >> 16 & 31
        rd = w >> 11 & 31
        im = (w & 65535) - ((w >> 15 & 1) << 16)
        a = reg[s]
        b = reg[t]
        addr = a + im & 0xffffffff
        if op == 3:
            step(p + 4)
            fn = (w & 0x3ffffff) * 4
            calls.append(fn)
            snapshot(fn)
            if fn == 0x1ce050 and motion_calls is not None:
                motion_calls.append((reg[4], reg[5]))
            if fn in message_sizes:
                # Mixed messages may specify (offset, mask) pairs for individual byte stores.
                layout = message_sizes[fn]
                if isinstance(layout, int):
                    values = tuple(get(reg[4] + 4 * i) for i in range(layout))
                else:
                    values = tuple(field(reg[4] + offset, mask) for offset, mask in layout)
                ev.append((fn, reg[4] - reg[29], values))
            reg[2] = (0 if ready else 1) if fn == 0x2d0570 else (0x900000 if ready else 0)
            return p + 8
        if op == 1 and t == 3:
            if signed(a)>=0:
                step(p+4)
                return p+4+4*im
            return p+8
        if op in (4, 5, 6, 7, 20, 21, 22, 23):
            take = {4: a == b, 5: a != b, 6: signed(a) <= 0, 7: signed(a) > 0}[op - 16 if op >= 20 else op]
            if take or op < 20:
                step(p + 4)
            return p + 4 + 4 * im if take else p + 8
        if op == 0:
            f = w & 63
            if f == 8:
                step(p + 4)
                return a
            if f == 0:
                reg[rd] = b << (w >> 6 & 31) & 0xffffffff
            elif f == 37:
                reg[rd] = a | b
            elif f in (33, 45):
                reg[rd] = a + b & 0xffffffff
            else:
                raise ValueError(hex(p), hex(w))
        elif op == 15:
            reg[t] = im << 16 & 0xffffffff
        elif op in (8, 9):
            reg[t] = addr
        elif op in (10, 11):
            reg[t] = int((signed(a) if op == 10 else a) < im)
        elif op == 12:
            reg[t] = a & (w&65535)
        elif op == 13:
            reg[t] = a | w & 65535
        elif op in (36, 37):  # lbu, lhu
            reg[t] = field(addr, 0xff if op == 36 else 0xffff)
        elif op in (35, 55):
            reg[t] = get(addr)
        elif op in (40, 41):  # sb, sh preserve the other little-endian lanes
            word = addr & ~3
            shift = 8 * (addr & 3)
            mask = 0xff if op == 40 else 0xffff
            mem[word] = (get(word) & ~(mask << shift)) | ((b & mask) << shift)
        elif op in (43, 63):
            mem[addr] = b
        elif op == 49:
            fp[t] = get(addr)
        elif op == 57:
            mem[addr] = fp[t]
        elif op == 17:
            if s == 8:
                take = bool(t & 1) == condition
                if take or not (t & 2):
                    step(p+4)
                return p+4+4*im if take else p+8
            if s == 16 and (w & 63) >= 48:
                left,right=[struct.unpack('<f',struct.pack('<I',z))[0] for z in (fp[rd],fp[t])]
                condition=(left<right and bool(w&4)) or (left==right and bool(w&2))
            elif s == 4:
                fp[rd] = b
            elif s == 16 and w & 63 in (0, 1, 2, 6):
                fl = lambda v: struct.unpack('<f', struct.pack('<I', v))[0]
                v = fl(fp[rd])
                u = fl(fp[t])
                operation = w & 63
                if operation == 0:
                    v += u
                elif operation == 1:
                    v -= u
                elif operation == 2:
                    v *= u
                fp[w >> 6 & 31] = struct.unpack('<I', struct.pack('<f', v))[0]
            else:
                raise ValueError(hex(p), hex(w))
        else:
            raise ValueError(hex(p), hex(w))
        reg[0] = 0
        return p + 4
    for i in range(600):
        if pc == 0:
            break
        pc = step(pc)
    else:
        raise AssertionError('budget')
    snapshot(0)
    return (ev, calls, get(obj + 24), get(obj + 48), get(obj + 44),
            get(BASE + 0xab50 + 44), tuple(get(address) for address in observed_words))



def check_constructor(data):
    """Follow the wrapper to the bank-6 lookup and check the initialized fields."""
    def word(offset):
        return struct.unpack_from('<I', data, offset)[0]

    def jal(address):
        return 0x0C000000 | (address >> 2)

    assert jal(BASE + 0x1C140) in [word(pc) for pc in range(0x1BF20, 0x1BF6C, 4)]
    for offset, instruction in {
        0x1C16C: 0x8E040010,  # resource = message+0x10
        0x1C170: 0x24050006,  # bank 6
        0x1C174: 0x8E060014,  # index = message+0x14
        0x1C178: jal(0x002B49A0),
        0x1C184: 0xAC620024,  # lookup result -> entry
        0x1C18C: 0x8E030008, 0x1C190: 0xAC43001C,  # source -> object+0x1c
        0x1C198: 0x8E03000C, 0x1C19C: 0xAC430020,  # target -> object+0x20
        0x1C1A4: 0x24030040, 0x1C1A8: 0xAC430034,  # value34 = 64
        0x1C1B0: 0x24030100, 0x1C1B4: 0xAC430028,  # value28 = 256
        0x1C1BC: 0xAC40002C,  # flags = 0
    }.items():
        assert word(offset) == instruction, hex(offset)


def check_grayscale(orig, ours, size):
    def bits(value):
        return struct.unpack('<I', struct.pack('<f', value))[0]

    channels = tuple(BASE + off for off in range(0x4a50, 0x4a70, 4))
    # State 60 is covered by check_motion. State 62 reuses black for the position.
    for state, threshold, start, rate in ((62, 8, 255, 1/18), (102, 12, 180, 1/30)):
        words = channels + (tuple(BASE + off for off in range(0x50e0, 0x50f0, 4)) if state == 62 else ())
        initial = dict.fromkeys(words, bits(-7))
        fade = BASE + (0x12b70 if state == 102 else 0x12b20)
        for timer in (threshold - 1, threshold, threshold + 1):
            traces = [trace_state(blob, state, timer, length, message_sizes={fade: 3},
                                  observed_words=words, initial_words=initial)
                      for blob, length in ((orig, 8224), (ours, size))]
            assert traces[0] == traces[1], (state, timer)
            events = traces[0][0]
            if timer < threshold:
                assert not events and traces[0][-1] == (bits(-7),) * len(words)
                continue
            assert [args for _, _, args in events] == [(BASE + 0x4a30, bits(rate), 1)]
            expected = (start, start, start, 128, 0, 0, 0, 128)
            if state == 62:
                expected += (0, 0, -5, 1)
            assert traces[0][-1] == tuple(map(bits, expected))
    print('Verified six grayscale paths, including both endpoints and the state 62 position')


def check_all_states(orig, ours, length):
    states = (0, 10, 11, 12, 20, 21, 22, 30, 31, 32, 40, 41, 50, 51, 52, 60, 61, 62,
              70, 71, 72, 73, 80, 81, 90, 91, 92, 93, 94, 95, 96, 100, 101, 102,
              103, 104, 10000, 10001, 10002)
    timers = (-1, 0, 1, 2, 12, 30, 55, 99, 117, 500)
    initial = {BASE + 0xb84: 0x12345678, BASE + 0xb90: 0x57}
    for state in states:
        for timer in timers:
            for ready in (False, True):
                case = (state, timer, ready)
                expected, actual = [], []
                before = trace_state(orig, state, timer, 8224, ready, {}, initial, snapshots=expected)
                after = trace_state(ours, state, timer, length, ready, {}, initial, snapshots=actual)
                assert len(expected) == len(actual), case
                for i, (a, b) in enumerate(zip(expected, actual)):
                    assert a == b, (case, i, hex(a[0]), hex(b[0]))
                assert before == after, case
    print(f'{len(states) * len(timers) * 2} controller traces agree')


if __name__ == '__main__':
    orig = (ROOT / 'build/overlay-audit/overlay-group11-file09114.bin').read_bytes()
    check_constructor(orig)
    with tempfile.TemporaryDirectory() as name:
        linked = rebuild(Path(name))
    ours = bytearray(orig)
    ours[ENTRY - BASE:ENTRY - BASE + len(linked)] = linked
    check_grayscale(orig, ours, len(linked))
    check_all_states(orig, ours, len(linked))
    # State 80 binds the actor, signals the companion and clears the old rotation.
    bind = BASE + 0x13e28
    signal, rotation, y, z = (BASE + off for off in (0xacc0, 0x51d0, 0x4f94, 0x4f98))
    args = dict(state=80, timer=37, message_sizes={bind: 2},
                initial_words={signal: 0, rotation: 0x3f800000, y: 0x3f800000, z: 0x40000000},
                observed_words=(signal, rotation, y, z))
    retail = trace_state(orig, code_size=8224, **args)
    assert trace_state(ours, code_size=len(linked), **args) == retail
    assert retail[0] == [(bind, 96, (BASE + 0x4af0, BASE + 0x4f90))]
    assert retail[2] == 81
    assert retail[-1] == (800, 0, *struct.unpack('<II', struct.pack('<ff', -59, 162)))
    # States 101 and 102 share two exits into the matched controller tail.
    # Allow the block to move, but require both branches to reach the same targets.
    start = ENTRY - BASE + 1448 * 4
    expected = orig[start:start + 109 * 4]
    offset = linked.index(expected[:28 * 4])
    for i, (word,) in enumerate(struct.iter_unpack('<I', expected), 1448):
        pc = offset + (i - 1448) * 4
        actual, = struct.unpack_from('<I', linked, pc)
        if i in (1479, 1482):
            assert actual >> 16 == word >> 16
            assert pc + 4 + 4 * (actual & 0xffff) == 4 * (i + 1 + (word & 0xffff))
        else:
            assert actual == word, i
    # State 102 starts the emitter, fades to black and starts resource 3.
    emitter = BASE + 0x6ad0
    slots = (emitter + 0x60, emitter + 0x64)
    # Both capacity and stride must clear their half of the same stack word.
    initial = dict.fromkeys(slots, 0)
    initial[0x800000 - 432 + 0x60 + 12] = 0x89abcdef
    for timer in (11, 12, 13):
        args = dict(state=102, timer=timer, message_sizes={BASE + 0xfef8: 6},
                    observed_words=slots, initial_words=initial)
        retail = trace_state(orig, code_size=8224, **args)
        assert trace_state(ours, code_size=len(linked), **args) == retail
        expected = (emitter, BASE + 0xfb0, 0, 0, BASE + 0x4ca0, BASE + 0x56c0)
        assert [event[2] for event in retail[0]] == ([expected] if timer >= 12 else [])
        assert retail[-1] == ((0x900000,) * 2 if timer >= 12 else (0, 0))
    # State 70 frame check through state 72 and the first loads of state 73.
    span = slice(1262 * 4, 1388 * 4)
    assert linked[span] == orig[ENTRY - BASE + span.start:ENTRY - BASE + span.stop]
    # State 70 signals the companion controller on the resource-start frame.
    signal = BASE + 0xaca8 + 0x18
    for timer in (39, 40, 41):
        args = dict(state=70, timer=timer, initial_words={signal: 0}, observed_words=(signal,))
        retail = trace_state(orig, code_size=8224, **args)
        assert retail == trace_state(ours, code_size=len(linked), **args)
        assert retail[-1] == (700 if timer >= 40 else 0,)
    # From the final animation call in state 92 through the resource states and return.
    # The controller may move as earlier states change, but its tail must stay intact.
    start = 1805 * 4
    assert linked.endswith(orig[ENTRY - BASE + start:ENTRY - BASE + 8224])
    # State 94 connects the first transform to the translated position at frame 60.
    words = tuple(BASE + x for x in (0x4d04, 0x4e10, 0x4e14, 0x4e18, 0x4e1c, 0x5350))
    initial = dict.fromkeys(words, 0xdeadbeef)
    expected = struct.unpack('<5I', struct.pack('<5f', 2.5, 1, 1, 1, 0.122499995)) + (BASE + 0x4cd0,)
    for timer in (59, 60, 61):
        args = dict(state=94, timer=timer, initial_words=initial, observed_words=words)
        retail = trace_state(orig, code_size=8224, **args)
        assert retail == trace_state(ours, code_size=len(linked), **args)
        assert retail[-1] == (expected if timer >= 60 else tuple(initial.values()))
    for st, index, threshold, newstate in [(0, 0, 0, 11), (30, 1, 80, 31), (70, 2, 40, 71), (102, 3, 12, 103), (93, 5, 53, 94), (94, 4, 60, 95)]:
        for timer in [-1, 0, threshold - 1, threshold, threshold + 1, 0x7fffffff]:
            a = trace_state(orig, st, timer, 8224)
            b = trace_state(ours, st, timer, len(linked))
            assert a == b, (st, timer, a, b)
            eligible = st == 0 or timer >= threshold
            assert a[2] == (newstate if eligible else st)
            if eligible:
                init, start = a[0]
                source = (0xd30, 0x5360, 0xd30, 0xd30, 0x5210, 0x5210)[index]
                target = (0xca0, 0xca0, 0x4c80, 0x4c80, 0xca0, 0xca0)[index]
                assert init[2] == (BASE + 0xab50 + 56 * index, BASE + 0xf70, BASE + source, BASE + target, 0x830000, index)
                assert start[2] == (init[2][0], 0)
            else:
                assert not a[0]
    print('36 stage/frame combinations: all calls, resource object/parent/source/target/bank/index, flags, state and both counters agree')
