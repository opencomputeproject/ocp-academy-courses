#!/usr/bin/env python3
"""Validate the Docebo registry and render its GitHub reference page."""

import argparse
from collections import Counter
import json
from pathlib import Path, PurePosixPath


ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "docs/lms-catalog"
REGISTRY = DOCS / "docebo-registry.json"
PAGE = DOCS / "docebo-registry.md"


def table(headers, rows):
    lines = [
        "| " + " | ".join(headers) + " |",
        "| " + " | ".join("---" for _ in headers) + " |",
    ]
    for row in rows:
        cells = [str(value).replace("|", r"\|") for value in row]
        lines.append("| " + " | ".join(cells) + " |")
    return "\n".join(lines)


def records_by_id(records):
    result = {}
    for key, row in records.items():
        ident = int(key)
        if ident < 1 or str(ident) != key:
            raise ValueError(f"Invalid record ID {key}")
        result[ident] = row
    return dict(sorted(result.items()))


def category_path(category_id, categories):
    parts = []
    seen = set()
    while category_id is not None:
        if category_id in seen or category_id not in categories:
            raise ValueError(f"Invalid category ancestry at ID {category_id}")
        seen.add(category_id)
        category = categories[category_id]
        parts.append(category["name"])
        category_id = category["parent_id"]
    return " › ".join(reversed(parts))


def validate_memberships(row, catalogs):
    ids = row["catalog_ids"]
    if len(ids) != len(set(ids)) or any(ident not in catalogs for ident in ids):
        raise ValueError(f"Invalid catalog assignment for {row['title']}")
    return sorted(ids)


def source_link(row):
    source = row.get("source_path") or row.get("related_source_path")
    if not source:
        return "No matching source"
    path = PurePosixPath(source)
    if not path.parts or path.parts[0] != "courses" or ".." in path.parts:
        raise ValueError(f"Invalid course source path {source}")
    if not (ROOT / path / "course.json").is_file():
        raise ValueError(f"Missing course source {source}/course.json")
    link = f"[{path.name}](../../{path}/course.json)"
    if row.get("related_source_path"):
        link += f", module {row['related_module_id']}"
    return link


def render(registry):
    if registry["schema_version"] != 1:
        raise ValueError("Unsupported registry schema version")
    categories = records_by_id(registry["categories"])
    catalogs = records_by_id(registry["catalogs"])
    courses = records_by_id(registry["courses"])
    plans = records_by_id(registry["learning_plans"])
    if sum(row["parent_id"] is None for row in categories.values()) != 1:
        raise ValueError("The category tree must have one root")
    paths = {ident: category_path(ident, categories) for ident in categories}
    assigned_categories = Counter(row["category_id"] for row in courses.values())
    course_counts, plan_counts = Counter(), Counter()
    course_rows, plan_rows = [], []
    tenant = registry["tenant"].rstrip("/")

    for ident, row in courses.items():
        category_id = row["category_id"]
        if category_id not in categories:
            raise ValueError(f"Course {ident} refers to an unknown category")
        ids = validate_memberships(row, catalogs)
        course_counts.update(ids)
        course_rows.append((
            f"[{ident}]({tenant}/course/edit/{ident})",
            row["title"], paths[category_id], ", ".join(map(str, ids)) or "None",
            source_link(row),
        ))

    for ident, row in plans.items():
        ids = validate_memberships(row, catalogs)
        plan_counts.update(ids)
        plan_rows.append((ident, row["title"], ", ".join(map(str, ids)) or "None"))

    return "\n\n".join([
        "# Docebo category and catalog registry",
        "<!-- Generated from docebo-registry.json with scripts/render-docebo-registry.py. -->",
        f"Verified against OCP Academy on {registry['audit_date']}. The snapshot covers "
        f"{len(courses)} courses, {len(assigned_categories)} assigned categories, "
        f"{len(catalogs)} catalogs, and {sum(course_counts.values())} direct course-to-catalog assignments. "
        f"The archived-course endpoint returned {registry['archived_course_count']} records.",
        "Docebo gives a course one category in the category tree and can assign it "
        "directly to multiple catalogs. Category IDs and catalog IDs have separate namespaces. "
        "A course without direct catalog membership can still appear through a learning plan.",
        "Update the [JSON registry](docebo-registry.json) after verifying a change in Docebo. "
        "Regenerate this page with `python3 scripts/render-docebo-registry.py` and use "
        "`--check` to verify it. See the [LMS catalog index](README.md) for learner-facing course descriptions.",
        "## Category hierarchy",
        table(("Category ID", "Parent ID", "Path", "Direct courses"), (
            (ident, row["parent_id"] or "—", paths[ident], assigned_categories[ident])
            for ident, row in categories.items()
        )),
        "## Catalogs",
        table(("Catalog ID", "Docebo catalog", "Code", "Direct courses", "Learning plans"), (
            (ident, row["title"], row["code"] or "—", course_counts[ident], plan_counts[ident])
            for ident, row in catalogs.items()
        )),
        "## Course assignments",
        table(("Course ID", "Docebo course", "Category path", "Direct catalog IDs", "GitHub source"), course_rows),
        "## Learning plans assigned to catalogs",
        table(("Plan ID", "Docebo learning plan", "Catalog IDs"), plan_rows),
        "## Verification",
        "Course and category reads use the Docebo Course API. Catalog lists and "
        "membership reads use the Catalog Management API. The category tree includes "
        "the branches used by the audited courses. The learning plan list covers "
        "direct assignments to the audited catalogs.",
    ]) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Check the existing page without writing it.")
    args = parser.parse_args()
    try:
        text = render(json.loads(REGISTRY.read_text(encoding="utf-8")))
        if args.check:
            if PAGE.read_text(encoding="utf-8") != text:
                parser.exit(1, f"{PAGE} is stale. Regenerate it with {Path(__file__).name}.\n")
            print("Docebo registry and generated page are valid.")
        else:
            PAGE.write_text(text, encoding="utf-8")
            print(f"Rendered {PAGE.relative_to(ROOT)}")
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.exit(1, f"Docebo registry error: {error}\n")


if __name__ == "__main__":
    main()
