"""Protect append-only behavior, exact content, and untargeted metadata."""
import copy,json,tempfile,unittest
from pathlib import Path
from catalog_patch import make_plan,verify
class PatchTests(unittest.TestCase):
 def setUp(self):
  self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup);self.file=Path(self.temp.name)/'ja.json';self.catalog={'language':'ja-JP','title':'日本語のコース','short_description':'既存の翻訳','long_description_html':'<p>学習内容</p>\n<p><strong>20分</strong><br>説明</p>'};self.file.write_text(json.dumps(self.catalog));self.course={'data':{'id':90,'language':{'code':'english'},'name':'Live title','status':'published','multi_languages':[{'code':'japanese'}],'thumbnail':{'id':7}}};self.before={'data':[{'lang_code':'english','name':'Live title','description':'<p>Custom credit<img src="photo.jpg"></p>','short_description':'Live summary','source':'as_default'},{'lang_code':'french','name':'Existing French','description':'Keep me','short_description':None,'source':'manual'}]}
 def plan(self):return make_plan(90,self.course,self.before,{'ja-JP':'japanese'},[self.file])
 def after(self,plan):
  return {'data':copy.deepcopy(self.before['data'])+copy.deepcopy(plan['payload']['course_information_translations'])}
 def test_append_body_omits_default_and_preserves_preexisting_rows(self):
  p=self.plan();self.assertEqual([r['lang_code'] for r in p['payload']['course_information_translations']],['japanese']);self.assertTrue(verify(p,self.after(p),copy.deepcopy(self.course))['verified'])
  bad=self.after(p);bad['data'][0]['description']='Changed credit';self.assertFalse(verify(p,bad)['verified'])
  bad=self.after(p);bad['data'].pop(1);self.assertFalse(verify(p,bad)['verified'])
 def test_benign_html_serialization_is_accepted_but_content_and_style_changes_fail(self):
  p=self.plan();a=self.after(p);a['data'][-1]['description']=a['data'][-1]['description'].replace('<br>','<br />');r=verify(p,a);self.assertTrue(r['verified']);self.assertEqual(len(r['html_serialization_normalizations']),1)
  a['data'][-1]['description']=a['data'][-1]['description'].replace('20分','30分');self.assertFalse(verify(p,a)['verified'])
  a=self.after(p);a['data'][-1]['description']=a['data'][-1]['description'].replace('<strong>','<em>').replace('</strong>','</em>');self.assertFalse(verify(p,a)['verified'])
 def test_wrong_target_missing_values_and_default_overwrite_are_rejected(self):
  with self.assertRaises(ValueError):make_plan(91,self.course,self.before,{'ja-JP':'japanese'},[self.file])
  with self.assertRaises(ValueError):make_plan(90,self.course,self.before,{'ja-JP':'english'},[self.file])
  self.catalog['short_description']='';self.file.write_text(json.dumps(self.catalog))
  with self.assertRaises(ValueError):self.plan()
 def test_unrelated_setting_change_is_detected(self):
  p=self.plan();a=copy.deepcopy(self.course);a['data']['status']='unpublished';self.assertFalse(verify(p,self.after(p),a)['verified'])
 def test_required_regional_codes_reject_general_or_browser_codes(self):
  for locale,correct,wrong in [('es-419','spanish_latam',['spanish','es-419']),('pt-BR','portuguese-br',['portuguese','pt-br'])]:
   self.catalog['language']=locale;self.file.write_text(json.dumps(self.catalog))
   p=make_plan(90,self.course,self.before,{locale:correct},[self.file]);self.assertEqual(p['payload']['course_information_translations'][0]['lang_code'],correct)
   for code in wrong:
    with self.subTest(locale=locale,code=code),self.assertRaises(ValueError):make_plan(90,self.course,self.before,{locale:code},[self.file])
 def test_general_and_european_sources_are_not_silently_relabelled(self):
  for locale,code in [('es','spanish_latam'),('es-ES','spanish_latam'),('pt','portuguese-br'),('pt-PT','portuguese-br')]:
   self.catalog['language']=locale;self.file.write_text(json.dumps(self.catalog))
   with self.subTest(locale=locale),self.assertRaises(ValueError):make_plan(90,self.course,self.before,{locale:code},[self.file])
 def test_existing_general_rows_are_flagged_but_not_deleted_by_append_plan(self):
  for locale,regional,general in [('es-419','spanish_latam','spanish'),('pt-BR','portuguese-br','portuguese')]:
   self.catalog['language']=locale;self.file.write_text(json.dumps(self.catalog));before=copy.deepcopy(self.before);before['data'].append({'lang_code':general,'name':'Existing general copy','description':'Keep until cleanup authorized','short_description':'Existing','source':'manual'})
   p=make_plan(90,self.course,before,{locale:regional},[self.file]);self.assertEqual(p['warnings'][0]['general_lang_code'],general);self.assertEqual(p['warnings'][0]['required_lang_code'],regional)
   self.assertEqual([r['lang_code'] for r in p['payload']['course_information_translations']],[regional]);self.assertIn(general,p['before_translations']);after={'data':copy.deepcopy(before['data'])+copy.deepcopy(p['payload']['course_information_translations'])};self.assertTrue(verify(p,after)['verified'])
if __name__=='__main__':unittest.main()
