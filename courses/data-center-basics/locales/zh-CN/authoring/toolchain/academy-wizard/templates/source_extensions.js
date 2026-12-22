// Functions are hoisted into the maintained module closure, preserving one state owner.
function matchingValues(card, correct) {
  const selects=Array.from(card.querySelectorAll('select[data-prompt-id]'));
  if (!correct && selects.some(s=>!s.value)) return [];
  return selects.map(s=>s.dataset.promptId+'[.]'+(correct?s.dataset.promptId:s.value)).sort();
}
function showScormSaveError(){lmsNote.textContent=videoUiLabels.progress_save_error;lmsNote.hidden=false}
window.addEventListener('academy:scorm-error',showScormSaveError);
if(SCORM.getLastSaveError && SCORM.getLastSaveError()) showScormSaveError();
function matchingFeedback(card, isCorrect) {
  const box=card.querySelector('.quiz-feedback');box.replaceChildren();
  box.classList.remove('correct','incorrect');box.classList.add(isCorrect?'correct':'incorrect');
  const summary=document.createElement('p');summary.textContent=isCorrect?card.dataset.correctFeedback:card.dataset.incorrectFeedback;box.append(summary);
  const pairs=JSON.parse(card.dataset.pairs);const byId=Object.fromEntries(pairs.map(p=>[p.id,p]));
  const list=document.createElement('ul');list.className='matching-results';
  pairs.forEach(pair=>{const selected=card.querySelector('select[data-prompt-id="'+CSS.escape(pair.id)+'"]').value;const li=document.createElement('li');li.textContent=(selected===pair.id?(videoUiLabels.correct+' '):(videoUiLabels.review_label+' '))+pair.prompt+' → '+(byId[selected]?.match||videoUiLabels.no_match);const explain=document.createElement('span');explain.textContent=(selected===pair.id?'':(videoUiLabels.expected_label+' ')+pair.match+'. ')+pair.feedback;li.append(explain);list.append(li)});box.append(list);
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
      result.textContent=(right?"正确的。 ":"再试一次。 ")+button.dataset.explain;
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
      out[0].textContent=local?"本地继续。附近的计算机拥有所需的一切。":"暂停检测。检测计算机已停机，报表服务无法及时检查瓶盖。";
      out[1].textContent=!allowed?"统计数据留在厂内。发送前须获得许可。":!link?"保存统计数据，等待网络连接恢复。":!capacity?"该链接有效。在区域站点等待空间。":"发送区域报告的批准计数。照片留在这里。";
    }
    boxes.forEach(x=>x.addEventListener('change',show));
    panel.querySelector('[data-reset]').addEventListener('click',()=>{boxes.forEach(b=>b.checked=b.defaultChecked);show()});
    show();
  }
});
