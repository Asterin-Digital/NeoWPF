"""
Find a header file who's first lines don't match the expected marker.
"""

import os
import sys

MARKER = """/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

/*
Do not include this in your project!
This is a NeoWPF internal header file.
Include the master umbrella instead via #include <NeoWPF/NeoWPF.h>
*/

#pragma once
"""

EXCLUDED_FILES = {"NeoWPF.h", "NeoWPFx.h"} # our umbrella header's dont shouldn't have the internal marker nor this exact license text.

TARGET_SUBDIRS = [
    os.path.join("include", "NeoWPF"),
    os.path.join("include", "Internal", "NeoWPF"),
]


def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    base_dir = os.path.dirname(script_dir)

    bad_files = []

    for subdir in TARGET_SUBDIRS:
        target_dir = os.path.normpath(os.path.join(base_dir, subdir))

        if not os.path.isdir(target_dir):
            print(f"Error: directory not found: {target_dir}", file=sys.stderr)
            sys.exit(1)

        for root, dirs, files in os.walk(target_dir):
            dirs.sort()
            for entry in sorted(files):
                if entry in EXCLUDED_FILES:
                    continue

                full_path = os.path.join(root, entry)

                try:
                    with open(full_path, "r", encoding="utf-8") as f:
                        content = f.read()
                except (OSError, UnicodeDecodeError) as e:
                    print(f"Warning: could not read {full_path}: {e}", file=sys.stderr)
                    bad_files.append(full_path)
                    continue

                if not content.startswith(MARKER):
                    bad_files.append(full_path)

    print(f"Found {len(bad_files)} files")
    for path in bad_files:
        print(f"- {os.path.relpath(path, base_dir)}")


if __name__ == "__main__":
    main()