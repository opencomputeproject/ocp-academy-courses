"""Source-only regression checks; no TTS requests or audio playback."""
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from gen_audio import iter_module_slides, pick_elevenlabs_speed
from render_module import fill_missing_transcripts, render_content_diagram, render_course_overview, render_module
from render_index import render_index_html, render_manifest
from audio_delivery_defaults import apply_delivery_defaults


class SlidesPortabilityTests(unittest.TestCase):
    def test_metadata_text_badges_are_flexible_without_changing_semantic_icons(self):
        slide={'id':2,'type':'course_overview','title':'Course path','chips':[
            {'icon':'60','text':'Duration'}, {'icon':'OCP','text':'Source'},
            {'icon':'Video','text':'Panel'}, {'icon':'clock','text':'Duration'}]}
        result=render_course_overview(slide,{}, {})
        self.assertEqual(3,result.count('class="meta-chip-icon meta-chip-icon--text"'))
        self.assertIn('class="meta-chip-icon"><svg',result)
        css=(Path(__file__).resolve().parent.parent/'templates/module_styles.css').read_text()
        self.assertIn('.meta-chip-icon--text {\n  width: auto;',css)

    def test_mobile_teaching_scroller_excludes_fixed_badge_region(self):
        css=(Path(__file__).resolve().parent.parent/'templates/module_styles.css').read_text()
        self.assertIn('top: 80px;\n    height: calc(100vh - 80px);\n    padding-top: calc(var(--slide-content-top) - 80px);',css)
        self.assertIn('.glossary-chip::after {bottom:128px;}',css)

    def test_default_and_recorded_speed_precedence(self):
        with patch.dict('os.environ', {}, clear=True):
            self.assertEqual((1.18, 'maintained default'), pick_elevenlabs_speed({}))
        with patch.dict('os.environ', {'ELEVENLABS_SPEED':'1.05'}, clear=True):
            self.assertEqual(1.05, pick_elevenlabs_speed({})[0])
            self.assertEqual(1.18, pick_elevenlabs_speed({'narration':{'speed':1.18}})[0])

    def test_invalid_speed_is_blocked(self):
        for speed in ['slow', 0.69, 1.21, float('nan')]:
            with self.subTest(speed=speed), self.assertRaises(ValueError):
                pick_elevenlabs_speed({'narration':{'speed':speed}})

    def test_targeted_audio_selects_one_slide(self):
        course={'modules':[{'id':m,'slides':[{'id':s} for s in [1,2,3]]} for m in [1,2]]}
        self.assertEqual([(2,3)], [(m['id'],s['id']) for m,s in iter_module_slides(course,2,3)])

    def test_legacy_transcript_fallback_preserves_authored_text(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);(root/'script.txt').write_text('# pronunciation comment\n\nA real teaching sentence.\n')
            slides=[{'audio':{'script_file':'script.txt'}},
                    {'audio':{'script_file':'script.txt'},'transcript':'Authored display text.'},
                    {'audio':{'script_file':'missing.txt'}}]
            course={'modules':[{'slides':slides}]}
            fill_missing_transcripts(course,root)
            self.assertEqual('A real teaching sentence.',slides[0]['transcript'])
            self.assertEqual('Authored display text.',slides[1]['transcript'])
            self.assertNotIn('transcript',slides[2])

    def test_media_focus_is_explicit(self):
        slide={'id':2,'type':'content_diagram','title':'Diagram','figure':{'path':'figure.svg'}}
        self.assertNotIn('slide--media-focus',render_content_diagram(slide,{},{}))
        slide['media_focus']=True
        self.assertIn('slide--media-focus',render_content_diagram(slide,{},{}))

    def test_localized_navigation_hints_are_retained(self):
        course={'course_title':'Test','language':'ja-JP','ui_labels':{'previous_slide_hint':'前のスライド','next_slide_hint':'次のスライド','slide_counter_hint':'矢印キーで移動'},
                'modules':[{'id':1,'title':'Test','slides':[{'id':1,'type':'title','title':'Test'},{'id':2,'type':'course_complete'}]}]}
        result=render_module(course,0)
        for text in course['ui_labels'].values():self.assertIn(text,result)

    def test_local_preview_persists_and_clears_quiz_state_per_module(self):
        course={'style':'Slides','course_slug':'resume-test','course_title':'Resume test',
                'modules':[{'id':2,'title':'Module two','slides':[
                    {'id':1,'type':'title','title':'Module two'},
                    {'id':2,'type':'course_complete'}]}]}
        result=render_module(course,0)
        self.assertIn("const QUIZ_STATE_KEY = \"ocp:resume-test:module2:quiz-state\"",result)
        self.assertIn("localStorage.getItem(QUIZ_STATE_KEY)",result)
        self.assertIn("localStorage.setItem(QUIZ_STATE_KEY, data)",result)
        self.assertIn("clearQuizState(card.dataset.questionId)",result)
        self.assertIn("if (inLMS) data = SCORM.getSuspendData()",result)
        self.assertIn("if (inLMS) SCORM.setSuspendData(data)",result)
        self.assertLess(result.index("restoreQuizState();"),result.index("let requested = 1;"))

    def test_unsupported_formats_fail_before_rendering_or_audio_defaults(self):
        for fields, message in [
            ({'style': 'Scrolling'}, 'Only Slides'),
            ({'style': 'Other'}, 'Only Slides'),
            ({'lessons': []}, 'Only Slides'),
            ({'scorm': {'version': '2004'}}, 'Only SCORM 1.2'),
            ({'scorm': {'version': None}}, 'Only SCORM 1.2'),
        ]:
            for fn, args in [(render_index_html, ()), (render_manifest, (Path('.'),)),
                             (render_module, (0,)), (apply_delivery_defaults, ())]:
                with self.subTest(fields=fields, fn=fn.__name__):
                    course = dict(fields, modules=[])
                    with self.assertRaisesRegex(ValueError, message):
                        fn(course, *args)
                    self.assertNotIn('narration', course)


if __name__=='__main__':
    unittest.main()
