"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>Pruébalo</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>Práctica opcional · Sin puntuación</small><button type="button" data-look="{pr["time"]}">Ver el momento de nuevo</button></div></div></details>'''
 if x.get('placement'):
  labels=['La computadora de inspección está funcionando.','La conexión a internet funciona.','El sitio regional tiene espacio para el informe.','Las normas permiten enviar los recuentos fuera de la fábrica.']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>Explorar</span>¿Qué cambia al restablecer la conexión a internet?</summary><div class="case-body">
  <p>Solo la computadora junto a la línea puede revisar las tapas antes de empacar las botellas. Otra computadora guardó los recuentos de ayer para el informe. Las imágenes se quedan en la fábrica.</p>
  <fieldset><legend>cambiar una condición</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>controles de botella</strong><span></span></p><p><strong>Informe diario</strong><span></span></p></div>
  <div class="try-end"><small>Práctica opcional · Sin puntuación</small><button type="button" data-reset>Restaurar la interrupción</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>Mira más de cerca</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
