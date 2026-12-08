#!/usr/bin/env python3
"""Progress figures and charts for the README.

    python tools/progress.py

Reads build.json (every function, its segment and ROM offset), src/ (which functions are C)
and symbols.tsv (which functions are named), then writes to docs/progress/:

    card.svg        the README header card
    treemap.svg     every function as a rectangle sized by its code
    badge-*.svg     shields-style badges
    PROGRESS.md     the same figures as a table
"""

from __future__ import annotations

import json
import random
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "docs" / "progress"

SEGMENTS = [  # build.json segment -> label, file on disc
    ("exe_lib", "PSY-Q libraries", "SLUS_009.24"),
    ("exe_main", "Main executable", "SLUS_009.24"),
    ("ovl_frontend", "Frontend", "FRONTEND.OVL"),
    ("ovl_game", "Game", "GAME.OVL"),
]

FONT = "-apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif"
MONO = "ui-monospace,SFMono-Regular,Consolas,'Liberation Mono',monospace"
BG = "#0b1020"
PANEL = "#121a33"
INK = "#e8ecf8"
MUTED = "#8a94b8"
DONE = "#ffb000"       # amber: matched C
DONE_HI = "#ffd166"
TODO = "#2a3354"       # still assembly
SEG_COLORS = {"exe_lib": "#7aa2ff", "exe_main": "#ffb000", "ovl_frontend": "#c792ea", "ovl_game": "#4fd6be"}


@dataclass
class Function:
    name: str
    seg: str
    vram: int
    size: int
    is_c: bool


def load() -> list[Function]:
    build = json.loads((ROOT / "build.json").read_text(encoding="utf-8"))
    ends = {s["name"]: s["end"] for s in build["segments"] if s.get("kind") == "code"}
    named = set()
    for line in (ROOT / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:]:
        cols = line.split("\t")
        named.add(cols[2])
    by_seg: dict[str, list[dict]] = {}
    for f in build["functions"]:
        by_seg.setdefault(f["seg"], []).append(f)
    # a function ends where the next one starts; the last one of a C subsegment ends at the data that follows
    data_starts = sorted(
        {p["vram"] for s in build["segments"] for p in s.get("pieces", [])}
    )
    skip = {
        line.strip() for line in (ROOT / "tools" / "not_code.txt").read_text(encoding="utf-8").splitlines()
        if line.strip() and not line.startswith("#")
    }
    out = []
    for seg, fns in by_seg.items():
        fns.sort(key=lambda f: f["rom"])
        for i, f in enumerate(fns):
            if i + 1 < len(fns):
                size = fns[i + 1]["rom"] - f["rom"]
            else:
                after = [v for v in data_starts if v > f["vram"]]
                size = (after[0] - f["vram"]) if after else 4
            if seg == "ovl_frontend" and f["name"] in skip:
                continue
            c_path = ROOT / f["c"] if f.get("c") else None
            is_c = bool(c_path and c_path.exists())
            out.append(Function(f["name"], seg, f["vram"], max(size, 4), is_c))
    return out


def pct(a: float, b: float) -> float:
    return 100.0 * a / b if b else 0.0


def stats(fns: list[Function]) -> dict:
    total = sum(f.size for f in fns)
    done = sum(f.size for f in fns if f.is_c)
    return {
        "bytes": total,
        "bytes_c": done,
        "code_pct": pct(done, total),
        "functions": len(fns),
        "functions_c": sum(f.is_c for f in fns),
        "func_pct": pct(sum(f.is_c for f in fns), len(fns)),
    }


def esc(s: str) -> str:
    return s.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;").replace('"', "&quot;")


# ---------------------------------------------------------------- badges

def badge(label: str, value: str, color: str) -> str:
    lw = 7 * len(label) + 12
    vw = 7 * len(value) + 12
    w = lw + vw
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="20" role="img" aria-label="{esc(label)}: {esc(value)}">'
        f'<title>{esc(label)}: {esc(value)}</title><clipPath id="r"><rect width="{w}" height="20" rx="3" fill="#fff"/></clipPath>'
        f'<g clip-path="url(#r)"><rect width="{lw}" height="20" fill="#555"/><rect x="{lw}" width="{vw}" height="20" fill="{color}"/></g>'
        f'<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif" font-size="11">'
        f'<text x="{lw / 2}" y="14">{esc(label)}</text><text x="{lw + vw / 2}" y="14">{esc(value)}</text></g></svg>\n'
    )


# ---------------------------------------------------------------- treemap

def squarify(items: list[tuple[float, object]], x: float, y: float, w: float, h: float) -> list[tuple[object, float, float, float, float]]:
    """Squarified treemap (Bruls, Huizing, van Wijk). items: (weight, payload), sorted descending."""
    out: list[tuple[object, float, float, float, float]] = []
    total = sum(v for v, _ in items)
    if total <= 0 or not items:
        return out
    scale = w * h / total
    rest = [(v * scale, p) for v, p in items]

    def worst(row: list[float], side: float) -> float:
        s = sum(row)
        return max(max(side * side * r / (s * s), (s * s) / (side * side * r)) for r in row)

    while rest:
        side = min(w, h)
        row = [rest[0]]
        i = 1
        while i < len(rest) and worst([a for a, _ in row + [rest[i]]], side) <= worst([a for a, _ in row], side):
            row.append(rest[i])
            i += 1
        rest = rest[i:]
        s = sum(a for a, _ in row)
        if w >= h:  # column on the left
            cw = s / h
            cy = y
            for a, p in row:
                ch = a / cw
                out.append((p, x, cy, cw, ch))
                cy += ch
            x += cw
            w -= cw
        else:  # row on top
            rh = s / w
            cx = x
            for a, p in row:
                rw = a / rh
                out.append((p, cx, y, rw, rh))
                cx += rw
            y += rh
            h -= rh
    return out


def treemap(fns: list[Function]) -> str:
    W, H, PAD, HEAD, FOOT = 1200, 672, 8, 26, 34
    groups = []
    for seg, label, disc in SEGMENTS:
        members = [f for f in fns if f.seg == seg]
        st = stats(members)
        groups.append((st["bytes"], (seg, label, disc, members, st)))
    groups.sort(key=lambda g: -g[0])
    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="{FONT}">',
        f'<rect width="{W}" height="{H}" rx="12" fill="{BG}"/>',
    ]
    for (seg, label, disc, members, st), gx, gy, gw, gh in squarify(groups, PAD, PAD, W - 2 * PAD, H - 2 * PAD - FOOT):
        gx, gy, gw, gh = gx + 3, gy + 3, gw - 6, gh - 6
        col = SEG_COLORS[seg]
        parts.append(f'<g><title>{esc(label)} ({disc}): {st["code_pct"]:.1f}% of {st["bytes"]:,} bytes in C</title>')
        parts.append(f'<rect x="{gx:.1f}" y="{gy:.1f}" width="{gw:.1f}" height="{gh:.1f}" rx="6" fill="{PANEL}" stroke="{col}" stroke-opacity="0.55"/>')
        if gw > 120:
            title = f'{label} · {disc}' if gw > 260 else label
            parts.append(f'<text x="{gx + 10:.1f}" y="{gy + 18:.1f}" fill="{col}" font-size="13" font-weight="700">{esc(title)}</text>')
        else:
            parts.append(f'<text x="{gx + gw / 2:.1f}" y="{gy + 17:.1f}" fill="{col}" font-size="10" font-weight="700" text-anchor="middle">{esc(label.split()[0])}</text>')
        if gw > 120:
            parts.append(f'<text x="{gx + gw - 10:.1f}" y="{gy + 18:.1f}" fill="{INK}" font-size="13" font-weight="700" text-anchor="end">{st["code_pct"]:.1f}%</text>')
        items = sorted(((f.size, f) for f in members), key=lambda t: -t[0])
        parts.append(f'<g stroke="{PANEL}" stroke-width="0.6">')
        for f, x, y, w, h in squarify(items, gx + 4, gy + HEAD, gw - 8, gh - HEAD - 4):
            fill = col if f.is_c else TODO
            state = "C, matching" if f.is_c else "assembly"
            parts.append(
                f'<rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" fill="{fill}">'
                f'<title>{esc(f.name)} @ 0x{f.vram:08X}: {f.size:,} bytes, {state}</title></rect>'
            )
        parts.append("</g></g>")
    ly = H - FOOT / 2 + 4
    lx = PAD + 6
    for seg, label, _ in SEGMENTS:
        parts.append(f'<rect x="{lx}" y="{ly - 10}" width="12" height="12" rx="2" fill="{SEG_COLORS[seg]}"/>')
        parts.append(f'<text x="{lx + 18}" y="{ly}" fill="{INK}" font-size="13">{esc(label)}</text>')
        lx += 34 + 7 * len(label)
    parts.append(f'<rect x="{lx + 8}" y="{ly - 10}" width="12" height="12" rx="2" fill="{TODO}"/>')
    parts.append(f'<text x="{lx + 26}" y="{ly}" fill="{MUTED}" font-size="13">still assembly</text>')
    parts.append(f'<text x="{W - PAD - 6}" y="{ly}" fill="{MUTED}" font-size="13" text-anchor="end">One rectangle per function, sized by its code. Hover for names.</text>')
    parts.append("</svg>\n")
    return "\n".join(parts)


# ---------------------------------------------------------------- card

def card(fns: list[Function], named: int) -> str:
    W, H = 1280, 640
    st = stats(fns)
    rnd = random.Random(924)
    p = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}" font-family="{FONT}">',
        "<defs>",
        '<radialGradient id="neb1" cx="78%" cy="22%" r="55%"><stop offset="0" stop-color="#3b2a7a" stop-opacity="0.75"/><stop offset="1" stop-color="#3b2a7a" stop-opacity="0"/></radialGradient>',
        '<radialGradient id="neb2" cx="12%" cy="95%" r="50%"><stop offset="0" stop-color="#0e5c6b" stop-opacity="0.55"/><stop offset="1" stop-color="#0e5c6b" stop-opacity="0"/></radialGradient>',
        f'<linearGradient id="bar" x1="0" x2="1"><stop offset="0" stop-color="{DONE}"/><stop offset="1" stop-color="{DONE_HI}"/></linearGradient>',
        '<filter id="glow" x="-20%" y="-50%" width="140%" height="200%"><feGaussianBlur stdDeviation="6" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>',
        "</defs>",
        f'<rect width="{W}" height="{H}" fill="{BG}"/>',
        f'<rect width="{W}" height="{H}" fill="url(#neb1)"/>',
        f'<rect width="{W}" height="{H}" fill="url(#neb2)"/>',
    ]
    # starfield, with a few streaks
    for _ in range(260):
        x, y = rnd.uniform(0, W), rnd.uniform(0, H)
        r = rnd.choice([0.5, 0.6, 0.8, 1.0, 1.0, 1.4])
        p.append(f'<circle cx="{x:.0f}" cy="{y:.0f}" r="{r}" fill="#fff" opacity="{rnd.uniform(0.25, 0.9):.2f}"/>')
    for _ in range(14):
        x, y = rnd.uniform(560, W), rnd.uniform(40, 300)
        ln = rnd.uniform(40, 120)
        p.append(f'<line x1="{x:.0f}" y1="{y:.0f}" x2="{x + ln:.0f}" y2="{y - ln * 0.18:.0f}" stroke="#9fb4ff" stroke-width="1" opacity="{rnd.uniform(0.15, 0.4):.2f}"/>')

    # title block
    p += [
        f'<text x="72" y="118" fill="{MUTED}" font-family="{MONO}" font-size="20" letter-spacing="4">PLAYSTATION · SLUS-00924 · 2000</text>',
        f'<text x="68" y="196" fill="{INK}" font-size="76" font-weight="800" letter-spacing="1">STAR TREK: INVASION</text>',
        f'<text x="72" y="246" fill="{DONE}" font-size="34" font-weight="600" letter-spacing="2">matching decompilation</text>',
    ]

    # big figure
    p += [
        f'<text x="68" y="404" fill="{DONE}" font-size="132" font-weight="800" filter="url(#glow)">{st["code_pct"]:.1f}%</text>',
        f'<text x="76" y="446" fill="{MUTED}" font-size="22">of the code rebuilt as C, byte for byte</text>',
    ]

    # side stats
    sx = 760
    rows = [
        (f'{st["functions_c"]:,}', f'of {st["functions"]:,} functions in C'),
        (f"{named:,}", "functions named and annotated"),
        ("GCC 2.7.2", "original PSY-Q compiler, -O2 -G8"),
    ]
    for i, (big, small) in enumerate(rows):
        y = 318 + i * 62
        p.append(f'<rect x="{sx}" y="{y - 34}" width="4" height="44" rx="2" fill="{DONE}"/>')
        p.append(f'<text x="{sx + 20}" y="{y - 4}" fill="{INK}" font-size="30" font-weight="700">{esc(big)}</text>')
        p.append(f'<text x="{sx + 20}" y="{y + 18}" fill="{MUTED}" font-size="17">{esc(small)}</text>')

    # per-segment bar: one stretch per segment, sized by its code, filled as far as it is C
    bx, bw, by, bh = 72, 1136, 496, 22
    total = st["bytes"]
    p.append(f'<clipPath id="barclip"><rect x="{bx}" y="{by}" width="{bw}" height="{bh}" rx="{bh / 2}"/></clipPath>')
    p.append(f'<g clip-path="url(#barclip)"><rect x="{bx}" y="{by}" width="{bw}" height="{bh}" fill="{TODO}"/>')
    x = bx
    for seg, _, _ in SEGMENTS:
        sst = stats([f for f in fns if f.seg == seg])
        seg_w = bw * sst["bytes"] / total
        p.append(f'<rect x="{x:.1f}" y="{by}" width="{seg_w * sst["code_pct"] / 100:.1f}" height="{bh}" fill="{SEG_COLORS[seg]}"/>')
        p.append(f'<rect x="{x + seg_w - 1.5:.1f}" y="{by}" width="3" height="{bh}" fill="{BG}"/>')
        x += seg_w
    p.append("</g>")
    col_w = bw / len(SEGMENTS)
    for i, (seg, label, disc) in enumerate(SEGMENTS):
        sst = stats([f for f in fns if f.seg == seg])
        cx = bx + i * col_w
        p.append(f'<circle cx="{cx + 7}" cy="{by + 50}" r="6" fill="{SEG_COLORS[seg]}"/>')
        p.append(f'<text x="{cx + 20}" y="{by + 56}" fill="{INK}" font-size="18" font-weight="700">{esc(label)}</text>')
        p.append(f'<text x="{cx + 20}" y="{by + 80}" fill="{MUTED}" font-family="{MONO}" font-size="14">{esc(disc)} · {sst["code_pct"]:.1f}%</text>')
    p.append("</svg>\n")
    return "\n".join(p)


def main() -> None:
    fns = load()
    named = sum(1 for _ in (ROOT / "symbols.tsv").read_text(encoding="utf-8").splitlines()[1:])
    st = stats(fns)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "card.svg").write_text(card(fns, named), encoding="utf-8")
    (OUT / "treemap.svg").write_text(treemap(fns), encoding="utf-8")
    (OUT / "badge-code.svg").write_text(badge("code in C", f'{st["code_pct"]:.1f}%', "#e09a00"), encoding="utf-8")
    (OUT / "badge-functions.svg").write_text(badge("functions", f'{st["functions_c"]:,} / {st["functions"]:,}', "#347abe"), encoding="utf-8")
    (OUT / "badge-rebuild.svg").write_text(badge("rebuild", "byte-identical", "#2ea44f"), encoding="utf-8")
    (OUT / "badge-named.svg").write_text(badge("annotated", f"{named:,}", "#2e9e8a"), encoding="utf-8")
    lines = [
        "# Progress",
        "",
        "Generated by `python tools/progress.py`.",
        "",
        "| Segment | File | Functions in C | Code in C |",
        "| :-- | :-- | --: | --: |",
    ]
    for seg, label, disc in SEGMENTS:
        s = stats([f for f in fns if f.seg == seg])
        lines.append(f'| {label} | `{disc}` | {s["functions_c"]:,} / {s["functions"]:,} | {s["code_pct"]:.1f}% ({s["bytes_c"]:,} / {s["bytes"]:,} bytes) |')
    lines.append(f'| **Total** | | **{st["functions_c"]:,} / {st["functions"]:,}** | **{st["code_pct"]:.1f}%** ({st["bytes_c"]:,} / {st["bytes"]:,} bytes) |')
    (OUT / "PROGRESS.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))


if __name__ == "__main__":
    main()
