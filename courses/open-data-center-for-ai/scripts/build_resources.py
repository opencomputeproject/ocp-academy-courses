"""Readable offline learner resources and editor review entry points."""
from pathlib import Path
import argparse, json, wave, struct
from html import escape as e
SPEC_URL='https://www.opencompute.org/wp-content/uploads/2026/12/Open-Data-Center-Specification-V1.0.0-FINAL.pdf'
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('course_json',type=Path,help='Staged build/course.json; outputs stay in its directory')
args=parser.parse_args()
OUT=args.course_json.resolve().parent
RES=OUT/'resources'; RES.mkdir(exist_ok=True)
course=json.loads((OUT/'course.json').read_text())
STYLE='''*{box-sizing:border-box}body{margin:0;background:#F3F5F0;color:#5F6062;font:17px/1.6 Arial,sans-serif}main{max-width:1120px;margin:32px auto;background:white;padding:42px;border-top:10px solid #8DC63F}h1{font-size:32px;line-height:1.2;margin:0 0 12px}h2{font-size:23px;margin:32px 0 12px;color:#5F6062}h3{font-size:19px}p{margin:12px 0}a{color:#527921;text-decoration:underline}table{border-collapse:collapse;width:100%;margin:18px 0;font-size:15px}th,td{padding:12px 14px;border:1px solid #D7DBD1;text-align:left;vertical-align:top}th{background:#EAF2DD}.note{padding:16px 20px;background:#F0F5E8;border-left:6px solid #8DC63F}.grid{display:grid;grid-template-columns:1fr 1fr;gap:20px}.field{border:1px solid #ccd2c5;padding:12px;min-height:100px}.muted{font-size:14px}button{font:inherit;border:1px solid #5F6062;background:white;padding:8px 16px;border-radius:8px;color:#5F6062;cursor:pointer}textarea,input{display:block;width:100%;font:inherit;border:1px solid #c9cec4;padding:8px;color:#5F6062}textarea{min-height:80px;resize:vertical}.figure{width:100%;height:auto}nav{display:flex;gap:18px;flex-wrap:wrap;margin-bottom:20px}details{border:1px solid #d5dacd;padding:14px;margin:16px 0}summary{cursor:pointer;font-weight:700}@media(max-width:700px){main{margin:0;padding:24px 18px}.grid{grid-template-columns:1fr}table{font-size:13px}td,th{padding:8px}h1{font-size:27px}}@media print{@page{size:A4;margin:12mm}body{background:white;font-size:10pt;line-height:1.35}main{border:0;margin:0;padding:0;max-width:none}nav,button,.no-print{display:none}h1{font-size:20pt}h2{font-size:13pt;margin:14px 0 8px}.field{min-height:70px}textarea{min-height:55px}table{font-size:9pt}th,td{padding:6px}a{color:#5F6062}.print-break{break-before:page}}
'''
def page(title,body):
    body=body.replace('<table','<div class="table-scroll" tabindex="0" role="region" aria-label="Scrollable reference table"><table').replace('</table>','</table></div>')
    body='<style>.table-scroll{max-width:100%;overflow-x:auto}.table-scroll:focus-visible{outline:3px solid #6FA030}@media print{.table-scroll{overflow:visible}}</style>'+body
    return f'<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>{e(title)}</title><style>{STYLE}</style></head><body><main><nav><a href="../index.html">Course home</a><a href="{SPEC_URL}" target="_blank" rel="noopener">Published 1.0 specification</a></nav><h1>{e(title)}</h1>{body}</main><script>const printButton=document.getElementById("printWorksheet");if(printButton)printButton.addEventListener("click",()=>window.print());</script></body></html>'

ledger=[
('Heaviest single rack','8,000 lb (3,629 kg); 28 × 48 in structural basis','Design target for heaviest rack. Include handling equipment in the actual moving load.','§4.1 · p. 8'),
('Installed rack and sidecar','8,000 + 7,000 = 15,000 lb (6,804 kg); 56 × 48 in','Combined equipment case. Determine each move and its loads from the handling plan.','§4.1 · p. 8'),
('Transport clearance','12 ft (3.7 m in prose, 3,658 mm in Table 1)','§4.2 calls this a design recommendation. Table 1 lists it among minimum dimensions. Confirm application for the site.','§4.2 · p. 8 and Table 1 · p. 9'),
('Row geometry','Hot aisle 54 in, cold aisle 82 in face-to-face, rack height 100 in, rack depth 71 in','Table 1 lists row-envelope targets under a minimum-dimensions heading. Verify compatibility with the actual equipment.','Table 1 · p. 9'),
('Aisle pitch','24 ft (7.3 m), racks front-justified on cold aisle','Recommended dimension.','§4.2 · p. 8'),
('Two-busway ceiling','18 ft (5.5 m) minimum floor to beam underside, including air plenum','Four busways and additional tray tiers may need more height. Constrained sites need custom design review.','§4.2 · p. 8'),
('Row length','Modular power density, kW/ft','Apply density to usable row length and verify actual equipment demand.','§4.2 · p. 8'),
('Blended baseline','25 kW/ft (82 kW/m)','Mixed equipment planning. Air and liquid values describe cooling capabilities.','§5.1 · Table 2 · p. 9'),
('Peak IT','350 kW/ft (1,148 kW/m). Expected 2027 rack peak 125 kW/ft (410 kW/m).','The peak describes the local high-density ML condition.','§5.1 · Table 2 · p. 9'),
('Cluster baseline','12 MW minimum, 24 MW preferred','Applies at cluster scale.','§5.1 · Table 2 · p. 9'),
('Power blocks','At least four per data hall','§5.2 gives a count. Verify individual ratings, independence, redundancy and row mapping separately.','§5.2 · p. 9'),
('Blended cooling horizon','By 2028: up to 25 kW/ft liquid, 15 kW/ft air','Size the row or wall manifold for the entire row, with drops and multiple loop connections.','§§6.1–6.2 · p. 10'),
('Peak cooling split','335 liquid + 15 air = 350 kW/ft','Applies at the local peak.','§6.3 · p. 11'),
('Liquid-to-rack disconnects','Planned 1 in and 2 in quick disconnect configurations with multiple loops per rack','Keep the rack interfaces, branches and full-row manifold separate in equipment review.','§6.2 · Table 3 note 2 · p. 10'),
('Appendix concepts','Google and NVIDIA physical examples, pp. 12–20','Illustrative source figures. Review the actual design separately.','Specification note · p. 5 and Appendix · pp. 12–20'),
]
body='<p>Authority: published Revision 1.0, effective November 12, 2026. Use this ledger to locate governing text, assumptions and design evidence.</p><table><thead><tr><th>Boundary</th><th>Value</th><th>Qualification</th><th>Source</th></tr></thead><tbody>'
for row in ledger: body+='<tr>'+''.join('<td>'+e(v)+'</td>' for v in row)+'</tr>'
body+='</tbody></table><h2 id="table3">Table 3 cooling capacity</h2><p>The table uses 3 m/s based on the ASHRAE Fundamentals pipe-sizing reference identified in the specification. Capacities are in kW. Use the flow ratio for the equipment under review.</p><table><thead><tr><th>Diameter (in)</th><th>1 L/min/kW</th><th>1.5 L/min/kW</th></tr></thead><tbody>'
for row in [(1,91,61),(2,365,243),(3,820,547),(4,1459,972)]: body+='<tr>'+''.join('<td>'+str(v)+'</td>' for v in row)+'</tr>'
body+='</tbody></table><p class="note">Both designs transfer 300 kW to water. At the required flows, water warms about 14.3°C in A and 9.6°C in B. In a series loop, more flow helps keep the second cold plate inlet cooler. The temperature rises illustrate the heat balance for water. Table 3 supplies the flow ratios. Hold the 2 in bore and 3 m/s speed fixed. The path carries about 365 L/min. At 300 kW, System A requires 300 × 1 = 300 L/min. System B requires 300 × 1.5 = 450 L/min. Dividing the same flow limit by these requirements per kW gives 365 and 243 kW respectively. <a href="row_b.html#flow">Try another heat load</a>. Verify actual bore, pressure loss, fluid and temperature conditions, branches, valves, connectors, and operating margins. The specification notes availability up to 2 in for quick connects at publication. Larger table diameters describe flow paths.</p><h2 id="section7">Future directions in Section 7</h2><p>Use these informative directions for planning. Current acceptance uses the applicable provisions in Sections 4–6.</p><ul><li>Modular busway taps spanning 100–500 A and envisioned hot-swappable interfaces.</li><li>Possible medium-voltage to 800 V DC conversion and different usable row space. Density details remain open, and timing depends on coordination with the LVDC workstream.</li><li>Liquid-cooled networking and compute from 2028 onward, with storage expected to remain air-cooled.</li><li>Building controls and automated valve isolation for local loops. Protocols and operating agreements remain open.</li></ul><p>The specification targets a Q2 2027 revision for follow-up on modular power interfaces, cooling alignment, and controls. These dates describe the outlook at publication.</p>'
(RES/'requirements_ledger.html').write_text(page('Requirements ledger and capacity assumptions',body))

body="""<style>
select{display:block;margin:8px 0;background:white;border:1px solid #909782;font:inherit;color:#252659;max-width:100%;padding:8px}
.paper{display:none}.field{font-weight:600;color:#343895}.field textarea,.field select{font-weight:400;margin-top:6px}.examples{margin-top:22px}
@media print{.grid{display:block}.field{display:block;min-height:0;padding:6px 8px;margin-bottom:4px;break-inside:auto}.field select,textarea{display:none!important}.paper{display:block;white-space:pre-wrap;overflow-wrap:anywhere;font-weight:400;min-height:1.4em;color:#25252a}.field>strong{display:block;break-after:avoid}tr{break-inside:avoid}.examples{break-before:page}.note{padding:8px 10px;margin:7px 0}}
</style><p class="no-print">Use a separate record for each decision. This page keeps your entries only while it stays open. Print or save a PDF before leaving. <a href="row_b.html" target="_blank" rel="noopener">Open the Row B exercises</a> in another tab.</p>
<p class="note"><b>Open</b> means evidence is missing. <b>Verified</b> means this specific check has supporting evidence. <b>Failed</b> means the proposal missed the stated condition. A single verified check cannot approve an installation.</p>
<button id="printWorksheet">Print / save as PDF</button><div class="grid">"""
fields=[
 ('Project, equipment and date',''),
 ('Source, section and page','Open Data Center Specification · Revision 1.0 · '),
 ('Requirement, target or recommendation and measurement points',''),
 ('Measured site or equipment condition',''),
 ('Proposed arrangement and assumptions',''),
 ('Required evidence',''),
 ('Owner and required reviewers',''),
 ('Next action, due date and decision record',''),
 ('Future options to plan for separately','')]
for label,value in fields:
    body+=f'<label class="field"><strong>{e(label)}</strong><textarea aria-label="{e(label)}">{e(value)}</textarea><span class="paper"></span></label>'
body+="""
<label class="field"><strong>Current check</strong>
<select aria-label="Current check" id="decision"><option>Open</option><option>Verified</option><option>Failed</option></select><span class="paper"></span></label></div>
<script>
(function(){
  function mirror(){
    document.querySelectorAll('.field').forEach(field=>{
      field.querySelector('.paper').textContent=field.querySelector('textarea,select').value || '______________________';
    });
  }
  window.addEventListener('beforeprint',mirror);
  document.addEventListener('input',mirror);
  document.addEventListener('change',mirror);
  mirror();
})();
</script>
<div class="examples"><h2>Two decisions for Row B</h2><p>These examples show how the same project can have different outcomes for separate checks.</p>"""
for title,rows in [
 ('Overhead clearance · Open',[
 ('Authority','§4.2, p. 8. The two-busway reference is 18 ft from the floor to the beam underside including the plenum. Constrained facilities need a custom design.'),
 ('Site','The measured distance is 17 ft 6 in. The proposed two-busway arrangement is 6 in short.'),
 ('Evidence','Request a coordinated section with plenum, thermal, structural, fire protection and maintenance clearances.'),
 ('Action','The MEP lead coordinates the operator and specialists. Keep acceptance open pending a documented design review.')]),
 ('System B liquid path · Failed',[
 ('Authority','§6.2, Table 3, p. 10. For this first check, assume one 2-inch bore at 3 m/s. The ideal flow limit is about 365 L/min.'),
 ('Demand','300 kW × 1.5 L/min/kW = 450 L/min. The proposed path falls short by about 85 L/min. At this ratio the table gives 243 kW.'),
 ('Evidence','Ask the supplier for the operating point, actual bore, fluid, temperature, losses, branch balance and required margin.'),
 ('Action','The mechanical lead requests a revised path or equipment proposal. Repeat the check before closing the record.'),
 ('Future planning','Document alarm handling and isolation responsibilities separately. A future control system cannot resolve the present flow shortfall.')])]:
    body+='<h3>'+e(title)+'</h3><table><tbody>'
    for a,b in rows:body+='<tr><th>'+e(a)+'</th><td>'+e(b)+'</td></tr>'
    body+='</tbody></table>'
body+='</div>'
(RES/'compatibility_review.html').write_text(page('Compatibility review worksheet',body))
practice=Path(__file__).with_name('row_b.html.in').read_text()
(RES/'row_b.html').write_text(practice.replace('%%SPEC_URL%%', SPEC_URL) + '\n')
body='<p>Complete narration text, with conventional acronym spelling. Use the slide’s Transcript control for the same text while studying. Technical figures remain illustrative unless specifically identified as source material.</p>'
durations={}
for m in course['modules']:
    body+=f'<h2 id="module{m["id"]}">Module {m["id"]}: {e(m["title"])}</h2>'
    duration=0
    audio_complete=True
    for s in m['slides']:
        audio_path=OUT/s['audio']['wav_file']
        if audio_path.is_file():
            with wave.open(str(audio_path)) as wav: duration+=wav.getnframes()/wav.getframerate()
        else:
            audio_complete=False
        body+=f'<h3 id="m{m["id"]}s{s["id"]}">M{m["id"]}S{s["id"]} · {e(s.get("title") or s.get("next_module_title") or s["slug"])}</h3>'
        body+=''.join('<p>'+e(p)+'</p>' for p in s['transcript'].split('\n\n'))
        if s.get('figure'): body+='<p class="muted">Visual: '+e(s['figure']['alt'])+' '+e(s['figure']['caption'])+'</p>'
        refs=s.get('reference_links',[])
        if refs: body+='<p class="muted">Resources: '+ ' · '.join(f'<a href="{e(r["url"] if r["url"].startswith("http") else "../"+r["url"])}">{e(r["label"])}</a>' for r in refs)+'</p>'
    durations[str(m['id'])]=round(duration,3) if audio_complete else None
(RES/'course_transcript.html').write_text(page('Open Data Center for AI — complete transcript',body))
(OUT/'narration_durations.json').write_text(json.dumps({'modules':durations,'total':round(sum(durations.values()),3) if all(v is not None for v in durations.values()) else None},indent=2)+'\n')
print('Built Row B practice, worksheet, requirements ledger, full transcript, and measured narration durations.')

figures=[
('source_fig01_row_envelope.png','Google · typical row layout with multiple rack depths',10),
('source_fig02_filler_panel.png','Google · filler panels at containment gaps',10),
('source_fig03_google_row_2028.png','Google · example 2028+ TPU row layout',11),
('source_fig04_google_row_2026.png','Google · example 2026–2027 TPU row layout',11),
('source_fig05_google_fanwall.png','Google · fanwall cooling cross-section',12),
('source_fig06_google_inrow.png','Google · in-row cooling and building columns',12),
('source_fig07_google_two_busway.png','Google · two-busway cross-section and isometric view',13),
('source_fig08_google_four_busway.png','Google · four-busway cross-section and isometric view',14),
('source_fig09_nvidia_hac.png','NVIDIA · four-busway containment concept',15),
('source_fig10_nvidia_cross_section.png','NVIDIA · four-busway cross-section',15),
('source_fig11_nvidia_inrow.png','NVIDIA · in-row cooling cross-section',16),
('source_fig12_power_manifold.png','NVIDIA · power network module and row manifolds',16),
('source_fig13_row_manifold.png','NVIDIA · row manifolds and 4 in tap location',17),
('source_fig14_busway_connectors.png','NVIDIA · busway with row-to-row connectors',17),
('source_fig15_hall_views.png','NVIDIA · busway configuration across two containment structures / four rows',18),
]
body='<p>Explore the Google and NVIDIA reference concepts at full width. Each image opens at its native resolution. The images and figure numbers were verified against the published Revision 1.0 Appendix.</p><nav>'
body+=' · '.join(f'<a href="#figure{i}">{i}</a>' for i in range(1,16))+'</nav>'
for i,(name,label,pageno) in enumerate(figures,1):
    # Reserve each PNG's exact aspect ratio BEFORE lazy loading. Otherwise the
    # browser resolves #figure14 against collapsed images, then earlier images
    # expand and leave the learner looking at the wrong figure on first load.
    with (OUT/'figures'/name).open('rb') as image:
        header=image.read(24)
    if header[:8] != b'\x89PNG\r\n\x1a\n' or header[12:16] != b'IHDR':
        raise ValueError(f'Expected PNG dimensions in {name}')
    width,height=struct.unpack('>II',header[16:24])
    page10=pageno+2
    body+=f'<section id="figure{i}" style="scroll-margin-top:20px;display:flow-root"><h2>Figure {i} — {e(label)}</h2><a href="../figures/{name}" target="_blank" rel="noopener"><img class="figure" style="display:block" loading="lazy" width="{width}" height="{height}" src="../figures/{name}" alt="{e(label)}"></a><p class="muted">{e(label.split(" · ")[0])} / OCP source contribution. <a href="{SPEC_URL}#page={page10}" target="_blank" rel="noopener">Specification 1.0 Appendix · p. {page10}</a>.</p></section>'
(RES/'source_figures.html').write_text(page('Physical source-figure gallery',body))
