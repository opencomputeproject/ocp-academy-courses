#!/usr/bin/env python3
"""Report source-level quality gates for a newly authored Slides course.

Usage:
    python slides_course_qa.py course.json --fail-on-flags
    python slides_course_qa.py course.json --repo-root /path/to/repo --fail-on-flags
    python slides_course_qa.py course.json --allow-missing-module-video 3 --fail-on-flags

This complements, rather than replaces, rendered visual inspection. It verifies
per-module teaching-video coverage, local media/poster files, glossary-reference
integrity, page-specific PDF references, and (when requested) the course README,
800x400 thumbnail, and both root README catalog locations.
"""

from __future__ import annotations

import argparse
import json
import re
import struct
import sys
import wave
from collections import defaultdict
from pathlib import Path

from slides_syllabus import require_slides
from urllib.parse import parse_qs, unquote, urlsplit, urlunsplit
from glossary_audit import audit_glossary


VIDEO_SUFFIXES = {".mp4", ".webm", ".mov", ".m4v"}
PDF_PAGE_LABEL = re.compile(
    r"\bpp?\.\s*(\d+(?:\s*[-\u2013]\s*\d+)?(?:\s*,\s*\d+(?:\s*[-\u2013]\s*\d+)?)*)",
    re.IGNORECASE,
)
PAGE_RANGE = r"\d+(?:\s*[-\u2013~\u301c\uff5e]\s*\d+)?(?:\s*,\s*\d+(?:\s*[-\u2013~\u301c\uff5e]\s*\d+)?)*"
LOCALIZED_PAGE_LABELS = [re.compile(pattern, re.IGNORECASE) for pattern in (
    r"第\s*(" + PAGE_RANGE + r")\s*[頁页]",
    r"(" + PAGE_RANGE + r")\s*(?:ページ|쪽)",
    r"\b(?:p[áa]gs?\.|trang|tr\.)\s*(" + PAGE_RANGE + r")",
)]


def pdf_url(url: str) -> bool:
    return unquote(urlsplit(url).path).rstrip("/").casefold().endswith((".pdf", "-pdf"))


def document_url(url: str) -> str:
    return urlunsplit(urlsplit(url)._replace(fragment=""))


def audit_pdf_references(course: dict) -> tuple[list[str], int]:
    """Check link syntax; the author still verifies each page against the PDF."""
    errors: list[str] = []
    count = 0
    known_pdf_urls = {
        document_url(str(source["url"]))
        for source in course.get("sources") or []
        if source.get("url") and (
            pdf_url(str(source["url"]))
            or pdf_url(str(source.get("path") or ""))
            or str(source.get("kind") or "").casefold() == "pdf"
        )
    }
    for module_index, module in enumerate(course.get("modules") or []):
        for slide_index, slide in enumerate(module.get("slides") or []):
            refs = list(slide.get("reference_links") or [])
            callout = slide.get("resource_callout") or {}
            if callout.get("url"):
                refs.append(dict(callout, label=callout.get("button_text") or callout.get("title") or ""))
            for ref in refs:
                url = str(ref.get("url") or "")
                if not (pdf_url(url) or document_url(url) in known_pdf_urls
                        or str(ref.get("kind") or "").casefold() == "pdf"):
                    continue
                count += 1
                label = str(ref.get("label") or "")
                location = f"M{module.get('id')}S{slide.get('id')}: PDF resource {label!r}"
                label_pages = PDF_PAGE_LABEL.search(label) or next(
                    (match for pattern in LOCALIZED_PAGE_LABELS if (match := pattern.search(label))), None)
                fragment = urlsplit(url).fragment
                opening_document = ref.get("whole_document") is True
                if opening_document and not (
                    module_index == 0 and slide_index == 0
                    and slide.get("type") in {"title", "course_overview"}
                ) and slide.get("type") != "course_complete":
                    errors.append(f"{location}: whole_document is permitted only on the course opening or closing slide")
                if slide.get("type") == "course_complete" or opening_document:
                    if fragment or label_pages:
                        errors.append(f"{location} must link to the whole document without a page fragment or page/range label")
                    continue
                page = parse_qs(fragment).get("page", [])
                if len(page) != 1 or not page[0].isascii() or not page[0].isdigit() or int(page[0]) < 1:
                    errors.append(f"{location} needs a one-based #page= anchor")
                    continue
                if not label_pages:
                    errors.append(f"{location} must display a page label and the supporting page/range")
                    continue
                ranges = label_pages[1].split(",")
                starts = []
                for item in ranges:
                    bounds = [int(value) for value in re.split(r"\s*[-\u2013~\u301c\uff5e]\s*", item.strip())]
                    starts.append(bounds[0])
                    if bounds[0] < 1 or bounds[-1] < bounds[0]:
                        errors.append(f"{location} has an invalid page range")
                if starts[0] != int(page[0]):
                    errors.append(f"{location} label and #page= anchor must start at the same PDF viewer page")
    return errors, count


def is_video(figure: dict) -> bool:
    path = str(figure.get("path") or "")
    return str(figure.get("media_type") or "").casefold() == "video" or Path(path).suffix.casefold() in VIDEO_SUFFIXES


def png_size(path: Path) -> tuple[int, int]:
    with path.open("rb") as handle:
        header = handle.read(24)
    if len(header) < 24 or header[:8] != b"\x89PNG\r\n\x1a\n" or header[12:16] != b"IHDR":
        raise ValueError("not a PNG with a readable IHDR header")
    return struct.unpack(">II", header[16:24])


def section(markdown: str, heading: str) -> str:
    marker = f"## {heading}"
    start = markdown.find(marker)
    if start < 0:
        return ""
    start += len(marker)
    end = markdown.find("\n## ", start)
    return markdown[start:] if end < 0 else markdown[start:end]


def check_course(
    course_json: Path,
    repo_root: Path | None,
    allowed_video_opt_outs: set[int],
    allow_localized_poster: bool = False,
) -> tuple[list[str], list[str]]:
    root = course_json.parent
    course = json.loads(course_json.read_text(encoding="utf-8"))
    errors: list[str] = []
    notes: list[str] = []

    try:
        require_slides(course)
    except ValueError as exc:
        return [str(exc)], notes

    glossary = course.get("term_glossary") or []
    glossary_ids = {item.get("id") for item in glossary if isinstance(item, dict) and item.get("id")}
    used_glossary: set[str] = set()

    modules = course.get("modules") or []
    if not modules:
        errors.append("course has no modules")

    teaching_video_mode = (course.get("narration") or {}).get("teaching_video_mode")
    if teaching_video_mode not in (None, "narration-synchronized", "independent-loop"):
        errors.append("narration.teaching_video_mode must be narration-synchronized or independent-loop")

    reference_errors, reference_count = audit_pdf_references(course)
    errors.extend(reference_errors)
    notes.append(f"{reference_count} PDF resource links checked for teaching-page labels and whole-document closing links")

    for module in modules:
        module_id = module.get("id")
        videos: list[tuple[dict, dict]] = []
        refs_by_term: dict[str, list[object]] = defaultdict(list)
        for slide in module.get("slides") or []:
            figure = slide.get("figure") or {}
            if figure:
                media_path = str(figure.get("path") or "")
                if not media_path:
                    errors.append(f"M{module_id}S{slide.get('id')}: figure has no path")
                elif not (root / media_path).is_file():
                    errors.append(f"M{module_id}S{slide.get('id')}: missing media {media_path}")
                if is_video(figure):
                    recorded = figure.get("playback_mode") == "recorded" or figure.get("role") == "original_video"
                    if not recorded:
                        videos.append((slide, figure))
                        if teaching_video_mode == "narration-synchronized" and figure.get("sync_to_narration") is not True:
                            errors.append(f"M{module_id}S{slide.get('id')}: course requires narration-synchronized single-pass teaching videos; enable sync_to_narration=true instead of an independent loop")
                    elif figure.get("controls") is not True:
                        errors.append(f"M{module_id}S{slide.get('id')}: recorded video needs visible playback controls")
                    poster = str(figure.get("poster") or "")
                    if not poster:
                        errors.append(f"M{module_id}S{slide.get('id')}: video has no poster")
                    elif not (root / poster).is_file():
                        errors.append(f"M{module_id}S{slide.get('id')}: missing poster {poster}")
                    if "sync_to_narration" in figure and type(figure["sync_to_narration"]) is not bool:
                        errors.append(f"M{module_id}S{slide.get('id')}: sync_to_narration must be a boolean")
                    if figure.get("sync_to_narration") is True and not (slide.get("audio") or {}).get("wav_file"):
                        errors.append(f"M{module_id}S{slide.get('id')}: synchronized video needs paired narration")
                    if figure.get("sync_to_narration") is True and figure.get("duration_seconds") is not None:
                        audio_path = root / str((slide.get("audio") or {}).get("wav_file") or "")
                        if audio_path.is_file():
                            try:
                                with wave.open(str(audio_path), "rb") as audio_file:
                                    narration_seconds = audio_file.getnframes() / audio_file.getframerate()
                                difference = abs(float(figure["duration_seconds"]) - narration_seconds)
                                if difference > 1 / 30 + .005:
                                    errors.append(f"M{module_id}S{slide.get('id')}: synchronized video duration differs from paired narration by {difference:.3f}s; retime within one frame")
                            except (OSError, ValueError, wave.Error) as error:
                                errors.append(f"M{module_id}S{slide.get('id')}: cannot verify synchronized narration duration: {error}")
                    if figure.get("role") == "original_video" and (slide.get("audio") is not None or slide.get("narration_enabled") is not False):
                        errors.append(f"M{module_id}S{slide.get('id')}: original recording requires audio=null and narration_enabled=false")
                    expected = ({"autoplay": False, "loop": False, "muted": False} if recorded else
                                {"autoplay": False, "loop": False, "muted": True}
                                if figure.get("sync_to_narration") is True
                                else {"autoplay": True, "loop": True, "muted": True})
                    for field, value in expected.items():
                        if figure.get(field) is not value:
                            errors.append(f"M{module_id}S{slide.get('id')}: teaching video must set {field}={str(value).lower()}")
                    if not str(figure.get("alt") or "").strip():
                        errors.append(f"M{module_id}S{slide.get('id')}: video has no alt text")
                    has_teaching_context = str(figure.get("caption") or "").strip() or (
                        recorded and str(slide.get("main_text") or slide.get("caption") or "").strip())
                    if not has_teaching_context:
                        errors.append(f"M{module_id}S{slide.get('id')}: video has no teaching caption")

            for term_id in slide.get("term_refs") or []:
                refs_by_term[str(term_id)].append(slide.get("id"))
                used_glossary.add(str(term_id))
                if term_id not in glossary_ids:
                    errors.append(f"M{module_id}S{slide.get('id')}: unknown glossary id {term_id!r}")

        if not videos and module_id in allowed_video_opt_outs:
            notes.append(f"M{module_id}: teaching-video requirement explicitly waived")
        elif not videos:
            errors.append(f"M{module_id}: no teaching video; obtain an explicit user opt-out before delivery")
        else:
            notes.append(f"M{module_id}: {len(videos)} teaching video(s)")

        for term_id, slide_ids in refs_by_term.items():
            if len(slide_ids) > 1:
                errors.append(f"M{module_id}: glossary term {term_id!r} is attached to multiple slides {slide_ids}")

    unused = sorted(str(term_id) for term_id in glossary_ids - used_glossary)
    if unused:
        errors.append("glossary entries never attached to a slide: " + ", ".join(unused))

    glossary_errors, glossary_evidence = audit_glossary(course, root)
    errors.extend(glossary_errors)
    notes.append(f"{len(glossary_evidence)} glossary placements checked against rendered text, scripts and reviewed media inventories")

    if repo_root is not None:
        repo_root = repo_root.resolve()
        courses_root = repo_root / "courses"
        # A language edition shares its canonical course's English catalog entry
        # and poster. Learner media and the locale README are still checked locally.
        catalog_root = root.parent.parent if root.parent.name == "locales" else root
        if catalog_root != root:
            if not allow_localized_poster and any((root / name).exists() for name in ("thumbnail.png", "poster.json")):
                errors.append("locale must reuse the canonical English poster, without a local duplicate")
            if allow_localized_poster:
                notes.append(f"retained previously prepared locale poster: {root / 'thumbnail.png'}")
            else:
                notes.append(f"shared English catalog poster: {catalog_root / 'thumbnail.png'}")
        try:
            folder = catalog_root.resolve().relative_to(courses_root).as_posix()
        except ValueError:
            errors.append(f"course folder is not beneath {courses_root}")
            folder = root.name

        local_readme = root / "README.md"
        if not local_readme.is_file():
            errors.append("course-local README.md is missing")
        elif str(course.get("course_title") or "") not in local_readme.read_text(encoding="utf-8"):
            errors.append("course-local README.md does not contain course_title")

        thumbnail = (root if allow_localized_poster else catalog_root) / "thumbnail.png"
        if not thumbnail.is_file():
            errors.append("thumbnail.png is missing")
        else:
            try:
                dimensions = png_size(thumbnail)
                if dimensions != (800, 400):
                    errors.append(f"thumbnail.png is {dimensions[0]}x{dimensions[1]}, expected 800x400")
            except Exception as exc:
                errors.append(f"thumbnail.png: {exc}")

        root_readme = repo_root / "README.md"
        if not root_readme.is_file():
            errors.append("root README.md is missing")
        else:
            markdown = root_readme.read_text(encoding="utf-8")
            layout = section(markdown, "Repository layout")
            available = section(markdown, "Available Courses")
            if catalog_root != root and course.get("localization"):
                if root.name != course.get("language"):
                    errors.append("locale folder does not match course.language")
                locale_folder = root.resolve().relative_to(courses_root).as_posix()
                if f"](courses/{locale_folder}/)" not in markdown:
                    errors.append(f"root README Translations table is missing {locale_folder}")
            if folder not in layout:
                errors.append(f"root README Repository layout is missing {folder}")
            if (f"`{folder}`" not in available
                    and not re.search(r'\]\(courses/' + re.escape(folder) + r'/(?:README\.md)?\)', available)):
                errors.append(f"root README Available Courses table is missing {folder}")

    return errors, notes


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("course_json", type=Path)
    parser.add_argument("--repo-root", type=Path)
    parser.add_argument("--allow-localized-poster", action="store_true",
                        help="Retain an already prepared locale poster when publishing existing editions; new posters remain shared English by default")
    parser.add_argument(
        "--allow-missing-module-video",
        type=int,
        action="append",
        default=[],
        metavar="N",
        help="record an explicit user opt-out for module N; repeat for multiple modules",
    )
    parser.add_argument("--fail-on-flags", action="store_true")
    args = parser.parse_args()

    course_json = args.course_json.resolve()
    errors, notes = check_course(course_json, args.repo_root, set(args.allow_missing_module_video),
                                allow_localized_poster=args.allow_localized_poster)
    for note in notes:
        print(f"OK: {note}")
    for error in errors:
        print(f"FLAG: {error}")
    print(f"\nchecked: {course_json}; flagged: {len(errors)}")
    return 1 if errors and args.fail_on_flags else 0


if __name__ == "__main__":
    sys.exit(main())
