#!/usr/bin/env python3
"""Build baserom.exe from your own copy of Star Trek: Invasion (USA, SLUS-00924).

The decompilation targets one image: the main executable followed by the two
code overlays, each padded the way decomp.wtf lays them out:

    SLUS_009.24 | pad | FRONTEND.OVL | pad | GAME.OVL | pad

Extract the three files from your disc (any ISO tool will do) and run:

    python tools/make_baserom.py SLUS_009.24 FRONTEND.OVL GAME.OVL

The result is checked against the expected SHA-1 before it is written.
"""

from __future__ import annotations

import hashlib
import sys
from pathlib import Path

EXPECTED_SHA1 = "e43f8925cedfc7bed81c8ef1f7d7092c148ef09e"
OUTPUT = Path(__file__).resolve().parent.parent / "baserom.exe"


def pad16(data: bytearray, extra: int = 0) -> None:
    data += bytes(-len(data) % 0x10 + extra)


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(__doc__)
        return 2
    exe, frontend, game = (Path(p) for p in argv)
    data = bytearray(exe.read_bytes())
    for overlay in (frontend, game):
        pad16(data, 0x10)
        data += overlay.read_bytes()
    pad16(data)
    digest = hashlib.sha1(data).hexdigest()
    if digest != EXPECTED_SHA1:
        print(f"SHA-1 mismatch: got {digest}, expected {EXPECTED_SHA1}.")
        print("Only the USA release (SLUS-00924) is supported.")
        return 1
    OUTPUT.write_bytes(data)
    print(f"wrote {OUTPUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
