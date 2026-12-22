"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>尝试一下</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>可选练习 · 无分数</small><button type="button" data-look="{pr["time"]}">再次看到那一刻</button></div></div></details>'''
 if x.get('placement'):
  labels=['检测计算机正在工作。','互联网连接正常。','区域站点有空间用于报告。','规定允许将统计数据发往厂外。']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>探索</span>网络连接恢复后会有什么变化？</summary><div class="case-body">
  <p>只有生产线旁的计算机能在包装前检查瓶盖。另一台计算机保存了昨天的统计数据，用于生成报告。图像保留在厂内。</p>
  <fieldset><legend>更改条件</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>瓶子检查</strong><span></span></p><p><strong>日报</strong><span></span></p></div>
  <div class="try-end"><small>可选练习 · 无分数</small><button type="button" data-reset>恢复停电</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>仔细看看</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
