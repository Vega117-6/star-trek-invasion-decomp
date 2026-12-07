# Star Trek: Invasion — decompilation

A matching decompilation of **Star Trek: Invasion** (Warthog / Activision, 2000) for the
PlayStation, USA release **SLUS-00924**.

Matching means the C here, built with the game's original compiler (GCC 2.7.2 for PSY-Q,
`-O2 -G8`), produces exactly the original machine code, byte for byte.

> **This repository contains no game data.** No disc image, executable, overlay, assembly,
> graphics, audio or text extracted from the game. You need your own copy of the game: the
> build extracts everything else from it on your machine.

## Status

| | |
| :-- | :-- |
| Functions in C | **2,726 of 2,925** (main executable, `FRONTEND.OVL`, `GAME.OVL`) |
| Code matched | **95.2%** |
| Named and annotated functions | **2,795** in [`symbols.tsv`](symbols.tsv) |
| Full rebuild | **Not yet.** Every function matches on its own, but the whole-image link still fails: about 100 symbols are defined twice (C files that also carry a copy of a neighbouring function) and one section in the main executable is placed out of order by the linker script. Fixing the link is the next milestone. |

## Layout

| Path | What it is |
| :-- | :-- |
| `src/exe_lib/` | PSY-Q library functions linked into the main executable. |
| `src/exe_main/` | Game code in the main executable `SLUS_009.24`. |
| `src/ovl_frontend/` | `FRONTEND.OVL`: menus, mission select, briefings, options. |
| `src/ovl_game/` | `GAME.OVL`: flight, AI, weapons, HUD, mission scripts. |
| `include/common.h` | Types, structs, globals and prototypes worked out so far. |
| `symbols.tsv` | Every named function: segment, address, name, status, note. |
| `symbol_addrs.txt` | The same names in [splat](https://github.com/ethteck/splat) format. |
| `splat.yaml` | How the game image is split into code and data. |
| `build.json`, `build.py` | How each file is built, and the build itself. |
| `objdiff.json` | Per-function units for [objdiff](https://github.com/encounter/objdiff). |
| `tools/make_baserom.py` | Builds the target image from your disc files. |

Each C file starts with a comment giving the function's name, address, file of origin,
status and what it does. The two overlays load at the same address (`0x8006C268`), so their
addresses overlap: in `symbols.tsv` the `segment` column tells them apart, and overlay files
that still have a generic `func_XXXXXXXX` file name carry their real name in that comment.

### `symbols.tsv`

Tab-separated, one row per function, with a header:

| Column | Meaning |
| :-- | :-- |
| `segment` | `exe` (`SLUS_009.24`), `ovl_frontend` (`FRONTEND.OVL`) or `ovl_game` (`GAME.OVL`) |
| `address` | RAM address of the function's first instruction |
| `name` | Our name for it |
| `status` | `confirmed` (proved from code or at runtime), `hot` (seen running), `guessed` (hypothesis) |
| `note` | What it does, and the evidence |

It can be loaded into Ghidra, IDA or an emulator debugger to label a disassembly.

## Build

Requirements: Python 3.11+, [splat](https://github.com/ethteck/splat), and
[decomp.wtf](https://decomp.wtf) for its pinned period compiler and binutils (Linux or WSL).

1. Extract `SLUS_009.24`, `FRONTEND.OVL` and `GAME.OVL` from your disc with any ISO tool.
2. Build the target image (its SHA-1 is checked):
   ```
   python tools/make_baserom.py SLUS_009.24 FRONTEND.OVL GAME.OVL
   ```
3. Build and compare:
   ```
   python build.py              # extract asm/data from baserom.exe (first run), build, compare
   python build.py check NAME   # check one function's C against the original
   python build.py status       # how many functions are C so far
   ```

`baserom.exe`, `asm/`, `assets/` and `build/` are generated from your copy and are in
`.gitignore`: never commit them.

## Contributing

Pick a function that is still assembly, write it as `src/<segment>/<name>.c` with
`#include "common.h"` first, add it to `build.json`, and run `python build.py check <name>`
until it reports *identical*. Shared types go in `include/common.h`.

## Legal

Star Trek: Invasion is © its respective rights holders. This project is not affiliated with
or endorsed by them. It contains only original C source written to reproduce the game's
behaviour, together with names and notes; it does not include any part of the game itself.
