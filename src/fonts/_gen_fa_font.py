#!/usr/bin/env python3
"""Generate font_persian_8x8.c from PersianFontDotMatris alphabet.txt (MIT)."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
src = (ROOT / "_alphabet.txt.tmp").read_text(encoding="utf-8")
blocks = {
    "single": "FA_chars_single",
    "fwd": "FA_chars_bind_to_forward",
    "back": "FA_chars_bind_to_back",
    "both": "FA_chars_bind_to_both",
}
out_arrays = {}
for key, name in blocks.items():
    m = re.search(rf"PROGMEM const unsigned char {name}\[\] = \{{(.*?)\}};", src, re.S)
    if not m:
        raise SystemExit(f"missing {name}")
    rows = []
    for line in m.group(1).splitlines():
        line = line.strip()
        if not line or line.startswith("//"):
            continue
        line = line.split("//")[0].strip().rstrip(",")
        if not line:
            continue
        parts = [p.strip() for p in line.split(",") if p.strip()]
        vals = []
        for p in parts:
            p = p.replace(" ", "")
            if p.startswith("B") or p.startswith("b"):
                vals.append(int(p[1:], 2))
            else:
                vals.append(int(p, 0))
        if len(vals) < 2:
            continue
        w = vals[0]
        cols = vals[2:10]
        while len(cols) < 8:
            cols.append(0)
        rows.append((w, cols[:8]))
    print(key, len(rows))
    out_arrays[key] = rows

names = [
    ("single", "uc1701_fa_isolated"),
    ("fwd", "uc1701_fa_initial"),
    ("back", "uc1701_fa_final"),
    ("both", "uc1701_fa_medial"),
]
lines = [
    "/**",
    " * @file    font_persian_8x8.c",
    " * @brief   Persian 8x8 contextual glyphs (MIT).",
    " *",
    " * Glyph bitmaps adapted from ali77gh/PersianFontDotMatris (MIT License).",
    " * Auto-generated — do not hand-edit; regenerate with _gen_fa_font.py.",
    " */",
    '#include "font_persian_8x8.h"',
    "",
    "/* Each glyph: [0]=width, [1..8]=column bytes (COL_LSB_TOP). */",
]
for key, cname in names:
    lines.append(f"const uint8_t {cname}[UC1701_FA_GLYPH_COUNT][9] = {{")
    for w, cols in out_arrays[key]:
        colstr = ", ".join(f"0x{c:02X}U" for c in cols)
        lines.append(f"    {{ {w}U, {colstr} }},")
    lines.append("};")
    lines.append("")

out = ROOT / "font_persian_8x8.c"
out.write_text("\n".join(lines) + "\n", encoding="utf-8")
print("wrote", out)
