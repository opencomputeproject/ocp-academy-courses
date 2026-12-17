"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>Try it</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>Optional practice · No score</small><button type="button" data-look="{pr["time"]}">See the moment again</button></div></div></details>'''
 if x.get('placement'):
  labels=['The inspection computer is working.','The internet connection works.','The regional site has room for the report.','The rules let counts leave the factory.']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>Explore</span>What changes when the internet returns?</summary><div class="case-body">
  <p>Only the computer beside the line can check caps before packing. A separate computer has saved yesterday’s counts for the report. Pictures stay at the factory.</p>
  <fieldset><legend>Change a condition</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>Bottle checks</strong><span></span></p><p><strong>Daily report</strong><span></span></p></div>
  <div class="try-end"><small>Optional practice · No score</small><button type="button" data-reset>Restore the outage</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>Look closer</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
 return out
def with_supplements(markup,x):
 out=supplements(x)
 if out:
  marker='<div class="learner-aids'
  if marker in markup:
   a=markup.index(marker);markup=markup[:a]+out+markup[a:]
  else:
   a=markup.rindex('</div>',0,markup.rindex('</div>'));markup=markup[:a]+out+markup[a:]
 return markup
