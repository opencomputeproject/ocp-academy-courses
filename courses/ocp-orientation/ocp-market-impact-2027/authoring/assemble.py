"""Assemble editable Academy course data, scripts, artwork and learner metadata."""
import json
from pathlib import Path
import re
from hashlib import sha256
from artwork import circle, path, group, building, GREEN, INDIGO, TEAL
from record import HERE, COURSE, scripts, script_sections
cut=json.loads((HERE/'Opening/cut.json').read_text())
purchase_start=cut['purchase_frame']/cut['fps']

def write_json(p,data):p.write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n')
def refs(*entries):return [{'label':a,'url':b} for a,b in entries]
def watch(video,at):return f'https://www.youtube.com/watch?v={video}&t={at}s'
OCP='https://www.opencompute.org/'
NEWS=OCP+'news/'
CAT='https://academy.opencompute.org/pages/21/ocp-data-center-technologies'
NEWSLETTER='https://mailchi.mp/opencompute/subscribe-to-ocp'
MARKET=NEWS+'idc-raises-2029-forecast-for-ocp-recognized-infrastructure-spending-by-2-7x-to-800-billion/'
VISION=NEWS+'realizing-the-ocp-open-data-center-ecosystem-vision/'
ROI=NEWS+'new-study-finds-open-compute-project-delivers-up-to-150x-roi-and-accelerates-data-center-deployment-by-15/'
PROJECTS=OCP+'projects/'
DCF=PROJECTS+'data-center-facility/'
GRID_COURSE='https://academy.opencompute.org/learn/courses/76/grid-disturbance-performance-for-hyperscale-data-centers'
GRID_SPEC=OCP+'wp-content/uploads/2026/10/OCP-Base-Spec-Interface-Specification-Between-Hyperscalers-and-Utility-Grid-for-Disturbance-Performance.pdf'
public={
 2:refs(('Meta · one cluster, many roofs',watch('lvieN3sJTUk',175)),('OCP contributions',OCP+'contributions/'),('OCP Marketplace',OCP+'marketplace/'),('What IDC measures',MARKET)),
 3:refs(('2023 opening address',watch('1STnWL8fq30',252)),('2024 IDC forecast',watch('owDFiggisBo',113)),('2025 IDC forecast',OCP+'about/ocp-adoption/'),('2026 IDC forecast',MARKET)),
 4:refs(('OCP end-user value study',ROI)),
 5:refs(('Lisa Su · Helios and Open Rack Wide',watch('3nFDQMaoNKc',703)),('Ian Buck · MGX 1.2',watch('UR7kJy7X_nQ',225))),
 6:refs(('Santosh Janardhan · regional links',watch('lvieN3sJTUk',275))),
 7:refs(('ABB and Eaton · why connections matter',watch('mLM9hox-y48',712))),
 9:refs(('George Tchaparian · 2027 priorities',watch('ceCw7zzZMWw',810)),('OCP’s 2027 vision',VISION)),
 10:refs(('All OCP projects',PROJECTS),('Data Center Facility',DCF),('Grid disturbance specification, p. 12',GRID_SPEC+'#page=12'),('Alliance partners',OCP+'about/alliance-partners/')),
 11:[],12:[]}
topic_choices=[
 ('Rack & Power','What detail would have helped before your last purchase? Look for the mailing list or next project call.','rack-and-power/'),
 ('Networking','What changed when your equipment moved into a second building? Bring one distance, reliability or operating constraint.','networking/'),
 ('Energy','Start with DCF’s Energy group for grid policy and costs. For power delivery inside the facility, visit Power Distribution.','data-center-facility/energy/'),
 ('AI Computing Continuum','How much space, cooling and support are available at your site? Bring the constraint that shapes your choices.','aicc/')]
questions = [
    'Which clearances should a supplier show us before a rack ships?',
    'If the link between two buildings goes down, what other route can carry the traffic?',
    'When voltage dips, what can the utility count on our data center to do, and how should we share the cost of any upgrades?',
    'How quickly does a factory line need an AI decision, and who can service the computer on site?'
]
projects = [
    {'label':name, 'text':note, 'url':PROJECTS+slug, 'action':'Visit '+name, 'question':question}
    for (name,note,slug),question in zip(topic_choices,questions)
]
projects[2].update(action='Visit Energy', related=refs(('Power Distribution',DCF+'power-distribution/'),('Take the grid course',GRID_COURSE)))
# The twelve public, top-level projects on the OCP Community map. The Energy
# subproject belongs to Data Center Facility. Preserve its question at closing.
for item,key in zip(projects,['rack','network','facility','ai']):
    item['featured']=key
directory=[
    ('network','Networking','networking',questions[1]),
    ('cooling','Cooling Environments','cooling-environments','How could we replace a liquid-cooled server without interrupting the rest of the rack?'),
    ('facility','Data Center Facility','data-center-facility',questions[2]),
    ('rack','Rack & Power','rack-and-power',questions[0]),
    ('server','Server','server','Which parts of a server could we keep when we upgrade its processors?'),
    ('storage','Storage','storage','What should a drive tell us before it fails?'),
    ('management','Hardware Management','hardware-management','What would a technician need to see to diagnose a rack from a thousand miles away?'),
    ('firmware','Open Platform Firmware','open-system-firmware','If a firmware update fails, how do we get the server running again?'),
    ('time','Time Appliances','time-appliances-project-tap','If two data centers record the same event, how closely should their clocks agree?'),
    ('ai','AI Computing Continuum','aicc',questions[3]),
    ('security','Security','security','How can we check that the hardware we received is the hardware we ordered?'),
    ('sustainability','Sustainability','sustainability','When does keeping a server in service have a smaller carbon footprint than replacing it?')
]
invitations=[dict(key=key,label=name,url=PROJECTS+slug+'/',question=question)
             for key,name,slug,question in directory]

def choice(prompt, items):
    return {'prompt':prompt,'options':[{'label':a,'text':b} for a,b in items]}
activities={

 2:choice('Follow the purchase', [('The buyer','A data center operator chooses equipment built to a recognized design. Buyers can use open designs outside OCP membership.'),('The supplier','The supplier receives payment for the equipment. IDC measures spending on these transactions worldwide.'),('The shared design','A drawing or specification helps teams build or choose equipment. The equipment purchase is what IDC counts.')]),
 3:{'kind':'prediction','prompt':'What was the new 2029 forecast?','pause_at':json.loads((HERE/'Scenes/slide_03.json').read_text())['prediction_pause']},
 4:choice('What would you check before delivery?', [('Room to work','Ask for the service clearances. A rack can fit the floor plan and still leave too little room to replace a tray.'),('Connections','Give the installation team the interface drawings early. Confirm which combinations have been tested.'),('Support','Agree on who owns the issue when it crosses two suppliers’ equipment. Put those contacts in the handover.')]),
 5:choice('Whose drawing is this?', [('I buy equipment','AMD’s Open Rack Wide example gives a buyer a defined rack architecture to discuss with suppliers. Ask which options they support.'),('I maintain it','NVIDIA’s MGX example brings the technician to the rear of the tray. Ask how to disconnect it, service it and restore the link.')]),
 6:choice('Inspect a network link', [('Between buildings','Distance matters. A team needs fiber routes and switching equipment to carry traffic from one roof to the next.'),('Across sites','Ask how the network brings paths together and what happens when a link fails. Listen to Meta’s regional network example.')]),
 7:choice('What would you request first?', [('Interface drawing','Compare the mechanical and electrical requirements. Next, ask which part combinations have passed a test.'),('Front-panel photo','A photo helps identify the part. Ask for the interface drawing and test results before committing to a purchase.')]),
 9:choice('Ask the factory team', [('When is the answer due?','Time the journey from camera to decision. Could the line divert the product before it passes the gate?'),('Who maintains the computer?','A local installation needs someone who can service it. The available space, cooling and support shape the choice.')]),
 10:{'kind':'project','prompt':'Which conversation would you like to join?','options':projects},
 11:{'prompt':'Pick a topic to explore','options':[
    {'label':'Open Rack','text':'Look for “Open Rack: Architecture, Power, Cooling and Deployment” in the catalog.','url':CAT,'action':'Browse Data Center Technologies'},
    {'label':'Grid performance','text':'What happens when grid voltage dips? Explore “Grid Disturbance Performance for Hyperscale Data Centers.”','url':GRID_COURSE,'action':'Open the grid course'},
    {'label':'Liquid cooling','text':'Look for “Introduction to Liquid Cooling” in the catalog.','url':CAT,'action':'Browse Data Center Technologies'}]},
 12:{'kind':'close','directory':OCP+'community/','projects':invitations,'newsletter':NEWSLETTER,'catalog':CAT}}

activities[11]['milestone'] = 'By December 2026, published courses had drawn more than 11,000 enrollments. Learners gave them an average of 4.96 out of 5 across 250 ratings.'
# Only chapter links seek the narrator. The four interactive models have their own controls.
def chapter_times(n,phrases):
    folder=HERE/'Recordings'/f'slide_{n:02}'
    times=json.loads((folder/'timing.json').read_text())
    rate=json.loads((folder/'receipt.json').read_text())['tempo_factor']
    words=''.join(times['characters']).lower()
    return [times['character_start_times_seconds'][words.index(s.lower())]/rate for s in phrases]

for n, phrases in {

    2: ['A data center operator','The operator pays','A shared design helped'],
    4: ['They can check','ask which connections','agree on who'],
    10: ['If you buy','If you connect','If economics','And if you run'],
    11: ['If the rack examples', 'If you’re curious', 'And yes, there’s']
}.items():
    for item,at in zip(activities[n]['options'],chapter_times(n,phrases)):
        item.update(listen_at=round(at-purchase_start,5) if n==2 else at,look_at=at+1.2)

for item,still in zip(activities[2]['options'],[38.52,41.1,43.35]):
    item['look_at']=round(still-purchase_start,5)
for item,at in zip(projects,chapter_times(10,['supplier’s drawing','when a cluster','count on a data','what your site needs'])):
    item['look_at']=round(at+.4,4)
for item,at in zip(activities[11]['options'],chapter_times(11,['Data Center Technologies','Hyperscale Data Centers','Liquid Cooling'])):
    item['look_at']=round(at+.2,4)
activities[3].update(reveal_at=43.2,horizon_at=52.7)
caps={
    2:'IDC measures what buyers spend on equipment built to OCP-recognized designs. Buyers can use those designs whether or not they belong to OCP.',
    3:'Compare the 2025 and 2026 studies. Both forecast worldwide spending on OCP-recognized equipment in 2029.',
    4:'Check clearances, connections and support before the rack ships. SG Strategy reported up to 15% faster deployment.',
    5:'Illustrative rack designs. Explore the components to find related products in the OCP Marketplace.',
    6:'An illustrative regional network. Try taking a link out of service to see how the traffic changes.',
    7:'A shared interface helps teams compare options. What would you ask a second supplier to show you?',
    9:'An illustrative factory inspection. Try both locations at two line speeds to see when the answer arrives.',
    10:'Choose a project to see a starting point for your first conversation. You can change your choice at any time.',
    11:'By December 2026, more than 8,300 people had registered for OCP Academy. Of 51 course series, 23 were available in multiple languages.'
}

def transcript(s):
    s=re.sub(r'\[[^\]]+\]\s*','',s)
    s=s.replace('D C F','DCF').replace('E-Pree','EPRI').replace('Current O S','Current/OS')
    for a,b in [('One hundred and forty-two','142'),('one hundred and forty-two','142'),('one hundred and forty-seven','147'),('eighty-three hundred','8,300'),('seven thousand people joined','7,000 people joined'),('Twenty-three of our fifty-one','23 of our 51'),('O C P','OCP'),('I D C','IDC'),('S G Strategy','SG Strategy'),('A M D','AMD'),('A I C C','AICC'),('A I','AI'),('M G X one point two','MGX 1.2'),('Nvidia','NVIDIA'),('A B B','ABB'),('twenty twenty-three','2023'),('twenty twenty-four','2024'),('twenty twenty-five','2025'),('twenty twenty-six','2026'),('twenty twenty-seven','2027'),('twenty twenty-eight','2028'),('twenty twenty-nine','2029'),('twenty thirty','2030')]:s=s.replace(a,b)
    return s

def make_sources():
    title_text='OCP Market Impact: What We’re Building in 2027'
    mod_title='From the Summit to your first project call'
    pages=[]
    for n,t,body in scripts():
        audio=f'audio/module1/slide_{n:02}'
        label='How big did this get?' if n<=4 else 'Three moments from the Summit floor' if n<=8 else 'Where will you take this in 2027?'
        s={'id':n,'type':'content_diagram','slug':f'slide_{n:02}','section_label':label,'title':t,'transcript':transcript(body),'audio':{'script_file':audio+'.txt','wav_file':audio+'.wav','delivery_file':audio+'.mp3'}}
        if n==1:
            s.update(type='title',subtitle='What We’re Building in 2027')
            s.pop('section_label')
        if n in (1,2):
            (COURSE/(audio+'.txt')).write_text('# pronunciation: OCP, IDC, AMD and AI are spoken as letters.\n'+body+'\n')
        if n in public:s['reference_links']=public[n]
        if n in activities:s['activity']=activities[n]
        if n in caps:
            f=f'figures/scene_{n:02}';s['figure']={'media_type':'video','path':f+'.mp4','poster':f+'.png','alt':caps[n],'caption':caps[n],'source':'custom','sync_to_narration':True,'muted':True,'autoplay':False,'loop':False}
            mp=COURSE/(f+'.mp4')
            if mp.exists():s['figure']['text_inventory']={'sha256':sha256(mp.read_bytes()).hexdigest(),'entries':json.loads((HERE/'Scenes'/f'slide_{n:02}_labels.json').read_text())}
        if n==2:s['term_refs']=['recognized']
        if n==9:s['term_refs']=['inference']
        if n==8:
            s['type']='knowledge_check'
            s['subtitle']='You’re the editor. Choose the headline that gets IDC’s forecast right.'
            s['questions']=[
               {'id':'headline','prompt':'Which headline would you run?','choices':[{'id':'forecast','text':'IDC lifts its 2029 forecast for OCP-recognized equipment to about $800 billion.','correct':True},{'id':'actual','text':'Buyers spent $800 billion on OCP-recognized equipment in 2026.','correct':False,'feedback_incorrect':'2026 is the study year. The forecast is for 2029.'},{'id':'fees','text':'OCP expects $800 billion in membership revenue.','correct':False,'feedback_incorrect':'The money changes hands between equipment buyers and sellers.'}],'feedback_correct':'Run it. The estimate changed, and the target year stayed put.','feedback_incorrect':'Check what changed, who spends the money and which year the forecast covers.'}]
        if n==12:
            s['type']='course_complete';s['thank_you_message']='Thank you for spending time with OCP Academy.';s['cert_message']='There’s a seat for you at OCP.'
        if s['type']=='content_diagram':
            s['media_focus']=True
        pages.append(s)
    course={'style':'Slides','authoring_renderer':'render_course.py','course_slug':'ocp-market-impact-2027','course_title':title_text,'course_subtitle':'A look back at the 2026 Global Summit and a place for you in the work ahead.','tagline':'Community-driven Hyperscale Innovation for All','language':'en-US','target_duration_minutes':22,'audience_level':'Introductory','spec_version_chip':'2026 Global Summit · 2027 outlook','standalone_course':True,'series_assignment':'OCP Orientation catalog','brand':{'primary_color':'#8DC63F','primary_color_dark':'#6FA030','gray':'#5F6062','course_logo':'market-impact.svg','academy_logo':'ocp_academy_white.svg'},'scorm':{'version':'1.2','organization':'multi-sco','include_home_sco':False,'include_home_page':False,'expected_sco_count':1,'home_sco_omission':{'approved':True,'user_instruction':"Approved for this course only. Omit index.html and launch Module 1 directly with the opening film."}},'narration':{'engine':'elevenlabs','model_id':'eleven_v4','voice_id':'bbGtsRRKUfYO634UxSjz','voice_name':'Leo','speed':1.18,'teaching_video_mode':'narration-synchronized','delivery':{'format':'mp3','approved':True,'bitrate_kbps':96,'sample_rate_hz':44100,'channels':1,'bitrate_mode':'CBR'}},'term_glossary':[{'id':'recognized','term':'OCP-recognized','tooltip':'In the IDC market study, equipment based on designs recognized by OCP. Buyers may participate in the market without being OCP members.','url':MARKET,'reference_label':'OCP market study'},{'id':'inference','term':'Inference','tooltip':'Using a trained AI model to produce an answer from new input, such as a camera image.','url':VISION,'reference_label':'OCP ecosystem vision'}],'modules':[{'id':1,'slug':'module1','title':mod_title,'module_badge_text':'OCP Orientation','subtitle':'Market impact, Summit stories and a first project conversation','duration_estimate':'About 22 minutes','slides':pages}],'lms_catalog':{'title':title_text,'short_description':'Explore OCP’s market impact, meet the people building open AI infrastructure and find a project to join in 2027.','overview':'See how open designs travel from the Summit stage to an equipment purchase. Follow IDC’s changing forecast, explore three decisions about AI infrastructure, and find a project where your experience belongs.','duration_basis':'estimated_learner_time','duration_minutes':22,'duration_note':'Includes the opening film, narration, interactive models, a headline challenge and project exploration. Optional external recordings and project visits are additional.','modules':[{'id':1,'duration_minutes':22,'summary':'Explore the forecast, inspect rack and network designs, and choose an OCP project, Academy topic or newsletter to follow.'}]}}
    course['motion_intro']={'modules':{'duration_ms':4000}}
    course['modules'][0]['motion_intro']={'title':pages[0]['title'],'subtitle':pages[0]['subtitle']}
    opening=COURSE/'figures/opening.mp4'
    first_take=json.loads((HERE/'Recordings/slide_01/receipt.json').read_text())
    opening_frames=round(first_take['final_seconds']*cut['fps'])+cut['answer_lead_frames']+cut['thank_you_end_frame']
    course['opening_film']={'path':'figures/opening.mp4','poster':'figures/opening.png','captions':'figures/opening.en.vtt',
         'title':'A seat at the table','transcript':transcript(script_sections()[0][2]),'duration_seconds':opening_frames/cut['fps'],
         'text_inventory':{'sha256':sha256(opening.read_bytes()).hexdigest(),'entries':json.loads((HERE/'Opening/Delivery/opening_labels.json').read_text())}}
    course['ui_labels']={'previous_slide_hint':'Previous slide (←). Press Home to replay the opening film.',
                         'next_slide_hint':'Next slide (→). Press Home to replay the opening film.',
                         'slide_counter_hint':'Use ← and → to change slides. Press Home to replay the opening film.',
                         'quiz_gate_note':'Submit your choice to continue. You can try again after the feedback.',
                         'quiz_gate_warning':'Choose a headline and submit it to continue.'}
    course['local_font_stylesheet']='assets/fonts/open-sans.css'
    course['resource_assets']=['figures/opening.mp4','figures/opening.png','figures/opening.en.vtt','figures/open-seat.png','assets/fonts/open-sans.css','assets/fonts/open-sans.ttf','assets/fonts/OFL.txt']
    write_json(COURSE/'poster.json',{'schema_version':1,'language':'en-US','badge':'OCP ORIENTATION','title_lines':['OCP MARKET IMPACT','WHAT WE’RE BUILDING','IN 2027'],'support_lines':['From the 2026 Global Summit','to your first project call'],'mark':'market-impact.svg','mark_alt':'Three connected buildings forming a community'})
    (COURSE/'market-impact.svg').write_text('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 200 200">'+circle(100,100,94,'#EDF4E9')+path('M42 134L96 79L159 118',TEAL,9)+group(building(17,92,.51)+building(66,35,.56)+building(119,82,.47))+circle(99,145,13,GREEN,INDIGO,3)+'</svg>')
    course['authoring_toolchain']='authoring/toolchain'
    write_json(COURSE/'course.json',course)
if __name__=='__main__':make_sources()
