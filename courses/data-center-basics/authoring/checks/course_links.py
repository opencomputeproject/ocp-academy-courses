"""Check English course references in the source, manifest and rendered pages."""
from collections import Counter
from html import unescape
from html.parser import HTMLParser
from pathlib import Path
from urllib.parse import unquote, urlsplit
import json, re
from xml.etree import ElementTree

import sys
source = Path(__file__).resolve().parents[2]
P = Path(sys.argv[1] if len(sys.argv) > 1 else 'build/data-center-basics').resolve()
Q = P/'authoring/qa'
Q.mkdir(parents=True, exist_ok=True)
course = json.loads((P/'course.json').read_text())
power_url = 'https://meta.github.io/fboss/docs/architecture/network_hardware_specs/#11-power-delivery-architecture'
glossary = {term['id']: term for term in course['term_glossary']}
for key in ('colocation', 'rack_unit'):
    assert glossary[key]['tooltip'].strip() and not glossary[key].get('url'), key
manifest = ElementTree.parse(P/'imsmanifest.xml')
files = {P/f.get('href') for f in manifest.findall('.//{*}file')}
files.update([P/'imsmanifest.xml', P/'course.json', source/'lms-metadata.json', source/'README.md', source/'authoring/Research.md'])
retired = re.compile(r'(?:[/#?&=]|\b)learning[-_ ]?plans?(?:[/#?&=]|$)', re.I)
for p in files:
    if p.suffix.lower() in {'.html','.txt','.md','.svg','.xml','.vtt','.js','.css','.json','.srt'}:
        text = p.read_text(encoding='utf-8-sig')
        for _ in range(3):
            text = unescape(unquote(text)).replace(r'\/','/').replace(r'\u002f','/').replace(r'\u002F','/')
        assert not retired.search(text), f'Retired destination in {p}'

def academy(url):
    return urlsplit(url).hostname == 'academy.opencompute.org'

class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.slide = None
        self.links = []
        self.reference_pills = []
    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if 'slide' in a.get('class','').split() and 'data-slide' in a:
            self.slide = int(a['data-slide'])
        url = a.get('href','')
        if tag == 'a' and 'reference-pill' in a.get('class', '').split():
            self.reference_pills.append((self.slide, url))
        if tag=='a' and academy(url):
            assert a.get('target') == '_blank' and 'noopener' in a.get('rel','').split(), url
            assert re.match(r'https://academy\.opencompute\.org/learn/courses/\d+/',url),url
            self.links.append((self.slide,url,a.get('aria-label','')))

hits = []
for m in course['modules']:
    parser = Links()
    parser.feed((P/f"module{m['id']}.html").read_text())
    if m['id'] == 2:
        power_slide = next(s for s in m['slides'] if s['id'] == 7)
        assert [r['url'] for r in power_slide['reference_links']].count(power_url) == 1
        assert parser.reference_pills.count((7, power_url)) == 1, 'M2S7 rack power link'
    refs = [(s['id'],l['url'],l['label']) for s in m['slides'] for l in s.get('reference_links',[]) if academy(l['url'])]
    assert Counter((s,u) for s,u,_ in refs)==Counter((s,u) for s,u,_ in parser.links)
    for s,u,label in refs:
        assert (s,u,label+' (opens in a new tab)') in parser.links
        hits.append(dict(slide=f"M{m['id']}S{s}",label=label,url=u))
for slide,slug in [('M3S2','95/open-rack-architecture-power-cooling-and-deployment'),('M4S23','96/introduction-to-the-open-compute-project')]:
    assert any(h['slide']==slide and h['url']==f'https://academy.opencompute.org/learn/courses/{slug}/lessons' for h in hits)
report={'slides':sum(len(m['slides']) for m in course['modules']), 'course_links':hits, 'retired_destinations':0}
(Q/'academy-links.json').write_text(json.dumps(report, indent=2, ensure_ascii=False)+'\n')
print(report['slides'],'slides,',len(hits),'Academy course links,',len({h['url'] for h in hits}),'destinations, no retired URLs')
