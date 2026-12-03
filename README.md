# Final Fantasy X decompilation

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

| Part | Files | Code in C | Decompilable C | Functions in C |
|---|---:|---:|---:|---:|
| Main ELF | 1 | 80.33% | 94.52% | 11,000 / 11,612 (94.73%) |
| Completed overlays | 343 | 100% | 100% | 343 / 584 full (+218 with only policy assembly remaining = 561 / 584) |
| Partially decompiled overlays | 241 | 71.76% | 98.45% | 73.02% distinct bytes across all overlays (91.28% decompilable distinct) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 97.23% | 98.19% | 418 / 422 (99.05%) — 188 C89 units (`binutils 2.9.1`, zero `.s` shims); + 24 SDK IRX |
| VU1 (`.vutext`) | 2 | 100% | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) |

**About 83.71% of known EE code** (**98.75%** excluding handwritten policy assembly) by code size across Main ELF + 584 battle-effect overlays.
All 584 overlays combined are **84.12%** matched in C (**99.2518%** of decompilable overlay code, excluding 2.64 MB of handwritten VU0/MMI policy assembly). **561 / 584 = 96.1%** of containers have zero open C bytes.
Overlay sizes and function counts are estimates; shared code counts in each overlay. See the [IOP & VU1 inventory](docs/IOP_VU_INVENTORY.md) and visual [code map](docs/codemap.svg).

Every one of the 584 known overlays now has matching C code.
Run `python3 -P tools/status.py` for current numbers.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md)
and [overlay guide](overlays/README.md).

## License

Project-authored source is released under the [MIT License](LICENSE).

This repository contains no game data, proprietary SDK files or compiler binaries.
Final Fantasy X and related trademarks and copyrights belong to Square Enix.
