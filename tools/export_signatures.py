"""Export every named function prototype to signatures/functions.csv.

Run inside IDA (File -> Script file...) with the supported build's database
open. The output path is derived from this file's location, so the export
always lands in the repository next to signatures/README.md.

The export is DE-only: it reads the supported build's database and nothing
else.
"""

import csv
import os
import time

import ida_funcs
import ida_hexrays
import ida_name
import idautils

IMAGE_BASE = 0x140000000

# Names that are labels or compiler artefacts rather than engine functions.
SKIP = (
    "sub_",
    "nullsub_",
    "j_",
    "unknown_libname_",
    "__imp_",
    "loc_",
    "unk_",
    "byte_",
    "word_",
    "dword_",
    "qword_",
    "off_",
    "xmmword_",
    "asc_",
    "stru_",
)


def signature(ea):
    """Hex-Rays prototype for `ea`, or None when it cannot be recovered."""
    func = ida_funcs.get_func(ea)
    if func and (func.flags & ida_funcs.FUNC_THUNK):
        targets = list(idautils.CodeRefsFrom(ea, 0))
        if targets:
            target = ida_name.get_name(targets[0]) or "0x%X" % targets[0]
            return "thunk -> %s" % target
        return "thunk"

    try:
        text = str(ida_hexrays.decompile(ea))
    except Exception:
        return None

    lines = [line.strip() for line in text.splitlines()]

    # Function comments are emitted before the prototype; skip them.
    index = 0
    while index < len(lines) and (lines[index] == "" or lines[index].startswith("//")):
        index += 1
    if index >= len(lines):
        return None

    buffer = lines[index]
    index += 1
    while index < len(lines) and buffer.count("(") > buffer.count(")"):
        buffer += " " + lines[index]
        index += 1

    return " ".join(buffer.split())


def main():
    started = time.time()
    rows = []

    for ea, name in idautils.Names():
        if name.startswith(SKIP):
            continue

        func = ida_funcs.get_func(ea)
        if not func or func.start_ea != ea:
            continue

        prototype = signature(ea)
        if not prototype:
            continue

        rows.append((ea - IMAGE_BASE, name, prototype))

    rows.sort()

    repository = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    output = os.path.join(repository, "signatures", "functions.csv")
    os.makedirs(os.path.dirname(output), exist_ok=True)

    with open(output, "w", newline="", encoding="utf-8") as handle:
        writer = csv.writer(handle)
        writer.writerow(["rva", "name", "signature"])
        writer.writerows(rows)

    named = sum(1 for _, name, _ in rows if name.startswith("M2DE_"))
    print(
        "wrote %d signatures (%d M2DE_*, %d other) to %s in %.1fs"
        % (len(rows), named, len(rows) - named, output, time.time() - started)
    )


if __name__ == "__main__":
    main()
