# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

| Part | Files | Code in C | Decompilable C | Functions in C |
|---|---:|---:|---:|---:|
| Main ELF | 1 | 84.70% | 96.57% | 11,149 / 11,612 (96.01%) |
| Completed overlays | 357 | 100% | 100% | 357 / 584 full (+215 with only policy assembly remaining = 572 / 584) |
| Partially decompiled overlays | 227 | 71.09% | 98.75% | 76.74% distinct bytes across all overlays (93.56% decompilable distinct) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 99.02% | 100% | 422 / 422 (100%) — 192 C89 units (`binutils 2.9.1`, zero `.s` shims); + 24 SDK IRX |
| VU1 (`.vutext`) | 2 | 100% | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) |

**About 84.59% of known EE code** (**99.12%** excluding handwritten policy assembly) by code size across Main ELF + 584 battle-effect overlays.
All 584 overlays combined are **84.58%** matched in C (**99.44%** of decompilable overlay code, excluding 2.59 MB of handwritten VU0/MMI policy assembly). **572 / 584 = 97.9%** of containers have zero open C bytes.
Overlay sizes and function counts are estimates; shared code counts in each overlay. See the [IOP & VU1 inventory](docs/IOP_VU_INVENTORY.md) and visual [code map](docs/codemap.svg).

Every one of the 584 known overlays now has matching C code.
Run `python3 -P tools/status.py` for current numbers.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md)
and [overlay guide](overlays/README.md). Join the project [Discord](https://discord.gg/arQfTWVf95) to coordinate work and chat.

## License

Project-authored source is released under the [MIT License](LICENSE).

This repository contains no game data, proprietary SDK files or compiler binaries.
Final Fantasy X and related trademarks and copyrights belong to Square Enix.
