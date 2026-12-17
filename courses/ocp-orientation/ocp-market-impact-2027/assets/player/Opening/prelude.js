// The LMS session is already open. Enter the deck only after the film, or on resume.
const stage=document.getElementById('opening');
const film=document.getElementById('openingFilm');
const begin=document.getElementById('openingStart');
const leave=document.getElementById('openingContinue');
const issue=document.getElementById('openingError');
const replayOpening=document.getElementById('replayOpening');
const replayHeader=replayOpening.parentElement;
const titleContent=document.querySelector('.slide-hero .hero-content');
let intro=document.getElementById('ocpMotionIntro');
const introTemplate=intro.cloneNode(true);
const playerBody=document.body;
const lessMotion=matchMedia('(prefers-reduced-motion: reduce)').matches;
const address=new URLSearchParams(location.search);
const isReviewSlide=reviewMode && address.has('slide');
const isReturning=currentSlide!==1 || moduleCompleted || getSuspendObject().openingSeen===true;
let isInFilm=false, replaying=false, fadingTimer;
const regularPrev=prevBtn.getAttribute('aria-label'),regularTitle=prevBtn.title;
function allowReplay(){
  // One control, prominent on the title and compact on a completed launch.
  // Keep the teaching slides clear and leave Home available throughout.
  const host=currentSlide===1 ? titleContent : replayHeader;
  if(replayOpening.parentElement!==host)host.append(replayOpening);
  replayOpening.hidden=currentSlide!==1 && currentSlide!==totalSlides;
  prevBtn.disabled=false;
  prevBtn.setAttribute('aria-label',currentSlide===1?'Replay opening film':regularPrev);
  prevBtn.title=currentSlide===1?'Replay opening film (← or Home)':regularTitle;
}
function runTitleAnimation(){
  // The Academy animation removes itself, including on a bookmarked launch.
  // Give each full viewing its own animation and skip button.
  if(!intro.isConnected || intro.classList.contains('is-done')){
    intro.remove();
    intro=introTemplate.cloneNode(true);
    stage.after(intro);
  }
  playerBody.classList.remove('motion-intro-done');
  // Use the Academy lockup, title and animation, with a shorter pace for this short course.
  if(!lessMotion){
    const speed=8000/Number(intro.dataset.durationMs);
    for(const animation of intro.getAnimations({subtree:true}))animation.playbackRate=speed;
  }
  ACADEMY_INTRO_TIMER
}
function enterDeck(animate){
  isInFilm=false;
  stage.inert=true;
  stage.classList.add('leaving');
  fadingTimer=setTimeout(()=>{stage.hidden=true},350);
  playerBody.classList.remove('showing-opening');
  if(animate){
    runTitleAnimation();
  }else{
    if(intro.isConnected)intro.remove();
    playerBody.classList.add('motion-intro-done');
  }
  if(replaying && currentSlide!==1){
    // Commit the move only on handoff. The current bookmark survives closing
    // the film midway, and the title narration loads exactly once.
    goToSlide(1,'backward');
  }else{
    syncSlideVideos(currentSlide,true);
    updateControls();
    loadSlideAudio(currentSlide);
  }
  replaying=false;
}
function finishOpening(){
  if(!isInFilm)return;
  film.pause();
  if(document.fullscreenElement===film)document.exitFullscreen().catch(()=>{});
  const state=getSuspendObject();
  state.openingSeen=true;
  writeSuspendObject(state);
  enterDeck(!replaying || film.ended);
}
function readyForPlay(){
  if(!isInFilm || !film.paused || film.ended || film.error)return;
  film.controls=film.currentTime>0;
  begin.hidden=film.controls;
  stage.classList.add('waiting');
}
function startFilm(){
  if(!isInFilm)return;
  film.controls=true;
  film.play().catch(readyForPlay);
}
function showOpening(replay=false){
  if(isInFilm)return;
  replaying=replay;
  isInFilm=true;
  disarmAutoplayFallback();
  audioPlayer.pause();
  pauseSyncedVideos();
  if(!transcriptPanel.hidden)closeTranscript();
  clearTimeout(fadingTimer);
  issue.hidden=true;
  begin.hidden=true;
  stage.hidden=false;
  stage.inert=false;
  stage.classList.remove('leaving','waiting');
  playerBody.classList.add('showing-opening');
  if(!film.hasAttribute('src') || film.error){
    const captions=film.querySelector('track');
    // Browsers restrict text tracks on file URLs, so local and LMS reviews use the same VTT.
    captions.src=location.protocol==='file:'?captions.dataset.local:captions.dataset.source;
    film.src=film.dataset.source;
    film.load();
  }else{
    film.currentTime=0;
  }
  if(!autoPlayAudio && !reviewMode){
    film.muted=true;
    film.textTracks[0].mode='showing';
  }
  if(!replay && (reviewMode || lessMotion || !autoPlayAudio))readyForPlay();
  else startFilm();
}
replayOpening.addEventListener('click',()=>showOpening(true));
film.addEventListener('playing',()=>{
  begin.hidden=true;
  stage.classList.remove('waiting');
});
film.addEventListener('pause',readyForPlay);
film.addEventListener('ended',finishOpening);
film.addEventListener('error',()=>{
  if(!isInFilm)return;
  stage.classList.add('waiting');
  issue.hidden=false;
  begin.hidden=true;
});
begin.addEventListener('click',startFilm);
leave.addEventListener('click',finishOpening);
// Keep Academy keyboard and swipe shortcuts away from native film controls.
window.addEventListener('keydown',event=>{
  if(isInFilm){
    event.stopPropagation();
    if(event.key==='Escape' && !document.fullscreenElement){film.pause();return}
    if(event.target!==film && !event.target.closest('button') && (event.key===' '||event.key==='Enter')){
      event.preventDefault();
      if(film.paused)startFilm();else film.pause();
    }
  }else if(intro.isConnected && !intro.classList.contains('is-done')){
    event.stopPropagation();
    if(event.key==='Escape')intro.querySelector('#ocpMotionIntroSkip').click();
  }else if(event.key==='Home' && !event.defaultPrevented &&
           !event.altKey && !event.ctrlKey && !event.metaKey && !event.shiftKey &&
           !event.target.closest?.('input,textarea,select,[contenteditable],[role="slider"],audio,video,[data-video-player],.transcript-panel') &&
           !document.querySelector('.lightbox-overlay')){
    event.preventDefault();
    event.stopPropagation();
    if(!event.repeat)showOpening(true);
  }
},true);
for(const kind of ['touchstart','touchend']){
  window.addEventListener(kind,event=>{
    if(isInFilm || (intro.isConnected && !intro.classList.contains('is-done')))event.stopPropagation();
  },{passive:true,capture:true});
}
if(isReturning || isReviewSlide){
  stage.hidden=true;
  enterDeck(false);
}else showOpening();
