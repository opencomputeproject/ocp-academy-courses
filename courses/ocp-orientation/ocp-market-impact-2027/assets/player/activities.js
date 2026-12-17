// Course-specific activities share the Academy player's audio clock.
const marketData = MARKET_ACTIVITY_DATA;
function marketStillTime(video) {
  const lastFrame = video.duration - 1 / 24;
  if (audioPlayer.ended) return lastFrame;
  if (currentSlide !== 3) {
    const chosen = document.querySelector('[data-activity="'+currentSlide+'"] [data-option][aria-pressed="true"]');
    const stop = chosen && marketData[currentSlide]?.options[chosen.dataset.option]?.look_at;
    return stop ?? lastFrame;
  }
  if (!document.querySelector('.prediction-result').hidden) {
    return audioPlayer.currentTime >= marketData[3].horizon_at ? lastFrame : marketData[3].reveal_at;
  }
  return marketData[3].pause_at;
}
const projectStore = 'ocp:market-impact-2027:project';
let projectIndex = null;
const invitationStore = projectStore + ':invitation';
const topProjects = new Map(marketData[12].projects.map(item=>[item.key,item]));
const projectTiles = [...document.querySelectorAll('.project-tile')];
let featuredKey = marketData[12].projects[0].key;
const symbols = {
  network:'M9 3h6v5H9zM2 16h7v5H2zM15 16h7v5h-7zM12 8v4M5.5 16v-4h13v4',
  cooling:'M12 2C10 6 5 11 5 15a7 7 0 0 0 14 0c0-4-5-9-7-13ZM8.5 15a3.5 3.5 0 0 0 3.5 3.5',
  facility:'M2 21V8h12v13m0-11h8v11H2ZM5 8V4h6v4m-5 4h1m3 0h1m-5 4h1m3 0h1m6-2h2m-2 3h2',
  rack:'M4 2h16v20H4zM4 7h16M4 17h16M13 9l-3 4h4l-2 2M7 4.5h2M7 19.5h2',
  server:'M3 4h18v6H3zM3 14h18v6H3zM6 7h1m3 0h1M6 17h1m3 0h1m5-10h2m-2 10h2',
  storage:'M4 6a8 3.5 0 1 0 16 0a8 3.5 0 1 0-16 0ZM4 6v12c0 4.5 16 4.5 16 0V6M4 12c0 4.5 16 4.5 16 0',
  management:'M2 4h20v13H2zM9 21h6m-3-4v4M5 11h3l2-4 3 7 2-4h4',
  firmware:'M5 5h14v14H5zM9 2v3m6-3v3M9 19v3m6-3v3M2 9h3m-3 6h3m14-6h3m-3 6h3M10 9l-3 3 3 3m4-6 3 3-3 3',
  time:'M21 12a9 9 0 1 1-18 0 9 9 0 1 1 18 0ZM12 6v6l4 2',
  ai:'M4 5h4v4H4zM4 15h4v4H4zM16 10h5v5h-5zM8 7l8 5m-8 5 8-5M3 12H1m21-5a6 6 0 0 0-6-5',
  security:'M4 5l8-3 8 3v6c0 5-4 9-8 11-4-2-8-6-8-11zM8 12l3 3 5-6',
  sustainability:'M5 18C1 7 10 6 21 3c0 10-3 18-14 17M3 22l13-13m-6 6v-4m0 4h4'
};
function paintTile(tile,key){
  const item=topProjects.get(key);
  tile.dataset.project=key;
  tile.innerHTML='<svg width="23" height="23" viewBox="0 0 24 24" aria-hidden="true" focusable="false" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="'+symbols[key]+'"/></svg><span></span>';
  tile.lastElementChild.textContent=item.label;
}
function showInvitation(key,remember=false){
  const item=topProjects.get(key);
  if(!item)return;
  if(key!==featuredKey){
    const tile=projectTiles.find(node=>node.dataset.project===key);
    if(!tile)return;
    paintTile(tile,featuredKey);
    featuredKey=key;
  }
  document.getElementById('project-heading').textContent=item.label;
  document.getElementById('project-question').textContent=item.question;
  const projectLink=document.getElementById('project-link');
  projectLink.href=item.url;
  projectLink.setAttribute('aria-label','Explore this project: '+item.label+' (opens in a new tab)');
  if(remember)try{localStorage.setItem(invitationStore,JSON.stringify([key,...projectTiles.map(b=>b.dataset.project)]))}catch(_){}
}
for(const tile of projectTiles){
  paintTile(tile,tile.dataset.project);
  tile.addEventListener('click',event=>{
    showInvitation(tile.dataset.project,true);
    const card=document.getElementById('invitation-detail');
    if(card.getBoundingClientRect().top<70 || event.detail===0){
      if(event.detail===0)document.getElementById('project-link').focus({preventScroll:true});
      card.scrollIntoView({block:'center',behavior:'instant'});
    }
  });
}
try {
  const stored = localStorage.getItem(projectStore);
  // Earlier editions used index 2 for a different project.
  if (stored === 'energy') projectIndex = 2;
  else if (stored !== null && /^[013]$/.test(stored)) projectIndex = Number(stored);
} catch (_) {}
function seekNarratedScene(number, time) {
  const seek = () => {
    if (currentSlide === number && Number.isFinite(audioPlayer.duration)) {
      audioPlayer.currentTime = Math.min(time, audioPlayer.duration);
    }
  };
  if (audioPlayer.readyState >= 1) seek();
  else audioPlayer.addEventListener('loadedmetadata', seek, {once:true});
}
function chooseOption(area, index, restoring=false) {
  const number = Number(area.dataset.activity);
  const item = marketData[number].options[index];
  area.querySelectorAll('[data-option]').forEach((button,i)=>button.setAttribute('aria-pressed',String(i===index)));
  const result = area.querySelector('.activity-result');
  result.hidden = false;
  result.querySelector('p').textContent = item.text;
  const link = result.querySelector('a');
  link.hidden = !item.url;
  if (item.url) { link.href=item.url; link.textContent=item.action; }
  result.querySelectorAll('.topic-related').forEach(node=>node.remove());
  for (const entry of item.related || []) {
    const extra = document.createElement('a');
    extra.className = 'topic-related';
    extra.target = '_blank';
    extra.rel = 'noopener';
    extra.href = entry.url;
    extra.textContent = entry.label;
    result.append(extra);
  }
  if (!restoring && item.listen_at != null && currentSlide === number) {
    seekNarratedScene(number, audioPlayer.paused ? item.look_at : item.listen_at);
  }
  if (number === 10) {
    projectIndex = index;
    showInvitation(item.featured,!restoring);
    try { localStorage.setItem(projectStore,index === 2 ? 'energy' : String(index)); } catch (_) {}
  }
}
document.querySelectorAll('[data-option]').forEach(button=>{
  button.addEventListener('click',()=>chooseOption(button.closest('[data-activity]'),Number(button.dataset.option)));
});
if (projectIndex !== null) chooseOption(document.querySelector('[data-activity="10"]'),projectIndex,true);

try {
  const order=JSON.parse(localStorage.getItem(invitationStore));
  if(Array.isArray(order) && order.length===topProjects.size && new Set(order).size===topProjects.size && order.every(key=>topProjects.has(key))){
    featuredKey=order[0];
    projectTiles.forEach((tile,i)=>paintTile(tile,order[i+1]));
  }
} catch(_){}
showInvitation(featuredKey);

const forecastBox=document.querySelector('[data-activity="3"]');
const guess=forecastBox.querySelector('input');
const output=forecastBox.querySelector('output');
const waitPoint=marketData[3].pause_at;
let predictionDone=false;
let waiting=false;
let lastNarrationTime=0;
const response=forecastBox.querySelector('.prediction-result');
const chartPanel=forecastBox.closest('.market-layout').querySelector('.figure-panel');
chartPanel.insertAdjacentHTML('beforeend',`<svg aria-hidden="true" class="forecast-overlay" viewBox="0 0 960 540" style="display:none">
  <rect class="forecast-marker" x="800" y="285.5" width="74" height="142.5" rx="3" fill="#ffcb8130" stroke="#ffcb81" stroke-width="3" stroke-dasharray="7 4"/>
  <text x="837" y="472" text-anchor="middle" fill="#ffcb81" font-size="24" font-weight="700">You</text>
</svg>`);
let compareEstimate = false;
function drawEstimate() {
  if(currentSlide!==3)return;
  const value = Number(guess.value);
  const height = value * .285;
  document.querySelectorAll('.forecast-overlay').forEach(layer=>{
    const video = layer.parentElement.querySelector('video');
    const visible = compareEstimate && video.currentTime>=29 && video.currentTime<52.7;
    layer.style.display = visible ? 'block' : 'none';
    if(!visible)return;
    const rect = layer.querySelector('rect');
    rect.setAttribute('height',height);
    rect.setAttribute('y',428-height);
    const panelBox=layer.parentElement.getBoundingClientRect();
    const videoBox=video.getBoundingClientRect();
    Object.assign(layer.style,{
      left: videoBox.left-panelBox.left+'px',top:videoBox.top-panelBox.top+'px',
      width:videoBox.width+'px',height:videoBox.height+'px'
    });
  });
}
new ResizeObserver(drawEstimate).observe(chartPanel);
document.addEventListener('timeupdate',event=>{
  if(currentSlide===3 && event.target.tagName==='VIDEO')drawEstimate();
},true);
guess.addEventListener('input',()=>{
  output.textContent='$'+guess.value+'B';
  guess.setAttribute('aria-valuetext',guess.value+' billion dollars');
  compareEstimate = true;
  if(audioPlayer.currentTime<29 || audioPlayer.currentTime>waitPoint+.4){
    waiting = !audioPlayer.paused;
    audioPlayer.pause();
    setAudioPlaying(false);
    seekNarratedScene(3,waitPoint);
  }
  drawEstimate();
});
function resetForecast() {
  predictionDone=false; waiting=false; lastNarrationTime=0;
  compareEstimate=false;
  drawEstimate();
  forecastBox.querySelector('.guess-controls').hidden=false;
  response.hidden=true;
  forecastBox.querySelector('.extra-forecast').open=false;
}
forecastBox.querySelectorAll('[data-reveal]').forEach(button=>{
  button.addEventListener('click',()=>{
    const shouldPlay=waiting;
    compareEstimate=button.dataset.reveal==='guess';
    predictionDone=true;waiting=false;
    response.hidden=false;
    const preface=button.dataset.reveal==='guess'?'Your estimate was $'+guess.value+'B. ':'';
    response.textContent=preface+'IDC’s new forecast was about $800B for 2029, roughly 2.7 times its prior $295B estimate.';
    forecastBox.querySelector('.guess-controls').hidden=true;
    response.focus({preventScroll:true});
    drawEstimate();
    if (shouldPlay) attemptAudioPlayback();
    else if (audioPlayer.currentTime < (audioPlayer.paused ? marketData[3].reveal_at : waitPoint)) {
      seekNarratedScene(3, audioPlayer.paused ? marketData[3].reveal_at : waitPoint);
    }
    if (!motionEnabled()) alignSyncedVideos(true);
  });
});
window.addEventListener('academy:slide',e=>{if(e.detail===3) resetForecast();});
audioPlayer.addEventListener('timeupdate',()=>{
  if(currentSlide!==3)return;
  const now=audioPlayer.currentTime;
  if(!predictionDone && !waiting && !audioPlayer.paused && !audioPlayer.seeking && lastNarrationTime<waitPoint && now>=waitPoint && now<waitPoint+.9) {
    waiting=true;
    compareEstimate=true;
    audioPlayer.pause();
    audioPlayer.currentTime=waitPoint;
    setAudioPlaying(false);
    drawEstimate();
    document.querySelector('.lightbox-overlay')?.click();
    guess.focus({preventScroll:true});
    forecastBox.scrollIntoView({block:'nearest',behavior:'instant'});
  }
  if(now<.2 && lastNarrationTime>waitPoint && !waiting)resetForecast();
  lastNarrationTime=now;
});
audioPlayer.addEventListener('play',()=>{
  if(currentSlide===3 && waiting) {
    waiting=false;predictionDone=true;
    forecastBox.querySelector('.guess-controls').hidden=true;
    response.textContent='IDC projected about $800B for 2029.';response.hidden=false;
  }
});
