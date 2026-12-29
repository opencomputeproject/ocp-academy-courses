#!/usr/bin/env python3
"""
validate_package.py — sanity-check a finished SCORM folder before delivery.

Usage:
    python validate_package.py <folder>

Checks:
  - imsmanifest.xml exists and declares SCORM 1.2
  - index.html exists
  - For each <resource>: every <file href="..."/> resolves to a real file
  - For each moduleN.html: every audioMap path resolves on disk
  - Each moduleN.html has slide IDs 1..N contiguously
  - No file in the folder is larger than 50 MB (likely a mistake)
  - Brand logos and scorm_api.js are present

Exits 0 on clean validation, 1 with a list of failures otherwise.
"""

from __future__ import annotations
import argparse
import json
import re
import sys
from pathlib import Path
from xml.etree import ElementTree as ET

from render_index import scorm_metadata_title
import single_sco
import slides_syllabus


def main():
    p = argparse.ArgumentParser()
    p.add_argument("folder", type=Path)
    args = p.parse_args()
    root = args.folder.resolve()
    if not root.is_dir():
        sys.exit(f"Not a directory: {root}")

    errors: list[str] = []
    warnings: list[str] = []

    def err(m): errors.append(m)
    def warn(m): warnings.append(m)

    manifest = root / "imsmanifest.xml"
    index = root / "index.html"
    api = root / "scorm_api.js"
    course_json = root / "course.json"
    course = {}
    if course_json.exists():
        try:
            course = json.loads(course_json.read_text(encoding="utf-8"))
        except json.JSONDecodeError as e:
            err(f"course.json does not parse: {e}")

    if not manifest.exists():
        err("imsmanifest.xml is missing")
    if not index.exists():
        err("index.html is missing")
    if not api.exists():
        err("scorm_api.js is missing")

    if course:
        modules = course.get("modules") or []
        final_slides = modules[-1].get("slides") if modules and isinstance(modules[-1], dict) else []
        final_slide = final_slides[-1] if final_slides and isinstance(final_slides[-1], dict) else {}
        if final_slide.get("type") == "course_complete" and final_slide.get("term_refs"):
            err("course.json: the final course_complete slide must not define term_refs")

    if manifest.exists():
        try:
            tree = ET.parse(manifest)
            issues = slides_syllabus.validate(course, tree, root)
            if course and not issues:
                issues = single_sco.validate(course, tree, root)
            errors.extend(issues)
            ns = {"ims": slides_syllabus.IMS}
            if course:
                manifest_title = tree.findtext(
                    ".//ims:organizations/ims:organization/ims:title",
                    namespaces=ns,
                )
                expected_title = scorm_metadata_title(course)
                if manifest_title != expected_title:
                    err(
                        "manifest organization title does not match course language metadata "
                        f"— expected {expected_title!r}, got {manifest_title!r}"
                    )
            for res in tree.findall(".//ims:resource", ns):
                for f in res.findall("ims:file", ns):
                    href = f.get("href")
                    if href and not (root / href).exists():
                        err(f"manifest references missing file: {href}")
        except ET.ParseError as e:
            err(f"imsmanifest.xml does not parse: {e}")

    for module_file in sorted(root.glob("module*.html")):
        html = module_file.read_text(errors="replace")
        slide_ids = [int(m.group(1)) for m in re.finditer(r'data-slide="(\d+)"', html)]
        if not slide_ids:
            err(f"{module_file.name}: no data-slide markers")
        else:
            expected = list(range(1, max(slide_ids) + 1))
            if sorted(slide_ids) != expected:
                err(f"{module_file.name}: slide IDs not contiguous 1..{max(slide_ids)} — got {sorted(slide_ids)}")
        # audioMap audit
        m = re.search(r"const audioMap\s*=\s*\{([^}]*)\}", html, re.S)
        if m:
            for entry in re.finditer(r'(\d+):\s*"([^"]+)"', m.group(1)):
                audio_rel = entry.group(2)
                if not (root / audio_rel).exists():
                    err(f"{module_file.name}: audioMap references missing audio: {audio_rel}")

    # Big-file warning
    for f in root.rglob("*"):
        if f.is_file() and f.stat().st_size > 50 * 1024 * 1024:
            warn(f"large file (>50MB): {f.relative_to(root)} ({f.stat().st_size // (1024*1024)} MB)")

    if errors:
        print(f"\n{len(errors)} error(s):")
        for e in errors:
            print(f"  - {e}")
    if warnings:
        print(f"\n{len(warnings)} warning(s):")
        for w in warnings:
            print(f"  - {w}")
    if not errors:
        print(f"\nOK — package at {root} validates.")
        return 0
    return 1


if __name__ == "__main__":
    sys.exit(main())
