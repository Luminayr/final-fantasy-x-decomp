"""Check the timer boundary and resource restart in state 52 of two related scenes."""
from pathlib import Path
import runpy
import tempfile

WIP = Path(__file__).resolve().parents[1]
dispatch = runpy.run_path(str(WIP / '09208/check_dispatch/check.py'))
ROOT, BASE = dispatch['ROOT'], dispatch['BASE']


def check(scene, entry, length, stop, animate, resource, countdown, node):
    raw = (ROOT / f'build/overlay-audit/overlay-group11-file{scene}.bin').read_bytes()
    source = WIP / scene / f'ovl_{scene}_{BASE + entry:08x}.c'
    with tempfile.TemporaryDirectory() as work:
        image, size = dispatch['rebuild'](Path(work), source, BASE + entry)
    linked = bytearray(raw)
    linked[entry:entry + len(image)] = image
    widths = {stop: 1, animate: 6, resource: 6, countdown: 2}
    for timer in (0, 66, 67, 68, 0x7fffffff, 0xffffffff):
        traces = [dispatch['trace'](blob, count, 52, timer, entry=BASE + entry,
                                    signals=(), widths=widths)
                  for blob, count in ((raw, length), (linked, size))]
        assert traces[0] == traces[1], (scene, timer)
        events, (state, _, _), *_ = traces[0]
        if 67 <= timer <= 0x7fffffff:
            assert state == 53
            assert [fn - BASE for fn, _ in events] == [stop, animate, resource, countdown]
            assert events[2][1] == (BASE + node, BASE + 0xd00, BASE + 0xac0,
                                    BASE + 0x5290, 0x880000, 5)
            assert events[3][1] == (BASE + node, 0)
        else:
            assert state == 52 and not events
    print(f'{scene} verified six resource restart paths against retail')


if __name__ == '__main__':
    check('09653', 0xb938, 5080, 0x19388, 0x19338, 0x18ac8, 0x18a90, 0x9ba0)
    check('09657', 0xb4a0, 5220, 0x19090, 0x19040, 0x187d0, 0x18798, 0x9bb0)
