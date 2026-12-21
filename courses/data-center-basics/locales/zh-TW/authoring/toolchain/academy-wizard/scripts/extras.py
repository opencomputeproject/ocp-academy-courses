"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>嘗試一下</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>可選練習 · 無分數</small><button type="button" data-look="{pr["time"]}">再次看到那一刻</button></div></div></details>'''
 if x.get('placement'):
  labels=['檢測電腦正在工作。','網路連線正常。','區域站點有空間用於報告。','規定允許將統計資料傳送到廠外。']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>探索</span>網路連線恢復後會有什麼變化？</summary><div class="case-body">
  <p>只有生產線旁的電腦能在包裝前檢查瓶蓋。另一台電腦儲存了昨天的統計資料，供製作報表使用。影像留在廠內。</p>
  <fieldset><legend>更改條件</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>瓶子檢查</strong><span></span></p><p><strong>日報</strong><span></span></p></div>
  <div class="try-end"><small>可選練習 · 無分數</small><button type="button" data-reset>恢復停電</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>仔細看看</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
