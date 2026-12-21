"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>사용해 보세요</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>선택 연습 · 점수 없음</small><button type="button" data-look="{pr["time"]}">그 순간을 다시 보세요</button></div></div></details>'''
 if x.get('placement'):
  labels=['검사 컴퓨터가 작동 중입니다.','인터넷 연결이 작동합니다.','지역 사이트에는 보고서를 위한 공간이 있습니다.','규정상 집계 결과를 공장 밖으로 전송할 수 있습니다.']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>탐색</span>인터넷 연결이 복구되면 무엇이 달라질까요?</summary><div class="case-body">
  <p>포장 전에 병뚜껑을 검사할 수 있는 장비는 생산 라인 옆의 컴퓨터뿐입니다. 다른 컴퓨터에는 보고서용으로 어제의 집계가 저장되어 있습니다. 이미지는 공장 안에 보관합니다.</p>
  <fieldset><legend>조건 변경</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>병 검사</strong><span></span></p><p><strong>일일 보고서</strong><span></span></p></div>
  <div class="try-end"><small>선택 연습 · 점수 없음</small><button type="button" data-reset>중단을 복원하십시오.</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>자세히 보세요</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
