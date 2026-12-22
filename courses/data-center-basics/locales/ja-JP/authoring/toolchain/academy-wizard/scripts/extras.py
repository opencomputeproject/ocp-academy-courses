"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>試してみてください</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>任意練習・得点なし</small><button type="button" data-look="{pr["time"]}">その瞬間をもう一度見てください</button></div></div></details>'''
 if x.get('placement'):
  labels=['検査用コンピューターは稼働しています。','インターネット接続は機能します。','地域サイトにはレポートの余地があります。','規則により集計結果を工場外に送信できる。']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>探検する</span>インターネット接続が復旧すると何が変わりますか？</summary><div class="case-body">
  <p>梱包前にキャップを検査できるのは、製造ラインの横にあるコンピューターだけです。別のコンピューターには報告用に昨日の集計結果が保存されています。画像は工場内に残します。</p>
  <fieldset><legend>条件を変更する</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>ボトルチェック</strong><span></span></p><p><strong>日報</strong><span></span></p></div>
  <div class="try-end"><small>任意練習・得点なし</small><button type="button" data-reset>停止を復旧する</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>もっと近くで見てください</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
