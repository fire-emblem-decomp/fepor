#!/usr/bin/env python3
"""List words in the source that the host reads as smaller fields.

A table such as {0x0009000A, 0x000B001F} written as u32 holds the console's bytes, but a little-endian host sees every pair
of halves in the wrong order. Give the table its real type, or unpack it on the host and add it to ALLOW with the reason.
It sees reads through a cast of the name. A word copied to a local first, or reached through a generated pointer, stays unseen.
usage: packed_table_scan.py [--check]     --check fails when a row is neither fixed nor in ALLOW
"""
import argparse
import re
import sys
from pathlib import Path
from unit_paths import game_sources

ROOT = Path(__file__).resolve().parent.parent
DEFINITION = re.compile(r"\b(u32|s32|u16|s16)\s+(\w*lbl_[0-9A-F]{8}\w*)\s*(\[[^\]]*\])?\s*=\s*(\{[^;]*\}|0x[0-9A-Fa-f]+);")
# a cast through the address: (*(T (*))&NAME), (*(T (*)[])&NAME), *(T *)&NAME, also as the inner one of two
CAST = r"\*\s*\(\s*(?:const\s+)?(\w+)\s*(?:\(\s*\*\s*\)(?:\[\w*\])?|\*)\s*\)\s*&\s*\(?\*?\(?[^&;\n]*&?\s*"
SAME = {"u32", "s32", "f32", "int", "uptr", "sptr"}
FLOATS = "floats, a word each"
ALLOW = {
  "lbl_802744E0": FLOATS, "lbl_80274504": FLOATS, "lbl_8027451C": FLOATS, "lbl_80271040": FLOATS, "CAPTION_OUTLINE": FLOATS,
  "lbl_802A23A0": "unpacked by fepor_unpack_render_mode", "lbl_802A23DC": "unpacked by fepor_unpack_render_mode",
  "lbl_802A2418": "unpacked by fepor_unpack_render_mode", "lbl_802A2454": "unpacked by fepor_unpack_render_mode",
  "lbl_802A2490": "unpacked by fepor_unpack_render_mode", "lbl_8028FE60": "the host shifts the half out of the word",
  "u16 lbl_802739B0": "halves, copied whole", "s16 lbl_8037887C": "halves, read as a pair",
  "lbl_80378CC0__raw": "port_gxcolor_from_word", "lbl_803770B0__raw": "port_gxcolor_from_word", "lbl_803770B4__raw": "port_gxcolor_from_word",
  "PROGRESSIVE_MENU_COLOR__raw": "port_gxcolor_from_word in ProgressiveDrawWindow", "EURGB60_MENU_COLOR__raw": "port_gxcolor_from_word in EuRgb60DrawWindow",
}


def main():
  PARSER = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  PARSER.add_argument("--check", action="store_true")
  ARGS = PARSER.parse_args()
  TEXT = {ROOT / P: (ROOT / P).read_text(errors="replace") for P in game_sources(".c", ".inc", ROOT=ROOT)}
  BAD = SEEN = 0
  for FILE, SOURCE in TEXT.items():
    for MATCH in DEFINITION.finditer(SOURCE):
      WIDTH, NAME, _, VALUES = MATCH.groups()
      HALF = 1 << (16 if WIDTH in ("u32", "s32") else 8)
      if not any(int(V, 16) >= HALF for V in re.findall(r"0x([0-9A-Fa-f]+)", VALUES)):
        continue
      SMALL = set()
      for USER, OTHER in TEXT.items():
        # a static word belongs to its file
        if NAME in OTHER and (USER == FILE or "__raw" not in NAME):
          SMALL |= {T for T in re.findall(CAST + re.escape(NAME) + r"\b", OTHER) if T not in SAME}
      if not SMALL:
        continue
      SEEN += 1
      REASON = ALLOW.get(NAME) or ALLOW.get(f"{WIDTH} {NAME}")
      BAD += REASON is None
      if REASON is None or not ARGS.check:
        print(f"{FILE.relative_to(ROOT)}: {WIDTH} {NAME} is read as {', '.join(sorted(SMALL))}: {REASON or 'NOT REVIEWED'}")
  print(f"packed_table_scan: {SEEN} words read as other types, {BAD} not reviewed")
  return 1 if ARGS.check and BAD else 0


if __name__ == "__main__":
  sys.exit(main())
