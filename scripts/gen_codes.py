#!/usr/bin/env python3
"""Regenerate loader/include/fastany_codes.h from fastany/codes/*.gct."""
import os
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
out = ['// Generated from codes/*.gct by scripts/gen_codes.py. Do not edit.',
       '// "Fast Any%" + "Fix Manta Splitting" from https://gct.zint.ch, "No aggro 3rd Chomplet" from Moonshine.',
       '#ifndef __FASTANY_CODES_H__', '#define __FASTANY_CODES_H__', '']
for v in ["GMSJ01", "GMSE01", "GMSP01"]:
    d = open(os.path.join(root, "codes", v + ".gct"), "rb").read()
    out.append(f"static const unsigned char fastany_{v}[{len(d)}] __attribute__((aligned(32))) = {{")
    for i in range(0, len(d), 16):
        out.append("\t" + ", ".join(f"0x{b:02X}" for b in d[i:i + 16]) + ",")
    out.append("};\n")
out.append("#endif")
open(os.path.join(root, "launcher", "loader", "include", "fastany_codes.h"), "w").write("\n".join(out) + "\n")
