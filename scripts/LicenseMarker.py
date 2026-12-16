from pathlib import Path
import argparse
import re


MPL_HEADER = """/*
This Source Code Form is subject to the terms of the Mozilla Public
License, v. 2.0. If a copy of the MPL was not distributed with this
file, You can obtain one at https://mozilla.org/MPL/2.0/.

Copyright (c) 2026 Asterin Digital
*/

"""

APACHE_MARKER = "Apache 2.0 License"
LICENSE_BLOCK_PATTERN = re.compile(
    r"\A/\*\s*Apache 2\.0 License.*?See LICENSE file in the project root for full license text\.\s*\*/\s*\n?",
    re.DOTALL,
)

EXCLUDED_DIRS = {
    ".git",
    ".vs",
    ".vscode",
    "build",
    "Debug",
    "out",
    "NWpfBuild",
    "private",
    "reports",
    "vcpkg_installed",
    "NeoCM",
    "NeoPM",
    "NeoLint",
}


def iter_code_files(root: Path):
    for path in root.rglob("*"):
        if not path.is_file() or path.suffix not in {".cpp", ".h"}:
            continue

        relative = path.relative_to(root)
        if any(part in EXCLUDED_DIRS for part in relative.parts[:-1]):
            continue

        yield path


def mark_license(path: Path, dry_run: bool = False):
    original_text = path.read_text(encoding="utf-8-sig")
    normalized = original_text.lstrip("\ufeff")

    if MPL_HEADER in normalized:
        return False

    updated = LICENSE_BLOCK_PATTERN.sub("", normalized, count=1)
    if APACHE_MARKER in updated[:200]:
        apache_line = re.compile(
            r"/\*\s*Apache 2\.0 License.*?\*/\s*\n?",
            re.DOTALL,
        )
        updated = apache_line.sub("", updated, count=1)

    new_text = MPL_HEADER + updated.lstrip("\n")

    if not dry_run:
        path.write_text(new_text, encoding="utf-8")

    return True


def main():
    parser = argparse.ArgumentParser(
        description="Mark NeoWPF C++ source and headers with the Mozilla Public License."
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=Path(__file__).resolve().parents[1],
        help="Project root to scan. Defaults to the NeoWPF repository root.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Show which files would be updated without changing them.",
    )
    args = parser.parse_args()

    root = args.root.resolve()
    updated = []
    skipped = 0

    for code_file in sorted(iter_code_files(root)):
        changed = mark_license(code_file, dry_run=args.dry_run)
        if changed:
            updated.append(str(code_file.relative_to(root)))
        else:
            skipped += 1

    action = "Would update" if args.dry_run else "Updated"
    print(f"{action}: {len(updated)} C++ file(s)")

    if updated:
        print("\nModified files:")
        for path in updated:
            print(f"- {path}")

    print(f"Skipped already-marked or excluded files: {skipped}")


if __name__ == "__main__":
    main()
