// Functions are hoisted into the maintained module closure, preserving one state owner.
function matchingValues(card, correct) {
  const selects=Array.from(card.querySelectorAll('select[data-prompt-id]'));
  if (!correct && selects.some(s=>!s.value)) return [];
  return selects.map(s=>s.dataset.promptId+'[.]'+(correct?s.dataset.promptId:s.value)).sort();
}
function showScormSaveError(){lmsNote.textContent='Progress could not be saved. Keep this window open and contact your LMS support team before leaving.';lmsNote.hidden=false}
window.addEventListener('academy:scorm-error',showScormSaveError);
if(SCORM.getLastSaveError && SCORM.getLastSaveError()) showScormSaveError();
function matchingFeedback(card, isCorrect) {
  const box=card.querySelector('.quiz-feedback');box.replaceChildren();
  box.classList.remove('correct','incorrect');box.classList.add(isCorrect?'correct':'incorrect');
  const summary=document.createElement('p');summary.textContent=isCorrect?card.dataset.correctFeedback:card.dataset.incorrectFeedback;box.append(summary);
  const pairs=JSON.parse(card.dataset.pairs);const byId=Object.fromEntries(pairs.map(p=>[p.id,p]));
  const list=document.createElement('ul');list.className='matching-results';
  pairs.forEach(pair=>{const selected=card.querySelector('select[data-prompt-id="'+CSS.escape(pair.id)+'"]').value;const li=document.createElement('li');li.textContent=(selected===pair.id?'Correct: ':'Review: ')+pair.prompt+' → '+(byId[selected]?.match||'No match');const explain=document.createElement('span');explain.textContent=(selected===pair.id?'':'Expected: '+pair.match+'. ')+pair.feedback;li.append(explain);list.append(li)});box.append(list);
}
if(inLMS&&SCORM.requestChoice){
  document.querySelectorAll('a.next-module-link[href]').forEach(link=>{
    const match=link.getAttribute('href').match(/^module(\d+)\.html$/);if(!match)return;
    if(!SCORM.canChoose('ITEM_MODULE'+match[1])){link.hidden=true;const note=document.createElement('p');note.className='lms-next-instruction';note.textContent='Open Module '+match[1]+' using your LMS course navigation.';link.parentElement.append(note)}
  });
}

// Use standard disclosure controls. Nothing in this section reads or writes SCORM state.
document.querySelectorAll('.lesson-case').forEach(panel=>{
  const slide=panel.closest('.slide');
  panel.addEventListener('toggle',()=>{
    if(!panel.open||!slide.classList.contains('active'))return;
    if(!audioPlayer.paused)audioPlayer.pause();
    slide.querySelectorAll('video.original-video').forEach(v=>v.pause());
    const limit=document.querySelector('.controls').getBoundingClientRect().top;
    const r=panel.getBoundingClientRect();
    if(r.bottom>limit-12)slide.scrollTop+=Math.max(0,r.top-96);
  });
  if(panel.dataset.kind==='try'){
    const choices=panel.querySelectorAll('.try-answer'),result=panel.querySelector('.try-result');
    choices.forEach(button=>button.addEventListener('click',()=>{
      choices.forEach(x=>x.setAttribute('aria-pressed',String(x===button)));
      const right=button.dataset.right==='true';
      result.classList.toggle('right',right);
      result.textContent=(right?'Correct. ':'Try again. ')+button.dataset.explain;
      const limit=document.querySelector('.controls').getBoundingClientRect().top;
      const r=result.getBoundingClientRect();
      if(r.bottom>limit-20)slide.scrollTop+=r.bottom-limit+29;
    }));
    const jump=panel.querySelector('[data-look]');
    jump.addEventListener('click',()=>{
      const t=Number(jump.dataset.look);
      audioPlayer.pause();
      const locate=()=>{
        if(!slide.classList.contains('active'))return;
        if(!motionEnabled())motionOptIn=true;
        audioPlayer.currentTime=t;alignSyncedVideos(true);updateTeachingVideoControls();
      };
      if(audioPlayer.readyState>=1)locate();else audioPlayer.addEventListener('loadedmetadata',locate,{once:true});
      const target=slide.querySelector('.figure-panel');
      const rect=target.getBoundingClientRect();
      slide.scrollTop+=rect.top-86;
      target.querySelector('[data-video-toggle]')?.focus({preventScroll:true});
    });
  }
  if(panel.dataset.kind==='line'){
    const boxes=[...panel.querySelectorAll('input')],out=panel.querySelectorAll('.line-out span');
    function show(){
      const [local,link,capacity,allowed]=boxes.map(x=>x.checked);
      out[0].textContent=local?'Continue locally. The nearby computer has everything it needs.':'On hold. The inspection computer is down. The reporting service cannot check caps in time.';
      out[1].textContent=!allowed?'Keep counts on site. Permission is required to send them.':!link?'Wait for the internet connection. Keep the counts for later.':!capacity?'The link works. Wait for space at the regional site.':'Send the approved counts for the regional report. The pictures stay here.';
    }
    boxes.forEach(x=>x.addEventListener('change',show));
    panel.querySelector('[data-reset]').addEventListener('click',()=>{boxes.forEach(b=>b.checked=b.defaultChecked);show()});
    show();
  }
});
