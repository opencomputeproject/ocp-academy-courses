"""Course-level supplements. Practice is local to the current slide and never graded."""
from html import escape
def E(v):return escape(str(v),quote=True)
def supplements(x):
 out=''
 pr=x.get('practice')
 if pr:
  choices=''.join(f'<button type="button" class="try-answer" aria-pressed="false" data-explain="{E(reason)}" data-right="{str(i==pr["answer"]).lower()}"><b>{chr(i+65)}</b><span>{E(txt)}</span></button>' for i,(txt,reason) in enumerate(pr['options']))
  out+=f'''<details class="lesson-case" data-kind="try"><summary><span>Hãy thử nó</span>{E(pr["label"])}</summary><div class="case-body"><p class="try-prompt">{E(pr["prompt"])}</p><div class="try-list">{choices}</div><p class="try-result" role="status"></p><div class="try-end"><small>Thực hành tùy chọn · Không tính điểm</small><button type="button" data-look="{pr["time"]}">Xem lại khoảnh khắc</button></div></div></details>'''
 if x.get('placement'):
  labels=['Máy tính kiểm tra đang hoạt động.','Kết nối internet hoạt động.','Trang web khu vực có chỗ cho báo cáo.','Quy định cho phép gửi số liệu ra ngoài nhà máy.']
  check=''.join(f'<label><input type="checkbox" value="{i}" {"checked" if i!=1 else ""}><span>{E(v)}</span></label>' for i,v in enumerate(labels))
  out+='''<details class="lesson-case" data-kind="line"><summary><span>Khám phá</span>Điều gì thay đổi khi có lại kết nối Internet?</summary><div class="case-body">
  <p>Chỉ máy tính cạnh dây chuyền mới có thể kiểm tra nắp chai trước khi đóng gói. Một máy tính khác đã lưu số liệu đếm được hôm qua để lập báo cáo. Hình ảnh được giữ tại nhà máy.</p>
  <fieldset><legend>Thay đổi một điều kiện</legend><div class="line-options">'''+check+'''</div></fieldset>
  <div class="line-out" role="status"><p><strong>Kiểm tra chai</strong><span></span></p><p><strong>Báo cáo hàng ngày</strong><span></span></p></div>
  <div class="try-end"><small>Thực hành tùy chọn · Không tính điểm</small><button type="button" data-reset>Khôi phục tình trạng mất điện</button></div></div></details>'''
 for h,paras in x.get('extras',[]):
  out+=f'<details class="lesson-case"><summary><span>Nhìn gần hơn</span>{E(h)}</summary><div class="case-body">'+''.join(f'<p>{E(para)}</p>' for para in paras)+'</div></details>'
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
