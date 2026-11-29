# Final Fantasy X decompilation

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

| Part | Files | Code in C | Decompilable C | Functions in C |
|---|---:|---:|---:|---:|
| Main ELF | 1 | 78.93% | 93.00% | 10,898 / 11,612 (93.85%) |
| Completed overlays | 341 | 100% | 100% | 341 / 584 full (+212 with only policy assembly remaining = 553 / 584) |
| Partially decompiled overlays | 243 | 71.67% | 98.14% | 71.41% distinct bytes across all overlays (89.48% decompilable distinct) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 91.74% | 92.65% | 413 / 422 (97.87%) — 183 C89 units (`binutils 2.9.1`, zero `.s` shims); + 24 SDK IRX |
| VU1 (`.vutext`) | 2 | 100% | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) |

**About 83.43% of known EE code** (**98.44%** excluding handwritten policy assembly) by code size across Main ELF + 584 battle-effect overlays.
All 584 overlays combined are **83.96%** matched in C (**99.0905%** of decompilable overlay code, excluding 2.65 MB of handwritten VU0/MMI policy assembly). **553 / 584 = 94.7%** of containers have zero open C bytes.
Overlay sizes and function counts are estimates; shared code counts in each overlay. See the [IOP & VU1 inventory](docs/IOP_VU_INVENTORY.md) and visual [code map](docs/codemap.svg).

Every one of the 584 known overlays now has matching C code.
Run `python3 -P tools/status.py` for current numbers.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md)
and [overlay guide](overlays/README.md).
