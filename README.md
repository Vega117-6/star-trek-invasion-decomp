<img width="1280" height="640" alt="Star Trek: Invasion decompilation: 100% of the compiled code rebuilt as C" src="docs/progress/card.svg" />

# Star Trek: Invasion — decompilation

A matching decompilation of **Star Trek: Invasion** (Warthog / Activision, 2000) for the
PlayStation, USA release **SLUS-00924**: the game's code recovered as readable C, function by
function, and verified byte for byte against the original with the original compiler
(GCC 2.7.2 for PSY-Q, `-O2 -G8`).

No game file is in this repository. You bring your own disc; the build extracts everything else
from it on your machine.

## Progress

![Rebuild](docs/progress/badge-rebuild.svg) ![Code in C](docs/progress/badge-code.svg) ![Functions](docs/progress/badge-functions.svg) ![Annotated](docs/progress/badge-named.svg)

[![Progress treemap](docs/progress/treemap.svg)](docs/progress/treemap.svg)

Each rectangle is one function of the original game, sized by its code and coloured by where it
lives. Coloured: rebuilt as C that compiles to the original bytes. Hatched: hand-written
assembly, kept as assembly. Open the chart on its own to see every function's name on hover.

| Segment | File | Functions in C | Compiled, still asm | Hand-written asm | Compiled code in C | All code in C |
| :-- | :-- | --: | --: | --: | --: | --: |
| PSY-Q libraries | `SLUS_009.24` | 101 | 0 | 0 | 100% | 100.0% |
| Main executable | `SLUS_009.24` | 652 | 0 | 178 | 100% | 78.5% |
| Frontend | `FRONTEND.OVL` | 371 | 0 | 2 | 100% | 99.3% |
| Game | `GAME.OVL` | 1,603 | 0 | 3 | 100% | 99.6% |
| **Total** | | **2,727** | **0** | **183** | **100%** | **95.2%** |

Byte counts are in [PROGRESS.md](docs/progress/PROGRESS.md). Everything on this page comes from
`python tools/progress.py`.

- **Compiled code in C:** every function the original compiler produced is now matching C.
- **Hand-written asm:** routines that were written in assembly to begin with, so there is no C to
  recover. Each one is listed, with its kind, in [`tools/asm_kinds.tsv`](tools/asm_kinds.tsv).
- **Annotated:** functions with a real name and a note on what they do, in
  [`symbols.tsv`](symbols.tsv).

**Full rebuild: identical.** `python build.py` links the C and the hand-written assembly into the
whole image (executable and both overlays, 1,399,264 bytes) and it matches the original byte for
byte.

The hand-written assembly is Sony's GTE and kernel glue (`RotTransPers`, `NormalClip`,
`SetRotMatrix`, the memory-card kernel patches), 50 four-instruction BIOS call stubs, the PSY-Q
`memcpy`/`strcpy`, and Warthog's own hand-tuned renderers (`Model_DrawList*`, `Fx_*`, `Sky_*`).
It stays as assembly, as in every PlayStation decompilation.

## Annotations

[`symbols.tsv`](symbols.tsv) names and describes **2,795 functions**: tab-separated, one row per
function, ready to load into Ghidra, IDA or an emulator debugger.

| Column | Meaning |
| :-- | :-- |
| `segment` | `exe` (`SLUS_009.24`), `ovl_frontend` (`FRONTEND.OVL`) or `ovl_game` (`GAME.OVL`) |
| `address` | RAM address of the function's first instruction |
| `name` | Our name for it |
| `status` | `confirmed` (proved from code or at runtime), `hot` (seen running), `guessed` (hypothesis) |
| `note` | What it does, and the evidence |

The same name and note head every C file:

```c
/** Player_UpdateFlight @ 0x80077BA8 (GAME.OVL) [confirmed]
 * Mode 0 of state+0xC: reads input (Player_ReadFlightButtons), speed ext+0x2c toward max/min
 * ...
 */
```

The two overlays load at the same address (`0x8006C268`), so their addresses overlap: the
`segment` column tells them apart. Each C file is named after its function
(`src/ovl_game/Player_UpdateFlight.c`); the 175 functions not yet understood well enough to name
keep their address name, `func_XXXXXXXX`.

## Layout

| Path | What it is |
| :-- | :-- |
| `src/exe_lib/` | PSY-Q library functions linked into the main executable |
| `src/exe_main/` | Game code in the main executable `SLUS_009.24` |
| `src/ovl_frontend/` | `FRONTEND.OVL`: menus, mission select, briefings, options |
| `src/ovl_game/` | `GAME.OVL`: flight, AI, weapons, HUD, mission scripts |
| `include/common.h` | Types, structs, globals and prototypes worked out so far |
| `symbols.tsv` | Every named function, with its note |
| `symbol_addrs.txt` | The same names in [splat](https://github.com/ethteck/splat) format |
| `splat.yaml` | How the game image is split into code and data |
| `build.json`, `build.py` | How each file is built, and the build itself |
| `objdiff.json` | Per-function units for [objdiff](https://github.com/encounter/objdiff) |
| `tools/` | `make_baserom.py` (target image from your disc), `progress.py` (the figures above), `asm_kinds.tsv` (what each assembly routine is) |

## Getting started

You need your own copy of the USA release, Python 3.11 or later,
[splat](https://github.com/ethteck/splat), and [decomp.wtf](https://decomp.wtf) for its pinned
period compiler and binutils (Linux or WSL2).

1. Extract `SLUS_009.24`, `FRONTEND.OVL` and `GAME.OVL` from your disc with any ISO tool.
2. Build the target image. Its SHA-1 is checked, so only the right release gets through:
   ```bash
   python tools/make_baserom.py SLUS_009.24 FRONTEND.OVL GAME.OVL
   ```
3. Build and compare:
   ```bash
   python build.py              # extract asm and data from baserom.exe (first run), build, compare
   python build.py check NAME   # check one function's C against the original
   python build.py status       # how many functions are C so far
   ```

`baserom.exe`, `asm/`, `assets/` and `build/` are generated from your copy and are in
`.gitignore`: never commit them.

## Contributing

Every compiled function now matches, so the work left is making the C readable: give fields and
locals real names, replace pointer arithmetic with structs in `include/common.h`, and work out
the 175 functions still called `func_XXXXXXXX`: give each a name, add it to
[`symbols.tsv`](symbols.tsv) with a note, and rename its file and its entry in `build.json`. After any
change, `python build.py check <name>` must still report *identical*, and `python build.py` must
still rebuild the whole image byte for byte. Run `python tools/progress.py` before sending, so the
figures stay current.

## Status and legal

This repository contains no disc image, executable, overlay, assembly, graphics, audio or text
from the game, and nothing derived from one byte for byte. It holds original C written to
reproduce the game's behaviour, plus names and notes. The licence is not yet decided. Star Trek
is a trademark of its respective owners; this is an unaffiliated preservation project.
