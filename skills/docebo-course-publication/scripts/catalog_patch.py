#!/usr/bin/env python3
"""Plan/verify a Docebo append-mode PATCH using existing LMS catalog files.
No HTTP calls, credentials, text generation, or LMS mutations occur in this helper.
"""
import argparse,copy,hashlib,json
from html.parser import HTMLParser
from pathlib import Path
FIELDS=('name','short_description','description')
REGIONAL_CODES={'es-419':'spanish_latam','pt-BR':'portuguese-br'}
GENERAL_CODES={'es-419':'spanish','pt-BR':'portuguese'}
NONREGIONAL_LOCALES={'es','es-ES','pt','pt-PT'}

class HtmlEvents(HTMLParser):
 VOID={'area','base','br','col','embed','hr','img','input','link','meta','param','source','track','wbr'}
 def __init__(self):super().__init__(convert_charrefs=True);self.events=[]
 def handle_starttag(self,tag,attrs):self.events.append(('start',tag,tuple(sorted(attrs))))
 def handle_endtag(self,tag):
  if tag not in self.VOID:self.events.append(('end',tag))
 def handle_startendtag(self,tag,attrs):self.handle_starttag(tag,attrs);self.handle_endtag(tag)
 def handle_data(self,data):
  if data.strip():self.events.append(('text',data))
def same_html(a,b):
 if not isinstance(a,str) or not isinstance(b,str):return False
 x=HtmlEvents();y=HtmlEvents();x.feed(a);y.feed(b);return x.events==y.events

def read(p):return json.loads(Path(p).read_text(encoding='utf-8'))
def save(p,v):
 p=Path(p);p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(v,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def rows(response):
 data=response.get('data')
 if not isinstance(data,list):raise ValueError('Expected GET translations response with data array')
 if any(not isinstance(r,dict) or not isinstance(r.get('lang_code'),str) for r in data):raise ValueError('Invalid translation row')
 result={r['lang_code']:r for r in data}
 if len(result)!=len(data):raise ValueError('Duplicate translation language codes')
 return result
def make_plan(course_id,course,translations,mapping,catalog_paths):
 data=course.get('data',{})
 if data.get('id')!=course_id:raise ValueError('Course ID does not match the live metadata snapshot')
 default=data.get('language',{}).get('code')
 if not default:raise ValueError('Course default language code missing')
 old=rows(translations)
 if default not in old:raise ValueError('Default language translation missing; do not infer it from local English files')
 updates=[];inputs=[];used=set()
 for file in catalog_paths:
  c=read(file);locale=c.get('language');code=mapping.get(locale)
  if locale in NONREGIONAL_LOCALES:raise ValueError(f'{locale}: use prepared es-419 / Spanish LATAM or pt-BR / Brazilian Portuguese copy; do not silently relabel the source')
  if not isinstance(code,str) or not code.strip():raise ValueError(f'No confirmed Docebo code for {locale}')
  if locale in REGIONAL_CODES and code!=REGIONAL_CODES[locale]:raise ValueError(f'{locale} must map to {REGIONAL_CODES[locale]}, not {code}')
  if code==default:raise ValueError('Foreign-language import must not target the default language')
  if code in used:raise ValueError('Multiple catalogs map to the same Docebo language')
  used.add(code)
  entry={'lang_code':code,'name':c.get('title'),'short_description':c.get('short_description'),'description':c.get('long_description_html'),'source':'manual'}
  for field in FIELDS:
   if not isinstance(entry[field],str) or not entry[field].strip():raise ValueError(f'{locale}: missing prepared {field}; do not translate or clear it automatically')
  if len(entry['name'])>255 or len(entry['short_description'])>130:raise ValueError(f'{locale}: Docebo field length exceeded')
  unchanged=code in old and all(old[code].get(f)==entry[f] for f in FIELDS)
  if not unchanged:updates.append(entry)
  inputs.append({'locale':locale,'lang_code':code,'catalog':str(Path(file).resolve()),'sha256':sha(file),'fields':{f:entry[f] for f in FIELDS},'action':'unchanged' if unchanged else ('update' if code in old else 'add')})
 if not inputs:raise ValueError('No catalog files provided')
 warnings=[{'locale':locale,'general_lang_code':GENERAL_CODES[locale],'required_lang_code':code,'action':'Report existing general summary and obtain authorization for translation-only cleanup; this PATCH preserves it'} for locale,code in REGIONAL_CODES.items() if code in used and GENERAL_CODES[locale] in old]
 return {'schema_version':1,'course_id':course_id,'default_language':default,'method':'PATCH','path':f'/course/v1/courses/{course_id}/translations','before_translations':copy.deepcopy(old),'before_course':copy.deepcopy(data),'inputs':inputs,'warnings':warnings,'payload':{'course_information_translations':updates}}
def verify(plan,after,course_after=None):
 actual=rows(after);changes=[];normalizations=[]
 targets={r['lang_code']:r['fields'] for r in plan['inputs']}
 for code,fields in targets.items():
  if code not in actual:changes.append({'language':code,'error':'missing translation'});continue
  for f,v in fields.items():
   if actual[code].get(f)!=v:
    if f=='description' and same_html(actual[code].get(f),v):normalizations.append({'language':code,'field':f,'reason':'Equivalent HTML serialization; text, element order and attributes preserved'})
    else:changes.append({'language':code,'field':f,'error':'saved value differs from the prepared catalog'})
 for code,old in plan['before_translations'].items():
  if code in targets:continue
  if actual.get(code)!=old:changes.append({'language':code,'error':'untargeted existing translation changed'})
 if course_after is not None:
  after_data=course_after.get('data',{})
  if after_data.get('id')!=plan['course_id']:changes.append({'error':'wrong course ID in readback'})
  for key,v in plan['before_course'].items():
   if key in {'updated_on','update_data','course_information_translations'}:continue
   if after_data.get(key)!=v:changes.append({'field':key,'error':'untargeted course setting changed'})
 return {'course_id':plan['course_id'],'verified':not changes,'languages':list(targets),'default_language_preserved':actual.get(plan['default_language'])==plan['before_translations'].get(plan['default_language']),'differences':changes,'html_serialization_normalizations':normalizations}
def main():
 p=argparse.ArgumentParser(description=__doc__);commands=p.add_subparsers(dest='command',required=True)
 q=commands.add_parser('plan');q.add_argument('--course-id',type=int,required=True);q.add_argument('--course-before',type=Path,required=True);q.add_argument('--translations-before',type=Path,required=True);q.add_argument('--language-map',type=Path,required=True);q.add_argument('--catalogs',type=Path,nargs='+',required=True);q.add_argument('--out',type=Path,required=True)
 q=commands.add_parser('verify');q.add_argument('--plan',type=Path,required=True);q.add_argument('--translations-after',type=Path,required=True);q.add_argument('--course-after',type=Path);q.add_argument('--out',type=Path,required=True)
 a=p.parse_args()
 try:
  if a.command=='plan':
   result=make_plan(a.course_id,read(a.course_before),read(a.translations_before),read(a.language_map),a.catalogs);save(a.out/'plan.json',result);save(a.out/'payload.json',result['payload']);save(a.out/'preview.json',{'course_id':result['course_id'],'method':result['method'],'path':result['path'],'default_language_preserved':result['default_language'],'warnings':result['warnings'],'languages':[{k:v for k,v in row.items() if k!='fields'}|{'title':row['fields']['name'],'short_description_characters':len(row['fields']['short_description'])} for row in result['inputs']]});print(f'Prepared {len(result["payload"]["course_information_translations"])} language updates; default {result["default_language"]} excluded from PATCH')
   for warning in result['warnings']:print(f'WARNING: existing {warning["general_lang_code"]} summary alongside target {warning["required_lang_code"]}; report for authorized cleanup')
  else:
   result=verify(read(a.plan),read(a.translations_after),read(a.course_after) if a.course_after else None);save(a.out,result);print('Verified saved fields and preserved existing content' if result['verified'] else 'Readback differs; inspect verification report');return 0 if result['verified'] else 1
 except (ValueError,KeyError,OSError) as e:p.exit(1,str(e)+'\n')
 return 0
if __name__=='__main__':raise SystemExit(main())
