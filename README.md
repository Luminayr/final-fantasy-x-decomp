# Final Fantasy X decompilation

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

| Part | Files | Code in C | Decompilable C | Functions in C |
|---|---:|---:|---:|---:|
| Main ELF | 1 | 79.42% | 93.58% | 10,928 / 11,612 (94.11%) |
| Completed overlays | 342 | 100% | 100% | 342 / 584 full (+213 with only policy assembly remaining = 555 / 584) |
| Partially decompiled overlays | 242 | 71.83% | 98.33% | 72.49% distinct bytes across all overlays (90.63% decompilable distinct) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 91.90% | 92.80% | 414 / 422 (98.10%) — 184 C89 units (`binutils 2.9.1`, zero `.s` shims); + 24 SDK IRX |
| VU1 (`.vutext`) | 2 | 100% | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) |

**About 83.57% of known EE code** (**98.59%** excluding handwritten policy assembly) by code size across Main ELF + 584 battle-effect overlays.
All 584 overlays combined are **84.06%** matched in C (**99.1869%** of decompilable overlay code, excluding 2.65 MB of handwritten VU0/MMI policy assembly). **555 / 584 = 95.0%** of containers have zero open C bytes.
Overlay sizes and function counts are estimates; shared code counts in each overlay. See the [IOP & VU1 inventory](docs/IOP_VU_INVENTORY.md) and visual [code map](docs/codemap.svg).

Every one of the 584 known overlays now has matching C code.
Run `python3 -P tools/status.py` for current numbers.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md)
and [overlay guide](overlays/README.md).
