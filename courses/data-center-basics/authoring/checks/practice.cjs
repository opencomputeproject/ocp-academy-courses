const {chromium}=require('playwright');
const path=require('path'),fs=require('fs'),assert=require('assert'),url=require('url');
const root=path.resolve(process.env.COURSE_BUILD || 'build/data-center-basics'),out=path.join(root,'authoring/qa'),course=require(root+'/course.json');
fs.mkdirSync(out,{recursive:true});
(async()=>{
const browser=await chromium.launch({headless:true,args:['--mute-audio']});
let results={slides:0,examples:0,states:0,practiceAnswers:0,reviewJumps:0,recordings:0,layouts:[],errors:[]};
for(let [width,height] of [[1440,900],[390,844],[320,740]]){
 const p=await browser.newPage({viewport:{width,height}});p.setDefaultTimeout(5000);
 p.on('pageerror',e=>results.errors.push(e.message));
 await p.addInitScript(()=>{const A=window.Audio; window.Audio=function(...args){const a=new A(...args);a.muted=true;window.testAudio=a;return a};window.Audio.prototype=A.prototype});
 for(const theme of ['light','dark'])for(const m of course.modules)for(const s of m.slides){
  const k='M'+m.id+'S'+s.id;
  try{
   await p.goto(url.pathToFileURL(root+'/module'+m.id+'.html').href+'?review=1&slide='+s.id);
   await p.evaluate(t=>{document.querySelector('#ocpMotionIntroSkip')?.click();document.documentElement.dataset.theme=t},theme);
   await p.addStyleTag({content:'*,*::before,*::after{animation:none!important;transition:none!important;scroll-behavior:auto!important}'});
   await p.evaluate(()=>document.fonts.ready);
   const slide=p.locator('.slide.active');
   const check=async (opened=false)=>{
    const d=await slide.evaluate(e=>{
     const top=document.querySelector('.controls').getBoundingClientRect().top;
     const initial=e.scrollTop;e.scrollTop=e.scrollHeight;
     const hero=e.querySelector('.hero-content');const cl=top-(hero||e.querySelector('.slide-content')).getBoundingClientRect().bottom;
     e.scrollTop=initial;
     return [hero?Math.max(hero.scrollWidth-hero.clientWidth,hero.getBoundingClientRect().right-innerWidth,-hero.getBoundingClientRect().left):e.scrollWidth-e.clientWidth,cl,[...e.querySelectorAll('img')].filter(i=>!i.complete||!i.naturalWidth).map(i=>i.src)];
    });
    assert(d[0]<2,'overflow by '+d[0]);assert(d[1]==null||d[1]>-1,'clearance '+d[1]);assert(!d[2].length,'broken '+d[2]);
    if(!opened)results.layouts.push([width,theme,k,...d.slice(0,2)]);
   };
   await check();results.slides++;
   if(k==='M1S2'){
    assert(await slide.locator('img[src*="matty"]').isVisible());
    await p.waitForFunction(()=>testAudio.readyState>=1);
    const clock=await p.evaluate(()=>[decodeURIComponent(testAudio.src),testAudio.duration]);
    assert(clock[0].endsWith(s.audio.wav_file)&&Math.abs(clock[1]-require(path.resolve(__dirname,'../..',s.audio.timing_receipt)).duration_seconds)<.01);
    await p.locator('#transcriptBtn').click();
    assert.equal((await p.locator('#transcriptText').innerText()).trim(),s.transcript);
    assert(s.transcript.includes("factory's AI checks the caps on bottles of juice.")&&!s.transcript.includes("special background"));
    await p.locator('#transcriptClose').click();
    await p.locator('#audioPlayBtn').click();await p.waitForFunction(()=>testAudio.currentTime>0.06);
    await p.locator('#audioPlayBtn').click();
   }
   const snap=async(key)=>{if(width!==320&&theme==='light')await p.screenshot({path:out+'/'+key+'-'+width+'.jpg',quality:86})};
   if(['M1S1','M1S2','M3S12','M4S17','M4S19'].includes(k))await snap(k);
   if(s.figure?.role==='original_video'){
    assert(!('watch' in s));assert.equal(await slide.locator('.watch-note').count(),0);
    assert(await slide.locator('video.original-video').isVisible());
    assert(await p.locator('#audioPlayBtn').isDisabled());
    assert.equal((await slide.locator('.figure-caption').textContent()).trim(),s.figure.caption);
    results.recordings++;
   }
   for(const panel of await slide.locator('details.lesson-case').all()){
    const toggle=panel.locator('summary');
    await toggle.evaluate(n=>n.scrollIntoView({block:'center'}));
    await toggle.click();await check(true);results.examples++;
    const kind=await panel.getAttribute('data-kind');
    if(kind==='try'){
     const options=panel.locator('.try-answer');assert.equal(await options.count(),3);
     for(const i of [0,1,2]){
      const button=options.nth(i);await button.evaluate(n=>n.scrollIntoView({block:'center'}));await button.click();
      const msg=await panel.locator('.try-result').textContent();
      assert(msg.startsWith(s.practice.answer===i?'Correct.':'Try again.')&&msg.endsWith(s.practice.options[i][1]),msg);results.practiceAnswers++;
     }
     if(k==='M2S14')await snap('heat-practice');
     const jump=panel.locator('[data-look]');await jump.evaluate(n=>n.scrollIntoView({block:'center'}));
     await jump.click();await p.waitForFunction(t=>testAudio.paused&&Math.abs(testAudio.currentTime-t)<.2&&Math.abs(document.querySelector('.slide.active video').currentTime-t)<.2,s.practice.time);results.reviewJumps++;
    }
    if(kind==='line'){
     const boxes=panel.locator('input');assert.equal(await boxes.count(),4);
     const base=await panel.locator('.line-out span').allTextContents();
     if(k==='M4S16')await snap('placement');
     for(let n=0;n<16;n++){
      const [a,b]=await panel.evaluate((el,n)=>{[...el.querySelectorAll('input')].forEach((i,j)=>{if(i.checked!==!!(n&(1<<j)))i.click()});return [...el.querySelectorAll('.line-out span')].map(x=>x.textContent)},n);
      assert(a.startsWith(n&1?'Continue':'On hold')&&b.startsWith(!(n&8)?'Keep':!(n&2)?'Wait':!(n&4)?'The link':'Send'));results.states++;
     }
     const reset=panel.locator('[data-reset]');await reset.evaluate(n=>n.scrollIntoView({block:'center'}));await reset.click();assert.deepEqual(await panel.locator('.line-out span').allTextContents(),base);
    }
    await toggle.evaluate(n=>n.scrollIntoView({block:'center'}));await toggle.click()
   }
  }catch(e){const msg=[width,theme,k,e.message.slice(0,180)];results.errors.push(msg);if(results.errors.length<9)console.log(msg)}
 }
 await p.close();console.log(width,results.slides,results.errors.length);
}
await browser.close();fs.writeFileSync(out+'/practice.json',JSON.stringify(results,null,1));console.log({...results,layouts:undefined,errors:results.errors.length});if(results.errors.length)process.exitCode=1;
})().catch(e=>{console.error(e);process.exit(1)});
