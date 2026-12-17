"""Verify a rebuild against the December 2026 course, independent of ZIP timestamps."""
import argparse
import hashlib
import json
from pathlib import Path
import zipfile

TOOLS = Path(__file__).resolve().parent / "toolchain"


def sha256(stream):
    digest = hashlib.sha256()
    for chunk in iter(lambda: stream.read(1024 * 1024), b""):
        digest.update(chunk)
    return digest.hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("package", type=Path)
    args = parser.parse_args()
    reference = json.loads((TOOLS / "provenance.json").read_text(encoding="utf-8"))
    differences = []
    for name, expected in reference["files"].items():
        with (TOOLS / name).open("rb") as source:
            if sha256(source) != expected:
                differences.append(f"Changed toolchain file {name}")
    files = reference["published_runtime_sha256"]
    with zipfile.ZipFile(args.package) as package:
        names = set(package.namelist())
        if len(names) != len(package.infolist()):
            differences.append("Duplicate paths in package")
        for name in sorted(names - files.keys()):
            differences.append(f"Unexpected file {name}")
        for name in sorted(files.keys() - names):
            differences.append(f"Missing file {name}")
        for name in sorted(names & files.keys()):
            with package.open(name) as runtime:
                if sha256(runtime) != files[name]:
                    differences.append(f"Changed runtime file {name}")
    if differences:
        raise SystemExit("\\n".join(differences))
    print(f"Verified the pinned toolchain and all {len(files)} published runtime files.")


if __name__ == "__main__":
    main()
