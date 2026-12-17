"""Apply course-specific interactions to the maintained Academy player."""
import argparse, base64, html, json, os, sys
from pathlib import Path
ROOT=Path(__file__).resolve().parent
AUTHOR=ROOT/'assets/player'
SKILL=Path(os.getenv('ACADEMY_WIZARD_SKILL_DIR',Path.home()/'.codex/skills/academy-wizard'))
sys.path.insert(0,str(SKILL/'scripts'))
import render_module as academy
e=html.escape

def activity(s):
    a=s['activity'];n=s['id']
    if n==3:
        body='''<div class="guess-controls"><label for="forecastGuess">Estimated annual spending</label><output id="forecastValue" for="forecastGuess">$500B</output><input id="forecastGuess" aria-valuetext="500 billion dollars" type="range" min="300" max="1000" step="25" value="500"><div class="buttons"><button type="button" data-reveal="guess">Check my estimate</button><button type="button" data-reveal="skip">Skip the guess</button></div></div><p class="prediction-result" aria-live="polite" tabindex="-1" hidden></p><details class="market-extra extra-forecast"><summary>One year further</summary><p>For 2030, IDC projects $892 billion. That would be about 51% of spending in the infrastructure categories it measures.</p></details>'''
    else:
        buttons=''.join(f'<button type="button" aria-pressed="false" data-option="{i}">{e(v["label"])}</button>' for i,v in enumerate(a['options']))
        hint='<p class="market-seek-hint">Choose an option to jump to that moment in the video.</p>' if 'listen_at' in a['options'][0] else ''
        if n==10:
            hint='<p class="market-seek-hint">Pick a project to see its story and save a question for your first call.</p>'
        body=f'{hint}<div class="market-options">{buttons}</div><div class="activity-result" aria-live="polite" hidden><p></p><a target="_blank" rel="noopener" hidden></a></div>'
    if n==11:
        body+=f'<details class="market-extra"><summary>More Academy milestones</summary><p>{e(a["milestone"])}</p></details>'
    return f'<section class="market-activity" data-activity="{n}" aria-labelledby="activity{n}"><h3 id="activity{n}">{e(a["prompt"])}</h3>{body}</section>'

def diagram(slide,course,module):
    n=slide['id'];fig=slide['figure']
    media=' data-video-slide="true"' if fig.get('media_type')=='video' else ''
    focus=' slide--media-focus' if slide.get('media_focus') else ''
    active=' active' if n==1 else ''
    return f'''<div class="slide market-slide{focus}{active}" data-slide="{n}"{media}><div class="slide-content"><span class="section-label">{e(slide["section_label"])}</span><h2 class="slide-title">{e(slide["title"])}</h2><div class="market-layout">{academy._figure_html(fig,course)}{activity(slide)}</div>{academy._learner_aids_html(slide,course)}</div></div>'''
def closing(slide,course,module):
    a=slide['activity'];default=academy.render_course_complete(slide,course,module)
    featured,*others=a['projects']
    def row(items):
        tiles=''.join(f'<button type="button" class="project-tile" aria-controls="invitation-detail" data-project="{e(i["key"])}"><span>{e(i["label"])}</span></button>' for i in items)
        return f'<div class="project-row">{tiles}</div>'
    # The shared survey text and destination come from the maintained Academy player.
    survey = default[default.index('<div class="survey-cta'):default.rindex('</div>')]
    survey = survey[:survey.rindex('</div>')]
    return f'''<div class="slide slide--mobile-scroll invitation" data-slide="12">
      <div class="slide-content">
        <span class="section-label">Course complete</span>
        <h2 class="slide-title">{e(slide['cert_message'])}</h2>
        <div class="invitation-main">
          <img src="figures/open-seat.png" alt="The open green chair at the project table from the start of the course.">
          <section id="invitation-detail" class="invitation-topic" aria-label="Your next project call">
            <div aria-live="polite" aria-atomic="true">
              <h3 id="project-heading">{e(featured['label'])}</h3>
              <p id="project-question">{e(featured['question'])}</p>
            </div>
            <div class="invitation-actions">
              <a class="course-action" id="project-link" href="{e(featured['url'])}" target="_blank" rel="noopener">Explore this project</a>
            </div>
          </section>
        </div>
        <div class="project-picker" role="group" aria-labelledby="pick-a-project">
          <p id="pick-a-project">Choose another project to see its opening question.</p>
          {row(others[:6])}{row(others[6:])}
        </div>
        <nav class="follow-actions" aria-label="Stay connected">
          <a href="{e(a['newsletter'])}" target="_blank" rel="noopener">Subscribe to the OCP newsletter</a>
          <a href="{e(a['catalog'])}" target="_blank" rel="noopener">Browse Data Center Technologies</a>
        </nav>
        {survey}
      </div>
    </div>'''

def install_prelude(player,config,anchor):
    source=AUTHOR/'Opening'
    film=config['opening_film']
    minutes,seconds=divmod(int(film['duration_seconds']+.5),60)
    local=base64.b64encode((ROOT/film['captions']).read_bytes()).decode()
    opening=f'''<section id="opening" aria-label="Opening film">
      <video id="openingFilm" aria-label="{e(film['title'])}" data-source="{e(film['path'])}" poster="{e(film['poster'])}" playsinline preload="none">
        <track kind="captions" srclang="en" label="English" data-source="{e(film['captions'])}" data-local="data:text/vtt;base64,{local}">
      </video>
      <button id="openingStart" type="button" hidden><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M5 3L21 12 5 21Z"/></svg>Play opening film · {minutes}:{seconds:02d}</button>
      <button id="openingContinue" type="button">Continue to course</button>
      <p id="openingError" role="alert" hidden>We couldn’t play the opening film. You can still continue to the course.</p>
    </section>'''
    timer=academy.motion_intro_script()
    assert player.count(timer)==1 and player.count('<body class="has-motion-intro">')==1
    player=player.replace(timer,'').replace('<body class="has-motion-intro">','<body class="has-motion-intro showing-opening">'+opening)
    replay=f'''<button id="replayOpening" type="button" aria-keyshortcuts="Home" aria-controls="opening" title="Replay opening film · {minutes}:{seconds:02d} (Home)">
      <svg aria-hidden="true" viewBox="0 0 24 24" width="19" height="19" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round" stroke-linejoin="round">
        <path d="M3.5 4v5h5M4 8.5a8.6 8.6 0 1 1-.2 6.5"/><path fill="currentColor" stroke="none" d="M10 8.2v7.6l6-3.8z"/>
      </svg>Replay opening film</button>'''
    badge='<div class="module-badge-text">'
    assert player.count(badge)==1
    end=player.index('</div>',player.index(badge))+len('</div>')
    player=player[:end]+'\n  '+replay+player[end:]
    # The opening is outside the numbered deck. The course handles Home
    # before the default keyboard guard so it also works from project tiles.
    home="case 'Home': e.preventDefault(); goToSlide(1, 'backward'); break;"
    assert player.count(home)==1
    player=player.replace(home,'')
    player=player.replace('#narrationModeBtn,#transcriptBtn,[data-video-player]', '#narrationModeBtn,#transcriptBtn,#replayOpening,[data-video-player]')
    code=(source/'prelude.js').read_text().replace('ACADEMY_INTRO_TIMER',timer.split('<script>')[1].split('</script>')[0])
    assert player.count('prevBtn.disabled = currentSlide === 1;')==1
    assert player.count("goToSlide(currentSlide - 1, 'backward');")==1
    player=player.replace('prevBtn.disabled = currentSlide === 1;', 'allowReplay();')
    player=player.replace("goToSlide(currentSlide - 1, 'backward');", "if (currentSlide===1) showOpening(true); else goToSlide(currentSlide - 1, 'backward');")
    return player.replace(anchor,code)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('course_json',type=Path);ap.add_argument('--all',action='store_true');ap.add_argument('--module',type=int,default=1)
    args=ap.parse_args();data=json.loads(args.course_json.read_text())
    academy.RENDERERS['content_diagram']=diagram
    academy.RENDERERS['course_complete']=closing
    player=academy.render_module(data,0)
    content={s['id']:s['activity'] for s in data['modules'][0]['slides'] if 'activity'in s}
    script=(AUTHOR/'activities.js').read_text().replace('MARKET_ACTIVITY_DATA',json.dumps(content,ensure_ascii=False).replace('</','<\\/'))
    script+='\n'+(AUTHOR/'labs.js').read_text()
    styles=(AUTHOR/'activities.css').read_text()+'\n'+(AUTHOR/'labs.css').read_text()
    still='const visualTime = !motionEnabled() ? video.duration - 1 / 24'
    if player.count(still)!=1:raise RuntimeError('Academy reduced-motion alignment changed')
    player=player.replace(still,'const visualTime = !motionEnabled() ? marketStillTime(video)')
    anchor='  syncSlideVideos(currentSlide, true);\n  updateControls();\n  loadSlideAudio(currentSlide);'
    if player.count(anchor)!=1:raise RuntimeError('Academy player initialization changed')
    player=player.replace(anchor,script+'\n'+anchor).replace('</head>','<style>'+styles+'</style>\n</head>')
    player=install_prelude(player,data,anchor)
    player=player.replace('</head>','<style>'+(AUTHOR/'Opening/prelude.css').read_text()+'</style>\n</head>')
    (ROOT/'module1.html').write_text(player)
if __name__=='__main__':main()
