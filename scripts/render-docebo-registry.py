#!/usr/bin/env python3
"""Validate the Docebo registry and render its GitHub reference pages."""

import argparse
from collections import Counter
import json
from pathlib import Path, PurePosixPath
from urllib.parse import urlsplit


ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "docs/lms-catalog"
CATEGORIES = "docebo-course-categories"
CATALOGS = "docebo-catalogs"
GENERATED = "<!-- Generated with scripts/render-docebo-registry.py. -->"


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


def validate_memberships(ids, targets, label):
    if len(ids) != len(set(ids)) or any(ident not in targets for ident in ids):
        raise ValueError(f"Invalid {label}")
    return ids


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


def academy_link(label, url, tenant):
    expected = urlsplit(tenant)
    actual = urlsplit(url)
    if actual.scheme != "https" or actual.netloc != expected.netloc or not actual.path.startswith("/"):
        raise ValueError(f"Invalid OCP Academy link for {label}")
    return f"[{label}]({url})"


def render_categories(registry):
    categories = records_by_id(registry["categories"])
    courses = records_by_id(registry["courses"])
    if sum(row["parent_id"] is None for row in categories.values()) != 1:
        raise ValueError("The category tree must have one root")
    tenant = registry["tenant"].rstrip("/")
    paths = {ident: category_path(ident, categories) for ident in categories}
    links = {
        ident: academy_link(paths[ident], row["url"], tenant)
        for ident, row in categories.items()
    }
    counts = Counter(row["category_id"] for row in courses.values())
    course_rows = []
    for ident, row in courses.items():
        category_id = row["category_id"]
        if category_id not in categories:
            raise ValueError(f"Course {ident} refers to an unknown category")
        course_rows.append((
            f"[{ident}]({tenant}/course/edit/{ident})",
            row["title"], links[category_id], source_link(row),
        ))

    technical = academy_link("Data Center Technical Learning", categories[1]["url"], tenant)
    orientation = academy_link("OCP Community Orientation", categories[3]["url"], tenant)
    return "\n\n".join([
        "# Docebo course categories",
        GENERATED,
        f"Verified against OCP Academy on {registry['audit_date']}. The snapshot covers "
        f"{len(courses)} courses, each assigned to one category, across "
        f"{len(counts)} assigned categories. [See catalog memberships](docebo-catalogs.md).",
        f"The Academy homepage links to {technical}. Its Categories selector starts at All. "
        "Selecting DC Technologies shows the courses in that branch and its subcategories "
        "that are available in the catalog. The counts below show direct assignments. "
        "The All link opens the unfiltered technical catalog.",
        f"The OCP Orientation category link opens {orientation}. That page has a search "
        "box and no category selector. Sign in to OCP Academy if prompted.",
        "## Category hierarchy",
        table(("Category ID", "Parent ID", "Path", "Direct courses"), (
            (ident, categories[ident]["parent_id"] or "—", links[ident], counts[ident])
            for ident in sorted(paths, key=paths.get)
        )),
        "## Course assignments",
        table(("Course ID", "Docebo course", "Assigned category", "GitHub source"), course_rows),
        "Update the [category JSON](docebo-course-categories.json) after verifying changes "
        "in Docebo. Run `python3 scripts/render-docebo-registry.py` to regenerate both pages.",
    ]) + "\n"


def render_catalogs(registry, course_registry):
    tenant = course_registry["tenant"].rstrip("/")
    catalogs = records_by_id(registry["catalogs"])
    courses = records_by_id(course_registry["courses"])
    memberships = records_by_id(registry["course_catalog_ids"])
    plans = records_by_id(registry["learning_plans"])
    channels = records_by_id(registry.get("channels", {}))
    if memberships.keys() != courses.keys():
        raise ValueError("Record memberships for every course ID. Use an empty list when none apply.")
    links = {
        ident: academy_link(row["title"], row["url"], tenant)
        for ident, row in catalogs.items()
    }
    course_links = {ident: f"[{ident}]({tenant}/course/edit/{ident})" for ident in courses}
    language_ids = {ident for ident, row in catalogs.items() if row.get("locale")}
    course_counts, plan_counts = Counter(), Counter()
    course_rows, plan_rows = [], []
    for ident, row in courses.items():
        ids = validate_memberships(memberships[ident], catalogs, f"catalog membership for course {ident}")
        course_counts.update(ids)
        general = [links[catalog_id] for catalog_id in sorted(ids) if catalog_id not in language_ids]
        course_rows.append((
            course_links[ident],
            row["title"], ", ".join(general) or "None",
        ))
    for ident, row in plans.items():
        ids = validate_memberships(row["catalog_ids"], catalogs, f"catalog membership for learning plan {ident}")
        plan_counts.update(ids)
        plan_rows.append((ident, row["title"], ", ".join(links[catalog_id] for catalog_id in sorted(ids)) or "None"))

    channel_sections = [
        "## Learner pages that use channels",
        "Channel placements are counted separately from direct catalog memberships.",
    ]
    for ident, row in channels.items():
        ids = validate_memberships(row["course_ids"], courses, f"course membership for channel {ident}")
        page = academy_link(row["page"]["title"], row["page"]["url"], tenant)
        channel = academy_link(row["title"], row["url"], tenant)
        channel_rows = ((course_links[course_id], courses[course_id]["title"]) for course_id in ids)
        channel_sections.extend((
            f"The {page} page displays **{len(ids)} courses** from {channel} (channel {ident}).",
            table(("Course ID", "Docebo course"), channel_rows),
        ))

    language_count = sum(course_counts[ident] for ident in language_ids)
    general_count = sum(course_counts.values()) - language_count
    return "\n\n".join([
        "# Docebo catalog memberships",
        GENERATED,
        f"Verified against OCP Academy on {registry['audit_date']}. "
        f"There are {len(catalogs)} catalogs with {general_count} direct course memberships "
        f"in general catalogs and {language_count} in language catalogs. A course can appear "
        "in multiple catalogs. [See the separate course category assignments](docebo-course-categories.md).",
        "## General catalogs",
        table(("Catalog ID", "OCP Academy catalog", "Direct courses", "Learning plans"), (
            (ident, links[ident], course_counts[ident], plan_counts[ident])
            for ident in catalogs if ident not in language_ids
        )),
        *(channel_sections if channels else []),
        "## Direct course memberships in general catalogs",
        "A course with no direct membership can still appear in a catalog through a learning plan. "
        "Catalog links may require an OCP Academy sign-in.",
        table(("Course ID", "Docebo course", "General catalog memberships"), course_rows),
        "## Learning plans assigned to catalogs",
        table(("Plan ID", "Docebo learning plan", "Catalog memberships"), plan_rows),
        "## Language catalogs",
        "A course with a published translation should appear in the matching language catalog. "
        "Use the [repository translation index](../../README.md#translations) for the available "
        "source editions and [OCP Academy Translated Learning]"
        "(https://academy.opencompute.org/pages/25/ocp-academy-translated-learning) for the learner view. "
        "The JSON retains the observed Docebo memberships, which can be checked separately from source availability.",
        table(("Catalog ID", "Language catalog", "Locale", "Direct courses"), (
            (ident, links[ident], catalogs[ident]["locale"], course_counts[ident])
            for ident in sorted(language_ids)
        )),
        "Update the [catalog JSON](docebo-catalogs.json) after verifying changes in "
        "Docebo. Run `python3 scripts/render-docebo-registry.py` to regenerate both pages.",
    ]) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Check the existing pages without writing them.")
    args = parser.parse_args()
    try:
        category_registry = json.loads((DOCS / f"{CATEGORIES}.json").read_text(encoding="utf-8"))
        catalog_registry = json.loads((DOCS / f"{CATALOGS}.json").read_text(encoding="utf-8"))
        if any(data["schema_version"] != 1 for data in (category_registry, catalog_registry)):
            raise ValueError("Unsupported registry schema version")
        pages = {
            DOCS / f"{CATEGORIES}.md": render_categories(category_registry),
            DOCS / f"{CATALOGS}.md": render_catalogs(catalog_registry, category_registry),
        }
        if args.check:
            for page, text in pages.items():
                if page.read_text(encoding="utf-8") != text:
                    raise ValueError(f"{page} is stale. Regenerate it with {Path(__file__).name}.")
            print("Docebo mappings and both generated pages are valid.")
        else:
            for page, text in pages.items():
                page.write_text(text, encoding="utf-8")
                print(f"Rendered {page.relative_to(ROOT)}")
    except (OSError, ValueError, KeyError, TypeError) as error:
        parser.exit(1, f"Docebo registry error: {error}\n")


if __name__ == "__main__":
    main()
