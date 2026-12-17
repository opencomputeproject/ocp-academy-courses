// Local SCORM and standalone regression. No network, sound or actual learner profiles.
const playwright = require('playwright');
const path = require('path'), fs = require('fs'), {pathToFileURL} = require('url'), assert = require('node:assert/strict');
const root = path.resolve(process.env.COURSE_BUILD || 'build/data-center-basics'), out = path.join(root,'authoring/qa/quiz-pairs');
const course = require(root+'/course.json'), completion = require(root+'/authoring/qa/scorm12-delivery/scorm-results.json').modules;
const engine=process.argv[2]||'chromium', layoutOnly=process.argv.includes('--layout');
const rows=[], errors=[];
fs.mkdirSync(out,{recursive:true});
const launch=(i,query='')=>pathToFileURL(root+'/module'+i+'.html').href+query;
const jump=async(p,id)=>{await p.locator('.slide.active[data-slide="'+id+'"]').waitFor();};
const setup=async (browser,m,mode,width,theme,legacy=false)=>{
  const s=m.slides.find(s=>s.questions?.length===2);
  const p=await browser.newPage({viewport:{width,height:width===1440?900:width===1280?720:844}});
  p.setDefaultTimeout(5000);
  p.on('pageerror',e=>errors.push([m.id,mode,width,e.message]));
  const state=JSON.parse(completion[m.id-1].state['cmi.suspend_data']);state.modules=[];
  for(const sl of m.slides) if(sl.id>=s.id)for(const q of sl.questions||[])delete state.quizzes[q.id];
  if(legacy){
    const [r,c]=s.questions;
    const old=Object.entries(course.english_review.quiz_revision.revised_question_ids).find(([key,v])=>v===c.id)?.[0] || 'm3_kc2';
    state.quizzes[r.id]={attempted:true,selected:[r.choices.find(o=>!o.correct).id],correct:true,module:m.id};
    state.quizzes[old]={attempted:true,selected:['a'],correct:true,module:m.id};
    state.quizzes[c.id]={attempted:true,selected:['retired'],correct:true,module:m.id};
  }
  await p.addInitScript(({mode,theme,slug,mod,id,state})=>{
    const b='ocp:'+slug+':module'+mod,quiz=b+':quiz-state',location='module'+mod+':slide'+id;
    localStorage.setItem('ocp-narration-enabled','false');
    localStorage.setItem('ocp-deck-theme',theme);
    const A=window.Audio;window.Audio=function(...args){const a=new A(...args);a.muted=true;window.qaAudio=a;return a};window.Audio.prototype=A.prototype;
    const key='mock:'+b;
    if(localStorage.getItem(b)===null){
      localStorage.setItem(b,location);
      localStorage.setItem(quiz,JSON.stringify(mode==='local'?state:{quizzes:{unrelated:true}}));
      localStorage.setItem(key,JSON.stringify({'cmi.core.lesson_status':'incomplete','cmi.core.lesson_location':location,'cmi.suspend_data':JSON.stringify(state),'cmi.interactions._count':'0'}));
    }
    window.sc=JSON.parse(localStorage.getItem(key));
    window.readQuiz=()=>JSON.parse(mode==='lms'?sc['cmi.suspend_data']:localStorage[quiz]).quizzes;
    window.saved=()=>JSON.stringify([localStorage[quiz],localStorage[b],localStorage[key]]);
    window.calls=[];
    if(mode!=='local')window.API={
      LMSInitialize(){calls.push('init');return 'true'}, LMSGetValue(k){calls.push(k);return sc[k]||''},
      LMSSetValue(k,v){calls.push(k);sc[k]=v;localStorage[key]=JSON.stringify(sc);return 'true'},
      LMSCommit(){return 'true'},LMSFinish(){return 'true'}
    };
  },{mode,theme,slug:course.course_slug,mod:m.id,id:s.id,state});
  const url=launch(m.id,mode==='review'?'?review=1&slide='+s.id:'');
  async function intro(){
    await p.evaluate(()=>document.querySelector('#ocpMotionIntroSkip')?.click());
    await jump(p,s.id);
    await p.waitForFunction(()=>window.qaAudio?.readyState>=1);
    assert((await p.evaluate(()=>window.qaAudio.src)).endsWith(s.audio.wav_file));
  }
  await p.goto(url);await intro();
  return {s,p,intro};
};
const active='.slide.active .quiz-card:not(.matching-card)';
const dom=p=>p.locator(active).evaluateAll(cards=>cards.map(c=>{
  const rect=e=>{const {top,bottom,left,right}=e.getBoundingClientRect();return {top,bottom,left,right}};
  const box=c.querySelector('.quiz-feedback');
  const rows=[...c.querySelectorAll('.quiz-choice')].map(row=>{
    const i=row.querySelector('input'),key=row.querySelector(i.dataset.correct==='true'?'.quiz-choice__check':'.quiz-choice__x'),mark=row.querySelector('.quiz-choice__indicator svg');
    return {id:i.value,type:i.type,checked:i.checked,selected:row.classList.contains('is-selected'),disabled:i.disabled,
      visible:getComputedStyle(mark).opacity==='1'&&mark.getBoundingClientRect().width>=7,
      key:getComputedStyle(key).opacity==='1',accessible:row.querySelector('[data-quiz-choice-result]').textContent};
  });
  return {id:c.dataset.questionId,rows,attempted:c.dataset.attempted==='true',rect:rect(c),actions:rect(c.querySelector('.quiz-actions')),
    feedback:box.textContent,correct:box.classList.contains('correct'),incorrect:box.classList.contains('incorrect'),
    textOverflow:c.scrollWidth>c.clientWidth+1,submit:c.querySelector('.quiz-submit').hidden,retry:c.querySelector('.quiz-retry').hidden};
}));
const check=async(p,s,expected)=>{
  const cards=await dom(p);
  assert.equal(cards.length,2);
  cards.forEach((c,i)=>{
    const q=s.questions[i], ids=expected[i]||[],submitted=!!ids.length;
    assert.equal(q.id,c.id);
    assert.equal(c.attempted,submitted);assert.equal(c.submit,submitted);assert.equal(c.retry,!submitted);
    assert(!c.textOverflow);
    assert.deepEqual(c.rows.filter(r=>r.checked).map(r=>r.id).sort(),[...ids].sort());
    for(const r of c.rows){
      assert.equal(r.type,i?'checkbox':'radio');
      assert.equal(r.checked,r.visible,'lost visible marker '+c.id+' '+r.id);
      assert.equal(r.checked,r.selected);assert.equal(r.disabled,submitted);assert.equal(r.key,submitted);
      assert.equal(!!r.accessible,submitted);
    }
    if(submitted){
      const correct=q.choices.filter(o=>o.correct).map(o=>o.id).sort().join()===[...ids].sort().join();
      assert.equal(c.correct,correct);assert.equal(c.incorrect,!correct);
      const msg=correct?q.feedback_correct:(i?q.feedback_incorrect:q.choices.find(o=>o.id===ids[0]).feedback_incorrect);
      assert.equal(c.feedback,(correct?'Correct. ':'Incorrect. ')+msg);
    }else assert.equal(c.feedback,'');
  });
  return cards;
};
async function pick(p,index,ids){
  const c=p.locator(active).nth(index);
  for(const id of ids){
    const label=c.locator('label:has(input[value="'+id+'"])');
    await label.evaluate(el=>el.scrollIntoView({block:'center',behavior:'instant'}));
    await label.click();
  }
  const button=c.locator('.quiz-submit');
  await button.evaluate(el=>el.scrollIntoView({block:'center',behavior:'instant'}));await button.click();
}
async function step(p,dir,n){
  await p.locator('#'+dir+'Btn').click({force:true});await jump(p,n);
}
async function run(browser,m,mode,width,theme,onlyLayout=false){
 const {s,p,intro}=await setup(browser,m,mode,width,theme);
 try{
  const [r,q]=s.questions;
  const wrong=r.choices.find(o=>!o.correct).id,correct=r.choices.find(o=>o.correct).id;
  const yes=q.choices.filter(o=>o.correct).map(o=>o.id),no=q.choices.filter(o=>!o.correct).map(o=>o.id);
  const expected=[[wrong],yes],original=await p.evaluate(()=>saved());
  await p.waitForTimeout(450);
  await check(p,s,[[],[]]);
  await pick(p,0,expected[0]);await pick(p,1,expected[1]);
  await p.waitForTimeout(110);
  const cards=await check(p,s,expected);
  if(width>768){assert(Math.abs(cards[0].rect.top-cards[1].rect.top)<2);assert(cards[0].rect.right<cards[1].rect.left)}
  else assert(cards[0].rect.bottom<cards[1].rect.top);
  const extent=await p.evaluate(()=>{
    const slide=document.querySelector('.slide.active');slide.scrollTop=slide.scrollHeight;
    const controls=document.querySelector('.controls').getBoundingClientRect().top;
    const clearance=controls-slide.querySelector('.quiz-gate-note').getBoundingClientRect().bottom;
    const overflow=slide.scrollWidth-slide.clientWidth;
    slide.scrollTop=0;return {controls,clearance,overflow};
  });
  assert(extent.overflow<=1&&extent.clearance>=8,JSON.stringify(extent));
  const fit=await p.locator(active).evaluateAll(nodes=>nodes.map(n=>Math.ceil(n.getBoundingClientRect().bottom)));
  if(engine==='chromium'&&onlyLayout&&[390,1440,1280].includes(width)){
    const prefix=out+'/M'+m.id+'S'+s.id+'-'+width+'-'+theme;
    await p.screenshot({path:prefix+'.png'});
    if(width<769){
      await p.locator(active).nth(1).evaluate(c=>c.closest('.slide').scrollTop+=c.getBoundingClientRect().top-58);
      await p.screenshot({path:prefix+'-second.png'});
    }
  }
  const result={module:m.id,slide:s.id,mode,width,theme,fit,extent};
  if(onlyLayout){rows.push({...result,layout:true});return;}
  await step(p,'next',s.id+1);await step(p,'prev',s.id);
  await check(p,s,expected);
  if(mode!=='review'){
    const saved=await p.evaluate(()=>readQuiz());
    assert.deepEqual(saved[r.id].selected,expected[0]);assert.deepEqual(saved[q.id].selected,expected[1]);
    await p.reload();await p.evaluate(()=>document.querySelector('#ocpMotionIntroSkip')?.click());
    await jump(p,m.id===4?s.id:m.slides.length);
    if(m.id!==4)await step(p,'prev',s.id);
    await check(p,s,expected);
    if(mode==='lms'){
      assert.equal(await p.evaluate(()=>sc['cmi.interactions.0.student_response']),wrong);
      assert.equal(await p.evaluate(()=>sc['cmi.interactions.1.student_response']),yes.join(','));
    }
  }
  for(const i of [0,1]){
    const b=p.locator(active).nth(i).locator('.quiz-retry');
    await b.evaluate(el=>el.scrollIntoView({block:'center',behavior:'instant'}));await b.click();
    expected[i]=[];await check(p,s,expected);
    if(mode!=='review'){
      const saved=await p.evaluate(()=>readQuiz());assert.equal(saved[s.questions[i].id],undefined);
      assert(saved[s.questions[1-i].id].selected.length);
      await p.reload();await p.evaluate(()=>document.querySelector('#ocpMotionIntroSkip')?.click());
      await jump(p,m.id===4?s.id:m.slides.length);
      if(m.id!==4)await step(p,'prev',s.id);
      await check(p,s,expected);
    }
    expected[i]=i?[yes[0],no[0]]:[correct];
    await pick(p,i,expected[i]);await check(p,s,expected);
  }
  await step(p,'prev',s.id-1);await step(p,'next',s.id);
  await check(p,s,expected);
  if(mode==='review'){
    assert.equal(await p.evaluate(()=>saved()),original);assert.equal(await p.evaluate(()=>calls.length),0);
    await p.reload();await intro();await check(p,s,[[],[]]);
  }else{
    await p.reload();await p.evaluate(()=>document.querySelector('#ocpMotionIntroSkip')?.click());
    await jump(p,m.id===4?s.id:m.slides.length);
    if(m.id!==4)await step(p,'prev',s.id);
    await check(p,s,expected);
  }
  rows.push({...result,restore:true,retry:true,reviewIsolated:mode==='review'});
 }finally{await p.close()}
}
(async()=>{
 const b=await playwright[engine].launch({headless:true,args:engine==='chromium'?['--mute-audio']:[]});
 const jobs=[];
 try{
  for(const m of course.modules){
    if(layoutOnly){
      for(const width of [1440,1280,1024,768,390,320])for(const theme of ['light','dark'])jobs.push([m,'review',width,theme,true]);
    }else{
      for(const mode of ['local','lms','review'])jobs.push([m,mode,mode==='review'?390:1440,mode==='lms'?'dark':'light']);
    }
  }
  for(let n=0;n<jobs.length;n+=3)await Promise.all(jobs.slice(n,n+3).map(async j=>{
    try{await run(b,...j)}
    catch(e){console.error(j[0].id,...j.slice(1),e.stack.slice(0,530));errors.push([j[0].id,...j.slice(1),e.stack.slice(0,600)])}
  }));
  if(!layoutOnly){
    const standalone=await b.newPage();
    await standalone.addInitScript(()=>{
      const A=window.Audio;window.Audio=function(...args){const a=new A(...args);a.muted=true;return a};window.Audio.prototype=A.prototype;
      localStorage.setItem('ocp-narration-enabled','false');
    });
    await standalone.goto(launch(1));
    await standalone.evaluate(({records,slug})=>{
      records.forEach(({module:i,state})=>{
        const key='ocp:'+slug+':module'+i;
        localStorage.setItem(key,state['cmi.core.lesson_location']);
        localStorage.setItem(key+':quiz-state',state['cmi.suspend_data']);
      });
    },{records:completion,slug:course.course_slug});
    for(const m of course.modules){
      const pair=m.slides.find(s=>s.questions?.length===2);
      await standalone.goto(launch(m.id));
      await standalone.evaluate(()=>document.querySelector('#ocpMotionIntroSkip')?.click());
      await jump(standalone,m.slides.length);
      for(let n=m.slides.length-1;n>=pair.id;n--)await step(standalone,'prev',n);
      const answers=pair.questions.map(q=>q.choices.filter(o=>o.correct).map(o=>o.id));
      await check(standalone,pair,answers);
      const key='ocp:'+course.course_slug+':module'+m.id;
      const records=async()=>standalone.evaluate(()=>Object.fromEntries(Object.entries(localStorage).filter(([k])=>k.startsWith('ocp:'))));
      const before=await records();
      await standalone.locator(active).first().locator('.quiz-retry').evaluate(el=>el.click());
      const after=await records();
      assert.deepEqual(Object.keys(after).filter(k=>before[k]!==after[k]),[key+':quiz-state']);
      rows.push({module:m.id,isolated:true});
    }
    await standalone.close();
  }
  if(!layoutOnly)for(const m of course.modules){
    const {p,s}=await setup(b,m,'local',1280,'light',true);
    const id=s.questions[0].choices.find(o=>!o.correct).id;
    await check(p,s,[[id],[]]);await p.close();
    rows.push({module:m.id,legacy:true});
  }
 }finally{
  await b.close();
  fs.writeFileSync(out+'/'+engine+(layoutOnly?'-layout':'')+'.json',JSON.stringify({rows,errors},null,2));
  console.log(engine,rows.length,'passed',errors.length,'errors');if(errors.length)process.exitCode=1;
 }
})().catch(e=>{console.error(e.stack);process.exitCode=1});
