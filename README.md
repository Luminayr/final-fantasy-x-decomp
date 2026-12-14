# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

All catalogued decompilable functions in the main executable and all 584 battle-effect overlays have matching C code.
The [code map](docs/codemap.svg) shows where the remaining handwritten assembly lives.

| Part | Files | C coverage | Matched code | Proven handwritten assembly |
|---|---:|---:|---|---|
| Main ELF | 1 | 100% | 11,402 / 11,402 functions | 210 functions using `INCLUDE_HASM` |
| Battle-effect overlays | 584 | 100% | 451 entirely in C, 133 combining C and assembly | 657 function instances, 1,456,624 bytes |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 100% | 422 / 422 functions in C. The full 90,240-byte `.text` matches, including 67 SDK import stubs. | 24 Sony SDK modules |
| VU1 (`.vutext`) | 2 | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) | none |

C coverage excludes [proven handwritten assembly](docs/ASM_POLICY.md). Including that assembly in the denominator,
C accounts for **91.92% of known EE function bytes** across the main ELF and overlays. Overlay sizes are estimates.
Counting repeated code in every container gives 91.60% C across overlays, or 98.07% when counting distinct bodies once.

A matching C body can still contain inline assembly and compiler workarounds. The remaining work includes
recovering types, naming fields and reducing [decompilation debt](docs/STYLE.md) while preserving the original bytes.

The [script executor](src/game/op/opus_294CD8.c) and [draw loop](src/game/op/opp_2AC750.c) now share
[typed callback tables and thread state](include/ffx/types.h). The draw loop also uses a 16-byte trail point
with three coordinates and a distance. These changes improve readability without changing C coverage.

Run `python3 -P tools/status.py` for current numbers and `python3 -P tools/codemap.py` to regenerate the map.
See the [IOP and VU1 inventory](docs/IOP_VU_INVENTORY.md) for the other processors.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md)
and [overlay guide](overlays/README.md). Join the project [Discord](https://discord.gg/arQfTWVf95) to coordinate work and chat.

## License

Project-authored source is released under the [MIT License](LICENSE).

This repository contains no game data, proprietary SDK files or compiler binaries.
Final Fantasy X and related trademarks and copyrights belong to Square Enix.
