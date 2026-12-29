"""Observable LMS metadata, localized formatting, and ZIP delivery contracts."""
import copy
import json
import shutil
from pathlib import Path
import tempfile
import unittest
import zipfile

from course_delivery_summary import catalog_metadata, catalog_files, write_catalog, MARKDOWN_BREAK
from zip_for_lms import package
from render_index import render_manifest, render_index_html


def fixture():
    return {'style':'Slides','language':'en-US','course_slug':'test','course_title':'Visible course title',
            'course_subtitle':'This is not the approved LMS short description.', 'target_duration_minutes':30,
            'modules':[{'id':11,'title':'Context'},{'id':22,'title':'Review'}],
            'lms_catalog':{'title':'Full formal LMS series title','short_description':'A concise LMS description.',
                           'overview':'An overview for prospective learners.', 'duration_minutes':30,
                           'duration_basis':'estimated_learner_time',
                           'modules':[{'id':11,'duration_minutes':10,'summary':'Explain the system context.'},
                                      {'id':22,'duration_minutes':20,'summary':'Review the integration evidence.'}]}}


class CatalogTests(unittest.TestCase):
    def test_approved_lms_fields_not_course_subtitle_or_readme(self):
        course=fixture();course['README.md']='Editorial instructions, not a description.'
        result=catalog_metadata(course)
        self.assertEqual(result['title'],course['lms_catalog']['title'])
        self.assertEqual(result['short_description'],course['lms_catalog']['short_description'])
        self.assertNotIn(course['course_subtitle'],result['long_description'])
        self.assertNotIn(course['README.md'],json.dumps(result))
        self.assertEqual(result['duration_minutes'],30)

    def test_unicode_limit_and_no_silent_truncation(self):
        course=fixture();course['lms_catalog']['short_description']='あ'*130
        self.assertEqual(catalog_metadata(course)['short_description_characters'],130)
        course['lms_catalog']['short_description']+='い'
        with self.assertRaisesRegex(ValueError,'at most 130'):catalog_metadata(course)

    def test_unit_order_ids_and_duration_reconciliation(self):
        course=fixture();course['lms_catalog']['modules'].reverse()
        self.assertEqual([r['id'] for r in catalog_metadata(course)['modules']],[11,22])
        course['lms_catalog']['modules'][0]['duration_minutes']=21
        with self.assertRaisesRegex(ValueError,'durations total'):catalog_metadata(course)
        for value in [0,-1,True,float('nan'),float('inf')]:
            bad=fixture();bad['lms_catalog']['duration_minutes']=value
            with self.assertRaises(ValueError):catalog_metadata(bad)
        bad=fixture();bad['lms_catalog']['modules'].append(copy.deepcopy(bad['lms_catalog']['modules'][0]))
        with self.assertRaisesRegex(ValueError,'Duplicate'):catalog_metadata(bad)
        bad=fixture();bad['lms_catalog']['modules'][0]['id']=99
        with self.assertRaisesRegex(ValueError,'ids must match'):catalog_metadata(bad)

    def test_module_heading_has_line_break_before_summary_in_both_formats(self):
        result=catalog_metadata(fixture())
        self.assertIn('minutes.**'+MARKDOWN_BREAK+'Explain the system context.',result['long_description'])
        self.assertIn('</strong><br>\nExplain the system context.</p>',result['long_description_html'])
        markdown=catalog_files(fixture())['lms-catalog.md']
        self.assertTrue(all(line==line.rstrip() for line in markdown.splitlines()))
        self.assertIn('**Short Description**'+MARKDOWN_BREAK,markdown)
        self.assertLess(result['long_description'].index('An overview'),result['long_description'].index('Overall duration'))

    def test_core_and_optional_learner_time_preserve_authored_scope(self):
        course=fixture()
        course['modules'].append({'id':33,'title':'Optional: Further practice','optional':True})
        course['optional_duration_minutes']=15
        course['lms_catalog']['optional_duration_minutes']=15
        course['lms_catalog']['duration_note']='The core takes 30 minutes; optional practice adds 15 minutes, for 45 minutes in total.'
        course['lms_catalog']['modules'].append({'id':33,'duration_minutes':15,'summary':'Apply the framework to another example.'})
        result=catalog_metadata(course)
        self.assertEqual(result['duration_minutes'],30)
        self.assertEqual(result['optional_duration_minutes'],15)
        self.assertEqual(result['duration_including_optional_minutes'],45)
        self.assertTrue(result['modules'][-1]['optional'])
        self.assertIn(course['lms_catalog']['duration_note'],result['long_description'])
        self.assertIn(course['lms_catalog']['duration_note'],result['long_description_html'])
        bad=copy.deepcopy(course);bad['modules'][-1]['optional']=False
        with self.assertRaisesRegex(ValueError,'authored optional units'):catalog_metadata(bad)
        bad=copy.deepcopy(course);bad['lms_catalog']['optional_duration_minutes']=14
        with self.assertRaisesRegex(ValueError,'Optional unit durations'):catalog_metadata(bad)
        bad=copy.deepcopy(course);bad['optional_duration_minutes']=14
        with self.assertRaisesRegex(ValueError,'recorded course.optional_duration_minutes'):catalog_metadata(bad)
        bad=copy.deepcopy(course);del bad['lms_catalog']['duration_note']
        with self.assertRaisesRegex(ValueError,'duration_note'):catalog_metadata(bad)

    def test_default_duration_still_includes_every_unit(self):
        course=fixture();course['modules'][1]['optional']=True
        result=catalog_metadata(course)
        self.assertEqual(result['duration_minutes'],30)
        self.assertNotIn('optional_duration_minutes',result)
        self.assertNotIn('optional',result['modules'][1])

    def test_home_orientation_counts_toward_total_and_preserves_module_estimates(self):
        course=fixture();course['target_duration_minutes']=31
        course['scorm']={'organization':'multi-sco','include_home_sco':True}
        course['lms_catalog'].update(duration_minutes=31,home_duration_minutes=1)
        result=catalog_metadata(course)
        self.assertEqual(result['home_duration_minutes'],1)
        self.assertEqual([r['duration_minutes'] for r in result['modules']],[10,20])
        self.assertEqual(result['duration_minutes'],31)
        self.assertNotIn('Course Home',result['long_description'])
        self.assertNotIn('Course Home',result['long_description_html'])
        course['scorm']['include_home_sco']=False
        course['scorm']['home_sco_omission']={'approved':True,'user_instruction':'Omit Course Home.'}
        with self.assertRaisesRegex(ValueError,'requires a Slides course with Course Home'):catalog_metadata(course)

    def test_home_time_rejects_invalid_values_without_adding_public_home_copy(self):
        for value in [-1,True,False,None,float('nan'),float('inf')]:
            course=fixture();course['lms_catalog']['home_duration_minutes']=value
            with self.assertRaises(ValueError):catalog_metadata(course)
        course=fixture();course['language']='fr-FR';course['target_duration_minutes']=31
        course['lms_catalog'].update(duration_minutes=31,home_duration_minutes=1)
        course['lms_catalog']['labels']=catalog_metadata(fixture())['labels']
        result=catalog_metadata(course)
        self.assertEqual(result['home_duration_minutes'],1)
        self.assertNotIn('Course Home',result['long_description'])

    def test_html_retains_visible_spacing_after_overview_and_overall_duration(self):
        from html.parser import HTMLParser
        class Paragraphs(HTMLParser):
            def __init__(self):
                super().__init__();self.rows=[]
            def handle_starttag(self,tag,attrs):
                if tag=='p':self.rows.append({'text':'','breaks':0})
                elif tag=='br':self.rows[-1]['breaks']+=1
            def handle_data(self,data):
                if self.rows:self.rows[-1]['text']+=data.strip()
        result=catalog_metadata(fixture());parser=Paragraphs()
        parser.feed(result['long_description_html'])
        self.assertEqual(len(parser.rows),6)
        self.assertEqual([i for i,p in enumerate(parser.rows) if not p['text']],[1,3])
        self.assertTrue(all(parser.rows[i]['breaks']==1 for i in [1,3,4,5]))
        self.assertEqual(parser.rows[0]['text'],result['overview'])
        self.assertIn('Overall duration',parser.rows[2]['text'])

    def test_source_check_catches_stale_exports_without_changing_them(self):
        with tempfile.TemporaryDirectory() as temp:
            course=fixture();paths=write_catalog(course,temp)
            before={p.name:p.read_bytes() for p in paths}
            write_catalog(course,temp,check=True)
            course['lms_catalog']['modules'][0]['summary']='A revised summary.'
            with self.assertRaisesRegex(ValueError,'stale'):write_catalog(course,temp,check=True)
            self.assertEqual(before,{p.name:p.read_bytes() for p in paths})

    def test_catalog_requires_slide_modules(self):
        course = fixture()
        course['lessons'] = course.pop('modules')
        with self.assertRaisesRegex(ValueError, 'Only Slides'):
            catalog_metadata(course)

    def test_localized_catalog_labels_and_html_escaping(self):
        course=fixture();course['language']='ja-JP'
        with self.assertRaisesRegex(ValueError,'translated'):catalog_metadata(course)
        course['lms_catalog']['labels']={'title':'タイトル','short_description':'短い説明','long_description':'詳しい説明',
                'overall_duration':'合計所要時間: {duration}分','unit_heading':'モジュール {number}: {title} — {duration}分'}
        course['lms_catalog']['title']='Chiplets <Review> & Evidence'
        result=catalog_files(course,include_html=True)
        self.assertIn('**合計所要時間: 30分**',result['lms-catalog.md'])
        self.assertIn('Chiplets &lt;Review&gt; &amp; Evidence',result['lms-catalog.html'])
        self.assertIn('<br>\n',result['lms-catalog.html'])

    def test_missing_metadata_cannot_fall_back_to_editorial_docs(self):
        course=fixture();del course['lms_catalog']
        with self.assertRaisesRegex(ValueError,'Missing'):catalog_metadata(course)


class PackagingTests(unittest.TestCase):
    def make_runtime(self,root,course):
        source=root/'course.json';source.write_text(json.dumps(course))
        (root/'README.md').write_text('Maintenance notes, not LMS catalog copy.')
        runtime=root/'SCORM';runtime.mkdir()
        (runtime/'imsmanifest.xml').write_text(render_manifest(course,runtime))
        (runtime/'index.html').write_text(render_index_html(course,runtime))
        (runtime/'scorm_api.js').write_text('// Test SCORM adapter')
        shutil.copy(Path(__file__).resolve().parents[1]/'assets/ocp_academy_white.svg',runtime/'ocp_academy_white.svg')
        for module in course['modules']:
            (runtime/f'module{module["id"]}.html').write_text('<h1>Module</h1>')
        return source,runtime

    def test_zip_and_separate_sidecars_use_same_approved_metadata(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp);source,runtime=self.make_runtime(root,fixture())
            output,sidecars,count=package(runtime,root/'course.zip')
            self.assertEqual(count,6)
            with zipfile.ZipFile(output) as archive:
                self.assertEqual(set(archive.namelist()),{'imsmanifest.xml','index.html','module11.html','module22.html','scorm_api.js','ocp_academy_white.svg'})
                self.assertIsNone(archive.testzip())
            self.assertEqual({p.suffix for p in sidecars},{'.json','.md','.html'})
            delivered=json.loads((root/'course.lms-catalog.json').read_text())
            tracked=json.loads((root/'lms-catalog.json').read_text())
            self.assertEqual(delivered,tracked)
            self.assertEqual(delivered['title'],'Full formal LMS series title')
            self.assertNotIn('Maintenance notes',(root/'course.lms-catalog.md').read_text())

    def test_wrong_manifest_version_preserves_existing_zip(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            _, runtime = self.make_runtime(root, fixture())
            manifest = runtime / 'imsmanifest.xml'
            manifest.write_text(manifest.read_text().replace(
                '<schemaversion>1.2</schemaversion>', '<schemaversion>2004</schemaversion>'))
            output = root / 'course.zip'
            output.write_bytes(b'prior delivery')
            with self.assertRaisesRegex(ValueError, 'SCORM 1.2'):
                package(runtime, output)
            self.assertEqual(output.read_bytes(), b'prior delivery')
            self.assertFalse((root / 'course.lms-catalog.md').exists())

    def test_invalid_description_preserves_existing_zip(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp);course=fixture();course['lms_catalog']['short_description']='x'*131
            source,runtime=self.make_runtime(root,course);output=root/'course.zip';output.write_bytes(b'prior delivery')
            with self.assertRaisesRegex(ValueError,'at most 130'):package(runtime,output)
            self.assertEqual(output.read_bytes(),b'prior delivery')
            self.assertFalse((root/'course.lms-catalog.md').exists())

    def test_explicit_source_for_separate_build_directory(self):
        with tempfile.TemporaryDirectory() as temp:
            root=Path(temp);source,runtime=self.make_runtime(root,fixture())
            independent=root/'other';independent.mkdir();moved=independent/'runtime';runtime.rename(moved)
            with self.assertRaisesRegex(ValueError,'course.json'):package(moved,independent/'test.zip')
            result=package(moved,independent/'test.zip',source)
            self.assertTrue(result[0].is_file())


if __name__=='__main__':unittest.main()
