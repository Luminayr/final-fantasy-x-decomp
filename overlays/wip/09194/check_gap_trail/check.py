"""Compare the gap trail in both placements, including the projected draw request."""
import runpy
import struct
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
WIP = HERE.parents[1]
trail = runpy.run_path(str(WIP / "09431/check_draw_trail_strip/check.py"))
rebuild = runpy.run_path(str(WIP / "09208/check_dispatch/check.py"))["rebuild"]


def check(tmp, scene, entry, root, query):
    src = (HERE.parent / "ovl_09194_draw_gap_trail.c").read_text()
    for old, new in ((0x1B08A78, entry), (0x1B17B90, root), (0x1B0B508, query)):
        src = src.replace(f"{old:08X}", f"{new:08X}")
    unit = tmp / f"ovl_{scene}_draw_gap_trail.c"
    if scene == "09194":
        unit = (HERE.parent / "ovl_09194_draw_gap_trail.c").relative_to(trail["ROOT"])
    else:
        unit.write_text(src.replace("../../trail_ring.h", "trail_ring.h"))
    image, size = rebuild(tmp, unit, entry)
    data = (trail["ROOT"] / f"build/overlay-audit/overlay-group11-file{scene}.bin").read_bytes()
    start = entry - 0x1B00000
    blob = tmp / "code.bin"
    codes = []
    for raw in (data[start:start + 2276], image[:size]):
        blob.write_bytes(raw)
        codes.append(trail["disassemble"](blob, entry))
    # Include equality at the gap threshold, a break across the span boundary
    # and a connected pair after the break. The final lookahead is not a vertex.
    cases = [(0, ()), (1, (0.25,)), (2, (0.25, 0.5)), (2, (0.98, 0.98)),
             (2, (0.25, 0.5, 0.75)), (2, (0.5, 0.98, 0.5, 0.25)),
             (3, (0.25, 0.5, 0.75)), (3, (0.25, 0.5, 1, 0.25, 0.5)),
             (2, (0, 0.98, 0.981, 0.98, 0.25, 0.5)), (5, (0.25,) * 8)]
    # A one-element first span and nonempty second span stall before the first copy.
    for code in codes:
        assert trail["run"](code, 1, 1, 0.75, gap=(root, query, 0)) == "loop"
    for projected in (0, 1):
        for n, weights in cases:
            m = len(weights) - n
            opacity = 0.75 if projected else 0.5
            results = [trail["run"](code, n, m, opacity, gap=(root, query, projected),
                                    weights=weights) for code in codes]
            assert results[0] == results[1], (scene, projected, n, weights)
            if n + m < 2:
                assert results[0] is None
                continue
            omd, draw = results[0]
            group = struct.unpack_from("<I", omd, 4)[0]
            assert group == 32 + 48 * (n + m)
            assert draw[:2] == [0x404, 0x1234] and draw[14] == root + 32
            pairs = [i for i in range(len(weights) - 1) if max(weights[i:i + 2]) <= 0.98]
            assert struct.unpack_from("<h", omd, group + 2)[0] == 2 * len(pairs)
            for pair, i in enumerate(pairs):
                v = 3 * i
                for side in range(2):
                    off = group + 16 + 48 * pair + 24 * side
                    center = 0x123456 | (int(100 * opacity) << 24)
                    assert struct.unpack_from("<4I", omd, off) == (center, 0xFFAABBCC) * 2
                    assert struct.unpack_from("<4H", omd, off + 16) == (
                        v, v + side + 1, v + 3, v + side + 4)
    print(f"{scene} passed {2 * len(cases)} gap trail cases and one bounded stall")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        check(Path(work), "09194", 0x1B08A78, 0x1B17B90, 0x1B0B508)
        check(Path(work), "09647", 0x1B08368, 0x1B17480, 0x1B0ADF8)
