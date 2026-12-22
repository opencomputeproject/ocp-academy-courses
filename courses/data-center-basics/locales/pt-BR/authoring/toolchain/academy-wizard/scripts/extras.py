"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>Experimente</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>Prática opcional · Sem pontuação</small><button type="button" data-look="{pr["time"]}">Veja o momento novamente</button></div></div></details>'''
 if x.get('placement'):
  labels=['O computador de inspeção está funcionando.','A conexão com a internet funciona.','O site regional tem espaço para o relatório.','As regras permitem enviar as contagens para fora da fábrica.']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>Explorar</span>O que muda quando a conexão com a internet é restabelecida?</summary><div class="case-body">
  <p>Só o computador ao lado da linha pode verificar as tampas antes da embalagem. Outro computador guardou as contagens de ontem para o relatório. As imagens ficam na fábrica.</p>
  <fieldset><legend>Alterar uma condição</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>Verificações de garrafas</strong><span></span></p><p><strong>Relatório diário</strong><span></span></p></div>
  <div class="try-end"><small>Prática opcional · Sem pontuação</small><button type="button" data-reset>Restaurar a interrupção</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>Olhe mais de perto</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
