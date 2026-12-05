# Final Fantasy X decompilation

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

| Part | Files | Code in C | Decompilable C | Functions in C |
|---|---:|---:|---:|---:|
| Main ELF | 1 | 82.15% | 95.33% | 11,083 / 11,612 (95.44%) |
| Completed overlays | 344 | 100% | 100% | 344 / 584 full (+221 with only policy assembly remaining = 565 / 584) |
| Partially decompiled overlays | 240 | 71.72% | 98.61% | 73.77% distinct bytes across all overlays (92.22% decompilable distinct) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 99.01% | 99.99% | 421 / 422 (99.76%) — 191 C89 units (`binutils 2.9.1`, zero `.s` shims; only 12 B handwritten `get_sp` remains); + 24 SDK IRX |
| VU1 (`.vutext`) | 2 | 100% | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) |

**About 83.97% of known EE code** (**98.90%** excluding handwritten policy assembly) by code size across Main ELF + 584 battle-effect overlays.
All 584 overlays combined are **84.19%** matched in C (**99.3323%** of decompilable overlay code, excluding 2.64 MB of handwritten VU0/MMI policy assembly). **565 / 584 = 96.7%** of containers have zero open C bytes.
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
