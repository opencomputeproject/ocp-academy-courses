"""Render the policy scenarios with the Academy build's staged assets."""
import html
import json
import sys
from pathlib import Path

source = Path(sys.argv[1])
root = source.parent
course = json.loads(source.read_text())
template = (root / 'assets/player.template').read_text()
logo = (root / course['brand']['academy_logo']).read_text().split('?>')[-1]
template = template.replace('@@LOGO@@', logo).replace('@@URL@@', course['policy'])
template = template.replace('@@API@@', (root / 'scorm_api.js').read_text())
template = template.replace('@@INLINE@@', 'false')
for module in course['modules']:
    number = module['id']
    transcripts = []
    recordings = []
    for slide in module['slides']:
        audio = slide['audio']
        recordings.append((root / audio['delivery_file']).is_file())
        script = (root / audio['script_file']).read_text().strip()
        slide['transcript'] = script
        transcripts.append(f'<template data-slide="{slide["id"]}"><p>{html.escape(script)}</p></template>')
    if any(recordings) and not all(recordings):
        raise ValueError(f'Module {number} has missing recordings')
    page = template.replace('@@START@@', str(number)).replace('@@MP3@@', json.dumps(all(recordings)))
    page = page.replace('@@TRANSCRIPTS@@', '\n'.join(transcripts))
    page = page.replace('@@DATA@@', json.dumps(course, ensure_ascii=False).replace('</', r'<\/'))
    (root / f'module{number}.html').write_text(page)
