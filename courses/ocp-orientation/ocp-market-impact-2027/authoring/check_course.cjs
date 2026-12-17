// Browser-only review. Keep playback muted and prevent any live service calls.
const os=require('node:os');
const fs=require('node:fs'),path=require('path'),url=require('url'),assert=require('node:assert/strict');
const academy=process.env.ACADEMY_WIZARD_SKILL_DIR || path.resolve(__dirname,'../../../../skills/academy-wizard');
const {chromium}=require(require.resolve('playwright',{paths:[__dirname,academy]}));
const pictures=fs.mkdtempSync(path.join(os.tmpdir(),'market-review-')); console.log('Screenshots',pictures);
const dir=path.resolve(process.env.MARKET_IMPACT_BUILD_DIR || path.join(__dirname,'..')), root=url.pathToFileURL(dir+'/').href, uri=root+'module1.html';
const film=JSON.parse(fs.readFileSync(path.join(dir,'course.json'),'utf8')).opening_film;
const cut=JSON.parse(fs.readFileSync(path.join(__dirname,'Opening/cut.json'),'utf8'));
const duration=film.duration_seconds;
const seconds=Math.round(duration),runtime=Math.floor(seconds/60)+':'+String(seconds%60).padStart(2,'0');
const cueCount=fs.readFileSync(path.join(dir,film.captions),'utf8').match(/^[\d:.]+\s+-->/gm).length;
const seekToFade=p=>p.evaluate(t=>{openingFilm.currentTime=t},duration-cut.fade_frames/cut.fps);
const errors=[]; const log=(...s)=>console.log(...s);
async function pageFor(b,w,reduced=false) {
 const p=await b.newPage({viewport:{width:w,height:w===390?844:900},reducedMotion:reduced?'reduce':'no-preference'});
 await p.addInitScript(()=>{
    const A=window.Audio;window.Audio=function(...args){const a=new A(...args);a.muted=true;window.narr=a;return a};window.Audio.prototype=A.prototype;
    Object.defineProperty(navigator,'clipboard',{value:{writeText:async (t)=>window.copied=t},configurable:true});
 });
 await p.route(/^https?:/,r=>r.abort());p.on('pageerror',e=>{log('PAGE ERROR',e.message);errors.push(e.message)});p.setDefaultTimeout(6000);
 return p;
}
const settle=async (p,n)=>{await p.waitForFunction(n=>document.querySelector('.slide.active')?.dataset.slide==String(n)&&narr.readyState>=1&&narr.src.includes('slide_'+String(n).padStart(2,'0')+'.mp3'),n);};
const skip=async p=>p.evaluate(()=>document.querySelector('#ocpMotionIntroSkip')?.click());
const load=async(p,n)=>{await p.goto(uri+'?review=1&slide='+n);await skip(p);await settle(p,n);};
const shot=async(p,id)=>{await p.waitForTimeout(250);await p.screenshot({path:pictures+'/'+id+'.jpg',quality:87})};
const forward=async(p,n)=>{await p.click('#nextBtn');await settle(p,n);};
const forVideo=async p=>p.waitForFunction(()=>document.querySelector('.slide.active video')?.readyState>=1);
const seek=async(p,t)=>{await p.evaluate(t=>{narr.currentTime=t},t);await p.waitForFunction(()=>!narr.seeking&&!document.querySelector('.slide.active video')?.seeking);await p.waitForTimeout(120);};
async function runFilms(b){
 const p=await pageFor(b,1440);
 try{
 for(const n of [2,3,4,5,6,7,9,10,11]){
  await load(p,n);await forVideo(p);
  const delta=await p.evaluate(()=>Math.abs(narr.duration-document.querySelector('.slide.active video').duration));
  assert(delta<1/24,'length '+n+' '+delta);
  await seek(p,2);await p.click('.slide.active [data-video-zoom]');await p.waitForFunction(()=>document.querySelector('.lightbox-overlay video')?.readyState>=1);
  await p.evaluate(async()=>{narr.currentTime=narr.duration-.43;await narr.play()});await p.waitForFunction(()=>narr.ended);await p.waitForTimeout(180);
  let s=await p.evaluate(()=>[...document.querySelectorAll('.slide.active video,.lightbox-overlay video')].map(v=>[v.paused,+Math.abs(v.duration-v.currentTime).toFixed(3)]));
  log('Film',n,'duration difference',delta.toFixed(3),'frozen and remaining',s);
  assert.equal(s.length,2);assert(s.every(item=>item[0]&&item[1]<.08));await p.keyboard.press('Escape');
 }}finally{await p.close()}
}
async function forecast(b,reduced){
 const p=await pageFor(b,reduced?390:1440,reduced);
 try {
 await load(p,3);await forVideo(p);await p.waitForTimeout(780);
 const vt=()=>p.evaluate(()=>document.querySelector('.slide.active video').currentTime);
 if(reduced){assert(Math.abs(await vt()-37.56)<.1);log('reduced motion begins on question')}
 else {
  await seek(p,36.8);await p.click('#audioPlayBtn');await p.waitForFunction(()=>narr.paused && narr.currentTime>37.3 && narr.currentTime<37.9);log('automatic forecast pause',await vt());
 }
 await p.locator('#forecastGuess').evaluate(el=>{el.value=675;el.dispatchEvent(new Event('input',{bubbles:true}))});
 await p.waitForSelector('.slide.active .forecast-overlay',{state:'visible'});
 await shot(p,'guess-'+reduced);
 await p.click('[data-reveal="guess"]');assert.match(await p.innerText('.prediction-result'),/675B/);
 if(!reduced){await p.waitForFunction(()=>!narr.paused);await p.evaluate(()=>narr.pause());await seek(p,43.4)}
 await p.waitForTimeout(200);
 log('forecast revealed',reduced,await vt());assert(Math.abs(await vt()-43.3)<.4);
 await shot(p,'revealed-'+reduced);
 await p.click('.slide.active [data-video-zoom]');await p.waitForSelector('.lightbox-overlay .forecast-overlay',{state:'visible'});await shot(p,'zoom-'+reduced);await p.keyboard.press('Escape');
 await seek(p,55);await p.waitForFunction(()=>!document.querySelector('.slide.active .forecast-overlay').getClientRects().length);
 if(reduced)assert(await vt()>65.5);
 }finally{await p.close()}
}
async function course(b,w){
 const p=await pageFor(b,w);
 try{
 await p.goto(uri);await p.waitForFunction(()=>openingFilm.readyState>=1);await seekToFade(p);await settle(p,1);await skip(p);
 await settle(p,1);await p.waitForTimeout(1000);log('opening',w,await p.evaluate(()=>[narr.currentTime,document.querySelector('#ocpMotionIntro')?.className]));
 assert(await p.evaluate(()=>narr.currentTime>0 && !document.querySelector('#ocpMotionIntro:not(.is-done)')));
 await shot(p,'opening'+w);
 assert.equal(await p.locator('.slide.active [data-option]').count(),0);

 for(let n=2;n<=12;n++){
   await forward(p,n);
   await p.waitForTimeout(260);
   const overflow=await p.evaluate(()=>{let el=document.querySelector('.slide.active');return [el.scrollWidth-el.clientWidth,document.documentElement.scrollWidth-innerWidth]});
   if(overflow.some(e=>e>4)) errors.push('scroll spill '+w+' slide '+n+' '+overflow);
   if(n==2){await p.click('.slide.active [data-option="0"]');await seek(p,7.5);await shot(p,'two'+w)}
   if(n==3){await p.click('[data-reveal="skip"]');assert.match(await p.innerText('.prediction-result'),/800B/)}
   if([5,6,7,9].includes(n)){
     const ctrl=p.locator('.slide.active .lab-controls button'),txt=p.locator('.slide.active .lab-feedback');
     for(let i of n==6?[0,1,0,1]:[0,1,2]){
       await ctrl.nth(i).click();await p.waitForTimeout(n===5&&i===2?850:120);
       assert(await p.evaluate(()=>narr.paused));
       if(n===5&&i===1)assert.match(await p.locator('.slide.active .lab-listing').getAttribute('href'),/supermicro/);
       if(n===6&&i===1&&await ctrl.nth(0).innerText()==='Restore direct link')assert.match(await txt.innerText(),/Both routes/);
       if(n===9&&i>0){await p.waitForFunction(()=>document.querySelector('.slide.active .lab-feedback').textContent.includes('ms available'));let r=await txt.innerText();log('factory',w,r.slice(0,85));assert.match(r,i==1?/passed the gate/:/diverted the bottle/)}
     }
     await shot(p,'lab'+n+'-'+w);await p.click('.slide.active .lab-back');await p.waitForFunction(()=>!narr.paused);
   }
   if(n===8){await p.click('#nextBtn');await p.waitForTimeout(240);assert(await p.isVisible('.slide.active .quiz-card'));await p.click('label[for="headline_forecast"]');await p.click('.quiz-submit');await shot(p,'quiz'+w);assert.equal(await p.getAttribute('.quiz-card','data-attempted'),'true');}
   if(n===10){await p.click('.slide.active [data-option="'+(w==390?3:2)+'"]');await shot(p,'choice'+w)}
   if(n===11){
      await p.click('.slide.active [data-option="1"]');
      assert.equal(await p.getAttribute('.slide.active .activity-result a','href'),'https://academy.opencompute.org/learn/courses/76/grid-disturbance-performance-for-hyperscale-data-centers');
      await shot(p,'grid-course'+w);
      for(let i of [0,2]){await p.click('.slide.active [data-option="'+i+'"]');assert.equal(await p.getAttribute('.slide.active .activity-result a','href'),'https://academy.opencompute.org/pages/21/ocp-data-center-technologies')}await shot(p,'catalog'+w)}
   if(n===12){let choice=await p.innerText('#project-heading');log('personalized',w,choice,await p.getAttribute('#project-link','href'));assert.equal(choice,w==390?'AI Computing Continuum':'Data Center Facility');
    assert.equal(await p.locator('.copy-question').count(),0);
    assert.equal(await p.locator('.project-tile').count(),11);
    await shot(p,'invitation'+w);
    assert(await p.isVisible('a[href="https://opencomputeproject.github.io/ocp-academy-courses/feedback/"]'));await p.reload();await settle(p,12);assert.equal(await p.innerText('#project-heading'),choice);
   }
 }
 }finally{await p.close()}
}
async function chapters(b){
 const p=await pageFor(b,1280);
 try {
   for (let n of [2,4,10,11]) {
      await load(p,n);await forVideo(p);await p.waitForTimeout(730);
      let opts=p.locator('.slide.active [data-option]');
      for(let i=0;i<await opts.count();i++){
        await opts.nth(i).click();
        await p.waitForFunction(()=>!narr.seeking&&!document.querySelector('.slide.active video').seeking);
        const [a,v]=await p.evaluate(()=>[narr.currentTime,document.querySelector('.slide.active video').currentTime]);
        assert(Math.abs(a-v)<.12,'chapter video disagrees with narration '+n+' '+i+' '+a+' '+v);
        if(n===10 && i===2) {
          const links=await p.locator('.slide.active .activity-result a').evaluateAll(nodes=>nodes.map(n=>n.href));
          assert.deepEqual(links,[
            'https://www.opencompute.org/projects/data-center-facility/energy/',
            'https://www.opencompute.org/projects/data-center-facility/power-distribution/',
            'https://academy.opencompute.org/learn/courses/76/grid-disturbance-performance-for-hyperscale-data-centers']);
          await shot(p,'energy-choice');
        }
        if(n===10 && i!==2) assert.equal(await p.locator('.slide.active .activity-result a').count(),1);
        if(n==10 && i===3) await shot(p,'aicc-choice');
        log('chapter',n,i,v.toFixed(2));
      }
   }
   await load(p,10);await p.waitForTimeout(800);
   assert.equal(await p.evaluate(()=>narr.currentTime),0);
   await p.evaluate(()=>document.documentElement.setAttribute('data-theme','dark'));
   await p.click('.slide.active [data-option="2"]');await shot(p,'dark-choice');
   await forward(p,11);await forward(p,12);await p.waitForTimeout(780);await shot(p,'dark-invite');
   assert.equal(await p.innerText('#project-heading'),'Data Center Facility');
   assert.equal(await p.getAttribute('#project-link','href'),'https://www.opencompute.org/projects/data-center-facility/');
   assert.match(await p.innerText('#project-question'),/voltage dips/);
   await p.emulateMedia({reducedMotion:'reduce'});
   await load(p,10);await p.waitForTimeout(800);
   await p.click('.slide.active [data-option="1"]');await p.waitForFunction(()=>Math.abs(document.querySelector('.slide.active video').currentTime-10.5)<.13);
   await p.click('.slide.active [data-option="0"]');await p.waitForFunction(()=>Math.abs(document.querySelector('.slide.active video').currentTime-6.5)<.13);
   log('Reduced motion chapter selection works');
 }finally{await p.close()}
}
async function opening(b){
  await Promise.all([1440,390].map(async width=>{
    const p=await pageFor(b,width);
    try {
      await p.goto(uri);
      await p.waitForFunction(()=>openingFilm.currentTime>.18 && !openingFilm.paused);
      assert(Math.abs(await p.evaluate(()=>openingFilm.duration)-duration)<1/cut.fps);
      assert(await p.evaluate(()=>!narr.src && !narr.currentTime && getComputedStyle(document.querySelector('.controls')).visibility==='hidden' && getComputedStyle(ocpMotionIntro).display==='none'));
      await p.keyboard.press('ArrowRight');
      await shot(p,'first-'+width);
      await p.evaluate(()=>{openingFilm.textTracks[0].mode='showing'});
      await p.waitForFunction(n=>openingFilm.textTracks[0].cues?.length===n,cueCount);
      const cues=await p.evaluate(()=>Array.from(openingFilm.textTracks[0].cues,c=>({text:c.text.replace(/\s+/g,' '),start:c.startTime,end:c.endTime})));
      const question=cues.find(c=>/Who would you bring\?/i.test(c.text));
      const drawing=cues.find(c=>/rack drawing/i.test(c.text));
      const thanks=cues.find(c=>/thank you/i.test(c.text));
      assert(question && drawing && thanks && question.end<=drawing.start && drawing.end<=thanks.start && thanks.end<=duration);
      await p.evaluate(t=>{openingFilm.currentTime=t},question.start);
      await p.waitForFunction(()=>!openingFilm.seeking && Array.from(openingFilm.textTracks[0].activeCues||[]).some(c=>/Who would you bring\?/i.test(c.text.replace(/\s+/g,' '))));
      await shot(p,'cc-'+width);
      await p.waitForFunction(t=>openingFilm.currentTime>=t,drawing.start);
      assert.equal(await p.locator('.slide.active').getAttribute('data-slide'),'1');
      await shot(p,'drawing-'+width);
      await p.evaluate(t=>{openingFilm.textTracks[0].mode='disabled';openingFilm.currentTime=t},thanks.start);
      await shot(p,'thanks-'+width);
      await settle(p,1);
      await p.waitForFunction(()=>narr.currentTime>.25);
      assert(await p.evaluate(()=>openingFilm.ended && !ocpMotionIntro.classList.contains('is-done') && getComputedStyle(document.querySelector('.controls')).visibility==='hidden'));
      await shot(p,'logo-'+width);
      await p.waitForTimeout(2100);await shot(p,'academy-'+width);
      await p.waitForFunction(()=>!document.querySelector('#ocpMotionIntro'));
      assert(await p.evaluate(()=>narr.currentTime>4 && narr.duration<14 && document.querySelector('.slide.active.slide-hero') && !document.querySelector('.slide.active .market-activity, .slide.active video') && document.querySelector('.controls').getBoundingClientRect().width>0));
      await shot(p,'title-'+width);
      await p.click('#prevBtn');
      await p.waitForFunction(()=>openingFilm.currentTime<2 && !openingFilm.paused && narr.paused);
      await p.evaluate(()=>openingFilm.pause());await p.click('#openingContinue');await settle(p,1);
      await forward(p,2);await forVideo(p);await p.waitForTimeout(270);
      await p.evaluate(()=>narr.pause());
      assert.equal(await p.locator('.slide.active [data-option]').count(),3);
      await shot(p,'purchase-'+width);
      const dur=await p.evaluate(()=>[narr.duration,document.querySelector('.slide.active video').duration]);
      assert(Math.abs(dur[0]-dur[1])<1/24 && Math.abs(dur[0]-46.077)<.02);
      for(const [i,t] of [4.18667,6.76667,9.01667].entries()){
        await p.locator('.slide.active [data-option]').nth(i).click();
        await p.waitForFunction(t=>!narr.seeking && !document.querySelector('.slide.active video').seeking && Math.abs(narr.currentTime-t)<.085 && Math.abs(document.querySelector('.slide.active video').currentTime-t)<.085,t);
      }
      await p.reload();await settle(p,2);
      assert(await p.evaluate(()=>!openingFilm.src && opening.hidden && !document.querySelector('#ocpMotionIntro')));
      log('PASS',width,'film + captions, Academy transition, narrated title, replay, three purchase chapters and resume');
    }finally{await p.close()}
  }));
}
async function blocked(b){
  const p=await pageFor(b,1366);
  try{
    await p.addInitScript(()=>{
      const play=HTMLMediaElement.prototype.play;let once=true;
      HTMLMediaElement.prototype.play=function(){if(once && this.id==='openingFilm'){once=false;return Promise.reject(new DOMException('autoplay test','NotAllowedError'))}return play.call(this)};
    });
    await p.goto(uri);await p.waitForSelector('#openingStart',{state:'visible'});await shot(p,'blocked');
    assert.equal((await p.innerText('#openingStart')).trim(),'Play opening film · '+runtime);
    await p.click('#openingStart');await p.waitForFunction(()=>openingFilm.currentTime>.15);
    assert(await p.evaluate(()=>!narr.src && !openingFilm.paused));
    await seekToFade(p);await settle(p,1);
    await skip(p);await p.waitForFunction(()=>narr.currentTime>.5);
    await p.reload();await settle(p,1);
    assert(await p.evaluate(()=>!openingFilm.src && opening.hidden && !document.querySelector('#ocpMotionIntro')));
  }finally{await p.close()}
}
async function directLaunch(b){
 const p=await pageFor(b,1280);
 try {
  await p.addInitScript(()=>{
    const values=JSON.parse(sessionStorage.getItem('demo')||'{}');
    const calls={start:0,end:0,values};
    window.demo=calls;
    window.API={
      LMSInitialize(){calls.start++;return 'true'}, LMSFinish(){calls.end++;return 'true'},
      LMSCommit(){sessionStorage.setItem('demo',JSON.stringify(values));return 'true'},
      LMSGetValue(k){return values[k]||''}, LMSSetValue(k,v){values[k]=v;return 'true'}
    };
  });
  await p.goto(uri);
  await p.waitForFunction(()=>!openingFilm.paused && openingFilm.readyState>=1);
  const check=async (slide,completed=false)=>{
    const item=await p.evaluate(()=>window.demo);
    assert.equal(item.start,1);assert.equal(item.end,0);
    assert.equal(item.values['cmi.core.lesson_location'],'module1:slide'+slide);
    assert.equal(item.values['cmi.core.lesson_status'],completed?'completed':'incomplete');
  };
  await check(1);
  await seekToFade(p);
  await settle(p,1);await skip(p);
  await check(1);
  assert(await p.evaluate(()=>JSON.parse(window.demo.values['cmi.suspend_data']).openingSeen===true));
  await forward(p,2);await check(2);
  await p.reload();await settle(p,2);await check(2);
  assert(await p.evaluate(()=>opening.hidden && !openingFilm.src && !document.querySelector('#ocpMotionIntro')));
  await p.evaluate(()=>document.body.dispatchEvent(new KeyboardEvent('keydown',{key:'End',bubbles:true})));
  await settle(p,8);await check(8);
  await p.click('label[for="headline_forecast"]');await p.click('.quiz-submit');
  for(let i=9;i<=12;i++)await forward(p,i);
  await check(12,true);
  await p.reload();await settle(p,12);await check(12,true);
  const state=await p.evaluate(()=>window.demo.values['cmi.suspend_data']);
  await p.locator('.project-tile').first().focus();
  await p.keyboard.press('Home');await assertOpening(p);await check(12,true);
  await seekToFade(p);await settle(p,1);await check(1,true);
  await p.waitForSelector('#ocpMotionIntro:not(.is-done)');await skip(p);
  assert.equal(await p.evaluate(()=>window.demo.values['cmi.suspend_data']),state);
  await p.reload();await settle(p,12);await check(12,true);
  await p.click('#replayOpening');await assertOpening(p);await check(12,true);
  await p.evaluate(()=>openingFilm.pause());await p.click('#openingContinue');
  await settle(p,1);await check(1,true);
  assert.equal(await p.evaluate(()=>window.demo.values['cmi.suspend_data']),state);
  log('PASS single tracked entry, quiz gate, completion and replay from a restored LMS bookmark');
 }finally{await p.close()}
}

async function assertOpening(p){
 await p.waitForFunction(()=>!opening.hidden&&!openingFilm.paused&&openingFilm.currentTime>.04);
 assert(await p.evaluate(()=>openingFilm.currentTime<2 && narr.paused &&
   [...document.querySelectorAll('video.figure-video')].every(v=>v.paused) &&
   getComputedStyle(document.querySelector('.controls')).visibility==='hidden' &&
   getComputedStyle(document.getElementById('replayOpening')).visibility==='hidden'));
}
async function homeReplay(b){
 await Promise.all([1440,390].map(async w=>{
   const p=await pageFor(b,w);
   try {
     // A bookmarked local launch deliberately has no film source or title animation.
     await p.addInitScript(()=>{
       const key='ocp:ocp-market-impact-2027:module1';
       if(!localStorage.getItem(key)){
         localStorage.setItem(key,'module1:slide12');
         localStorage.setItem(key+':quiz-state',JSON.stringify({modules:[1],openingSeen:true}));
       }
     });
     await p.goto(uri);await settle(p,12);await p.waitForTimeout(740);
     assert(await p.evaluate(()=>!openingFilm.src&&opening.hidden));
     assert.equal(await p.innerText('#slideCounter'),'12 / 12');
     await shot(p,'replay-'+w);
     if(w===1440)await p.screenshot({path:pictures+'/replay.png'});
     if(w===390)await p.click('#replayOpening');else await p.keyboard.press('Home');
     await assertOpening(p);
     await shot(p,'replaying-'+w);
     await seekToFade(p);await settle(p,1);
     await p.waitForFunction(()=>narr.currentTime>.1 && !document.querySelector('#ocpMotionIntro').classList.contains('is-done'));
     await shot(p,'handoff-'+w);
     await p.waitForFunction(()=>!document.querySelector('#ocpMotionIntro'));
     assert.equal(await p.innerText('#slideCounter'),'1 / 12');
     assert(await p.evaluate(()=>narr.currentTime>3.9&&openingFilm.ended));
     assert(await p.locator('.slide-hero #replayOpening').isVisible());
     await shot(p,'title-replay-'+w);
     if(w===1440)await p.screenshot({path:pictures+'/replay-title.png'});
     await p.click('.slide-hero #replayOpening');await assertOpening(p);
     await p.evaluate(()=>openingFilm.pause());await p.click('#openingContinue');
     await p.waitForFunction(()=>opening.hidden && !narr.paused && narr.currentTime<2);
     await p.keyboard.press('ArrowLeft');await assertOpening(p);
     await p.evaluate(()=>openingFilm.pause());await p.click('#openingContinue');
     await p.waitForFunction(()=>opening.hidden && !narr.paused && narr.currentTime<2);
     await forward(p,2);await p.waitForFunction(()=>!narr.paused&&narr.currentTime>.1);
     await p.keyboard.press('Home');await assertOpening(p);
     await p.reload();await settle(p,12);
     assert(await p.evaluate(()=>opening.hidden&&!openingFilm.src));
     log('PASS replay from completed browser launch, title handoff, Back and interruption',w);
   }finally{await p.close()}
 }));
 const p=await pageFor(b,320,true);
 try {
   await load(p,3);await p.waitForTimeout(850);
   await p.locator('#forecastGuess').focus();await p.keyboard.press('Home');
   assert.equal(await p.inputValue('#forecastGuess'),'300');
   assert(await p.evaluate(()=>opening.hidden));
   await p.click('#transcriptBtn');
   assert(await p.locator('#replayOpening').isHidden());
   await p.locator('#transcriptBtn').focus();await p.keyboard.press('Home');
   await assertOpening(p);assert(await p.locator('#transcriptPanel').isHidden());
   await seekToFade(p);await settle(p,1);
   await p.waitForFunction(()=>!document.querySelector('#ocpMotionIntro'));await shot(p,'compact-title');
   assert(await p.evaluate(()=>narr.paused && document.getElementById('replayOpening').getBoundingClientRect().right<=innerWidth));
   await p.locator('.slide-hero #replayOpening').focus();await p.keyboard.press('Enter');await assertOpening(p);
   log('PASS keyboard, reduced motion, transcript, slider Home and compact view');
 }finally{await p.close()}
}
async function projectPicker(b){
 const projects=JSON.parse(fs.readFileSync(path.join(dir,'course.json'),'utf8')).modules[0].slides[11].activity.projects;
 assert.equal(new Set(projects.map(i=>i.url)).size,12);
 assert.equal(new Set(projects.map(i=>i.question)).size,12);
 for (const w of [1440,1280,1024,768,390,320]){
   const p=await pageFor(b,w);
   try{
     if(w===1280)await p.setViewportSize({width:1280,height:720});
     if(w===1024)await p.setViewportSize({width:1024,height:768});
     await load(p,12);await p.waitForTimeout(700);
     const order=()=>p.locator('.project-tile').evaluateAll(nodes=>nodes.map(el=>el.dataset.project));
     const tiles=p.locator('.project-tile');
     const geometry=async()=>p.evaluate(()=>{
       const rect=el=>el.getBoundingClientRect();
       const card=rect(document.querySelector('.invitation-main'));
       let rows=[...document.querySelectorAll('.project-row')].map(row=>{
         const buttons=[...row.children].map(rect);
         return [buttons.length,Math.round(buttons[0].left-card.left),Math.round(buttons.at(-1).right-card.right),new Set(buttons.map(r=>r.y)).size];
       });
       const spill=[...document.querySelectorAll('.project-tile,.invitation-topic,.invitation .slide-content')].filter(b=>b.scrollWidth-b.clientWidth>3).map(b=>b.className);
       return {rows,spill};
     });
     const first=await geometry();log('Project layout',w,first);
     assert(!first.spill.length);
     if(w>900)assert.deepEqual(first.rows,[[6,0,0,1],[5,0,0,1]]);
     await shot(p,'picker-'+w);
     let current=projects[0];let prev=await order();assert.equal(prev.length,11);
     const verify=async()=>{
       assert.equal(await p.innerText('#project-heading'),current.label);
       assert.equal(await p.innerText('#project-question'),current.question);
       assert.equal(await p.getAttribute('#project-link','href'),current.url);
       assert.equal(new Set([current.key,...await order()]).size,12);
       assert.deepEqual(await order(),prev);
       assert(!(await geometry()).spill.length);
     };
     await verify();
     for(const key of [...prev,'network']){
       const i=prev.indexOf(key); const old=current;
       assert(i>=0);
       await tiles.nth(i).click();
       current=projects.find(item=>item.key===key);
       prev[i]=old.key;
       await verify();
     }
     await p.locator('.project-tile[data-project="time"]').press('Enter');
     assert.equal(await p.innerText('#project-heading'),'Time Appliances');
     assert(await p.evaluate(()=>document.activeElement.id==='project-link'));
     const saved=await order();await p.reload();await settle(p,12);
     assert.equal(await p.innerText('#project-heading'),'Time Appliances');assert.deepEqual(await order(),saved);
     log('PASS swaps and reload',w);
   }finally{await p.close()}
 }
}
async function fallback(b){
 const p=await pageFor(b,1440);try{
 await load(p,12);await p.waitForTimeout(820);assert(await p.locator('.copy-question').isHidden());assert.equal(await p.getAttribute('#project-link','href'),'https://www.opencompute.org/projects/networking/');
 await shot(p,'fallback');log('default invitation OK');
 }finally{await p.close()}
}
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--mute-audio','--autoplay-policy=no-user-gesture-required']});
 const jobs={home:()=>homeReplay(browser),picker:()=>projectPicker(browser),lms:()=>directLaunch(browser),blocked:()=>blocked(browser),opening:()=>opening(browser),chapters:()=>chapters(browser),desktop:()=>course(browser,1440),phone:()=>course(browser,390),films:()=>runFilms(browser),forecast:()=>forecast(browser,false),reduce:()=>forecast(browser,true),fallback:()=>fallback(browser)};
 try {const names=process.argv.slice(2);for(const k of (names.length?names:Object.keys(jobs)))try{await jobs[k]();log('PASS',k)}catch(e){errors.push(k+': '+e.stack.slice(0,750));log(errors.at(-1))}}
 finally{await browser.close()}log('issues',errors);if(errors.length)process.exitCode=1;
})().catch(e=>{console.error(e);process.exitCode=1});
