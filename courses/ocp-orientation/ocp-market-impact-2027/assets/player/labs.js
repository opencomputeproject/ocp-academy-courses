// All four models are illustrative. Learner actions pause the narrated scene,
// and the player retains the source time, rate and narration preference.
(() => {
  const ink = '#193545', teal = '#08796e', indigo = '#343895', green = '#b7e264';
  const white = '#fff', mint = '#d7efe7', steel = '#76969d', amber = '#b0501c';
  const repeat = (count, draw) => Array.from({length:count}, (_, i) => draw(i)).join('');
  const path = (d, stroke = ink, width = 3, fill = 'none', attrs = '') =>
    `<path d="${d}" fill="${fill}" stroke="${stroke}" stroke-width="${width}" stroke-linecap="round" stroke-linejoin="round" ${attrs}/>`;
  const rect = (x,y,w,h,fill,r=4,stroke='none',sw=2) =>
    `<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="${r}" fill="${fill}" stroke="${stroke}" stroke-width="${sw}"/>`;
  const dot = (x,y,r,fill,stroke='none',sw=2) =>
    `<circle cx="${x}" cy="${y}" r="${r}" fill="${fill}" stroke="${stroke}" stroke-width="${sw}"/>`;
  const label = (x,y,copy,cls='',align='middle') =>
    `<text x="${x}" y="${y}" class="${cls}" text-anchor="${align}">${copy}</text>`;
  const move = (x,y,art) => `<g transform="translate(${x} ${y})">${art}</g>`;
  function drawing(number, description, art) {
    return `<svg viewBox="0 0 800 450" role="img" aria-label="${description}" xmlns="http://www.w3.org/2000/svg">
      <defs>
        <pattern id="lab-grid-${number}" patternUnits="userSpaceOnUse" width="24" height="24">
          <circle cx="12" cy="12" r="1.1" fill="#d9e4e2"/>
        </pattern>
        <linearGradient id="lab-sky-${number}" x1="0" y1="0" x2="0" y2="1">
          <stop stop-color="#fbfcfa"/><stop offset="1" stop-color="#e9f2ef"/>
        </linearGradient>
      </defs>
      <rect width="800" height="450" fill="url(#lab-sky-${number})"/>
      <rect width="800" height="450" fill="url(#lab-grid-${number})"/>${art}
    </svg>`;
  }

  const marketplace = 'https://www.opencompute.org/marketplace/facilities-physical-infrastructure/';
  const rackParts = [
    {
      name:'Frame', audience:'I buy equipment', title:'Will the rack fit?',
      body:'Take the rack drawing to the facilities team. Where will the frame go, and how much working space will it need?',
      product:'Rittal Open Rack Wide', page:'rittal-open-rack-wide-orw-7844683'
    },
    {
      name:'Tray', audience:'I maintain it', title:'Can I reach the back?',
      body:'Trace the tray’s path out of the rack. Ask which connections need to come apart and how much clearance a technician needs.',
      product:'Supermicro MGX 1.2', page:'supermicro-mgx-1-2-rack'
    },
    {
      name:'Power shelf', audience:'I plan power', title:'Which combinations work?',
      body:'Here, two side adapters center a narrower power shelf. Ask the supplier which shelves and adapters the team has tested together.',
      product:'Rittal Open Rack Wide', page:'rittal-open-rack-wide-orw-7844683'
    }
  ];
  function rack(active) {
    const color = i => active === i ? teal : ink;
    const shell = path('M275 101l90 -41h167l-90 41Z',ink,3,'#c7dad9') +
      path('M442 101l90 -41v293l-90 41Z',ink,3,'#65858c') +
      rect(275,101,167,293,'#233e50',4,ink,3) + rect(286,113,145,268,'#102633',1) +
      repeat(17,i=>path(`M280 ${122+i*15}h2M435 ${122+i*15}h2`,'#b7cecf',2)) +
      repeat(8,i=>path(`M${451+i*10} ${107-i*4.55}v263`,'#46646e',3)) +
      repeat(8,i=>move(290,181+22*i+(i>=3?25:0), rect(0,0,137,18,'#b5cccd',2) +
        repeat(13,k=>rect(7+k*8,4,4,10,'#577079',1)) + dot(125,9,3,green))) +
      path('M275 101H442V394H275Z',active===0?green:ink,active===0?6:3);
    const tray = path('M169 309l121 -62h137l-121 62Z',ink,3,active===1?mint:'#b7ccce') +
      path('M306 309l121 -62v22l-121 62Z',ink,3,'#65848d') +
      repeat(4,i=>move(212+i*26,294,path('M0 0l66 -34h16l-66 34Z',teal,2,active===1?green:'#78ae9d'))) +
      rect(169,309,137,24,color(1),2,ink,3) + repeat(9,i=>rect(180+i*10,315,6,12,steel,1)) +
      dot(285,321,4,green);
    const shelf = repeat(2,i=>move(290+105*i,124,
      rect(0,0,32,45,active===2?mint:'#b5cccd',2,color(2)) +
      repeat(3,k=>rect(6,15+6*k,20,3,steel,1)) +
      dot(16,7,2,ink)+dot(16,38,2,ink))) +
      rect(322,124,73,45,color(2),2,ink,2) +
      repeat(4,i=>move(325+17*i,130,rect(0,0,16,33,active===2?green:mint,2) +
        dot(8,12,6.5,ink)+dot(8,12,3,steel)+rect(3,24,10,4,teal,1)));
    const pointers = [
      {x:39,y:105,w:140,line:'M179 130H220L276 157',cx:276,cy:157},
      {x:39,y:246,w:115,line:'M154 271H180L220 300',cx:220,cy:300},
      {x:552,y:170,w:221,line:'M552 195H507L435 147H395',cx:395,cy:147}
    ];
    let art = path('M222 395l139 -62h222l-139 62Z','none',0,'#d1dfdc') +
      `<g class="lab-shell lab-selectable" data-part="0">${shell}</g>` +
      `<g class="lab-shelf lab-selectable" data-part="2">${shelf}</g>` +
      `<clipPath id="tray-slot"><rect x="155" y="246" width="275" height="96"/></clipPath>` +
      `<g clip-path="url(#tray-slot)"><g class="lab-tray lab-selectable" data-part="1">${tray}</g></g>`;
    art += pointers.map(({x,y,w,line,cx,cy},i) =>
      path(line,color(i),3) + dot(cx,cy,6,color(i),white,2) + rect(x,y,w,50,active===i?teal:white,12,color(i),2) +
      label(x+w/2,y+34,rackParts[i].name,active===i?'lab-light':'')).join('');
    art += label(765,414,'Illustrative rack','lab-muted','end');
    const overlays = pointers.map(({x,y,w},i)=>
      `<button class="lab-part" type="button" data-part="${i}" aria-pressed="${active===i}" aria-label="Inspect ${rackParts[i].name.toLowerCase()}" style="left:${x/8}%;top:${y/4.5}%;width:${w/8}%;height:${50/4.5}%"></button>`).join('');
    return drawing(5,'A full-width tray slides out of a wide rack. Matching side adapters center a narrower power shelf above it.',art) + overlays;
  }

  function campus(x,y) {
    const building = path('M0 0l44 -24h97l-44 24Z',ink,3,mint) + path('M97 0l44 -24v85L97 85Z',ink,3,'#90b0b1') +
      rect(0,0,97,85,white,1,ink,3) + repeat(2,j=>repeat(4,i=>rect(10+21*i,13+j*20,13,12,j?steel:teal,1))) +
      rect(65,55,20,28,teal,1) + repeat(4,i=>path(`M${105+i*9} ${5-i*5}v60`,'#57767a',3)) +
      repeat(3,i=>move(37+24*i,-7,path('M0 0l16 -9h15l-16 9Z',steel,2,white)));
    return move(x,y,building);
  }
  function network(broken) {
    const route = broken[0] ? (broken[1] ? -1 : 1) : 0;
    const links = ['M192 224L287 120H519L608 224','M192 224L287 328H519L608 224'];
    let art = '';
    links.forEach((d,i)=>{
      const y = i===0 ? 120 : 328;
      const selected = i===route;
      const shade = broken[i] ? amber : selected ? teal : steel;
      art += path(d,white,19) + path(d,shade,selected?12:6,'none',broken[i]?'stroke-dasharray="9 13"':'');
      if(selected) art += path(d,green,6,'none','class="lab-flow"');
      art += label(400,y+(i?53:-33),`${i?'Backup':'Direct'} · ${broken[i]?'offline':selected?'carrying traffic':'ready'}`);
      if(broken[i]) {
        art += dot(400,y,24,amber,white,4) + path(`M390 ${y-10}l20 20m0 -20l-20 20`,white,5);
      } else {
        art += rect(355,y-20,90,40,selected?teal:ink,7,white,3) +
          repeat(5,j=>rect(367+j*14,y-6,9,12,selected?green:white,2));
      }
    });
    art += path('M143 224H192M608 224H654',route<0?steel:teal,12) +
      dot(192,224,9,ink,white,2) + dot(608,224,9,ink,white,2) +
      campus(17,190) + campus(641,190) + label(89,316,'Site A') + label(710,316,'Site B');
    art += label(400,235,route<0?'No path available':route===0?'Direct route':'Rerouted','lab-hero');
    return drawing(6,'Two sites with a direct and a backup path. ' + (route<0?'Both are offline.':route===0?'Traffic uses the direct path.':'Traffic uses the backup path.'),art);
  }

  function connector(view) {
    const drawingView = view===1, tested = view===2;
    const offset = tested ? 0 : -103;
    const wire = path('M-10 224H211M494 224H810',ink,31) + path('M-10 220H211M494 220H810',steel,8);
    const plug = rect(230,175,115,98,teal,10,ink,3) + rect(210,188,44,72,teal,8,ink,3) +
      repeat(4,i=>path(`M${220+i*9} 197v53`,ink,3)) + rect(316,149,55,150,'#a4dace',7,ink,4) +
      repeat(3,i=>rect(371,174+i*43,69,15,'#edb961',3,ink,3)) +
      rect(282,199,17,50,green,3) + repeat(3,i=>rect(328,175+i*42,30,14,teal,2));
    const socket = rect(467,166,142,116,indigo,12,ink,4) + rect(595,183,62,82,ink,10) +
      repeat(4,i=>path(`M${606+i*12} 193v60`,steel,4)) +
      rect(403,149,78,150,'#b2bcdf',7,ink,4) + repeat(3,i=>rect(404,170+i*43,54,23,ink,3)) +
      repeat(4,i=>rect(503+i*19,185,9,78,'#838fcd',3));
    let art = wire + socket + `<g transform="translate(${offset} 0)"><g class="${tested?'lab-plug':''}">${plug}</g></g>`;
    if(drawingView) {
      art += path('M185 150H71V298H185M71 150l-10 14m10 -14l10 14M71 298l-10 -14m10 14l10 -14',ink,3) +
        path('M380 149H713V299H490M713 149l-10 14m10 -14l10 14M713 299l-10 -14m10 14l10 -14',ink,3) +
        repeat(3,i=>path(`M341 ${181+i*43}H403`,teal,3,'none','stroke-dasharray="6 6"')) +
        label(400,72,'Check size and pin spacing','lab-hero') +
        label(400,369,'Compare electrical ratings, too.');
    } else if(tested) {
      art += label(400,72,'One tested pairing','lab-hero') + dot(400,352,22,teal) +
        path('M389 352l8 8 15 -17',white,5) + label(400,407,'Check both model numbers and revisions.');
    } else {
      art += label(400,72,'Would you trust a photo?','lab-hero') + label(188,369,'New part') + label(521,369,'Existing socket');
    }
    return drawing(7,'Illustrative plug and socket. '+['A photo shows their shapes.','Dimension lines mark the measurements to compare.','The two sample parts fit together.'][view], art);
  }

  // The camera sees the crooked cap at t = 0. Distances encode a simulated
  // travel time from the camera to the gate. Playback is slowed for viewing.
  function factory(remote,slow) {
    const deadline = slow ? 160 : 80;
    const latency = remote ? 120 : 32;
    const diverted = latency <= deadline;
    const bottle = path('M-23 0V-63Q-23 -73 -11 -82V-96H11V-82Q23 -73 23 -63V0Z',ink,3,white) +
      path('M-19 -52Q0 -58 19 -52V-5H-19Z','none',0,'#95d9c6') +
      rect(-19,-44,38,18,teal,1) + rect(-12,-37,24,4,white,1) +
      '<g transform="rotate(-17 0 -97)">' + rect(-17,-108,34,13,'#df843b',3,ink,2) + '</g>';
    const camera = path('M196 161L138 244H254Z','none',0,'#bcf2dc') +
      rect(153,104,86,47,ink,6) + rect(175,148,40,15,teal,3) +
      dot(223,121,6,green) + rect(166,118,35,5,steel,1);
    const branch = path('M548 330L719 221H766',ink,36) +
      path('M548 330L719 221H766',steel,24,'none','stroke-dasharray="1 32"') +
      path('M536 312L711 200H771',teal,4);
    const art = label(196,62,remote?'Remote data center':'On-site computer') +
      label(552,62,`Gate · ${deadline} ms`) +
      path('M255 127H502','#ceddda',11) + path('M255 127H502',teal,6,'none','data-timing-line="" stroke-dasharray="247" stroke-dashoffset="247"') +
      dot(252,127,8,teal) + dot(505,127,8,ink) +
      rect(515,103,74,52,ink,6) + rect(537,156,30,31,steel,4) +
      '<rect data-lamp="" x="526" y="117" width="50" height="23" rx="4" fill="#819399"/>' +
      camera + branch + rect(43,311,729,46,ink,22) + repeat(18,i=>dot(70+i*39.9,334,12,steel)+dot(70+i*39.9,334,4,ink)) +
      path('M66 306H740',teal,5) + path('M57 385H118l-12 -10m12 10l-12 10',steel,4) +
      `<g data-bottle="" transform="translate(196 302)">${bottle}</g>` +
      `<g data-gate="" transform="translate(552 181)">${rect(-7,0,14,102,indigo,6)}</g>` +
      `<text x="400" y="411" text-anchor="middle" class="lab-hero" data-verdict="">Waiting for the image</text>`;
    return {html:drawing(9,`Illustrative bottle inspection with a ${deadline} millisecond gate deadline.`,art),latency,deadline,diverted};
  }
  function runFactory(lab) {
    const {html,latency,deadline,diverted} = factory(lab.choice === 1,lab.slow);
    lab.canvas.innerHTML = html;
    const bottle = lab.canvas.querySelector('[data-bottle]');
    const gate = lab.canvas.querySelector('[data-gate]');
    const wire = lab.canvas.querySelector('[data-timing-line]');
    const lamp = lab.canvas.querySelector('[data-lamp]');
    const verdict = lab.canvas.querySelector('[data-verdict]');
    const start = performance.now();
    lab.feedback.textContent = 'The camera spotted a crooked cap. Will the answer arrive in time?';
    function drawFrame(now) {
      const duration = deadline * 1.57;
      const time = motionEnabled() ? Math.min(duration,(now-start)/20) : duration;
      const answered = time >= latency;
      const passed = time >= deadline;
      const travel = time / deadline;
      const progress = Math.min(1,Math.max(0,(travel-1)/.53));
      const x = Math.min(738,196+356*travel);
      const y = diverted ? 302-109*progress : 302;
      bottle.setAttribute('transform',`translate(${x} ${y})`);
      wire.setAttribute('stroke-dashoffset',String(247*(1-Math.min(1,time/latency))));
      lamp.setAttribute('fill',answered?(diverted?green:'#ffab59'):'#819399');
      const angle = diverted ? -56*Math.min(1,Math.max(0,(travel-.65)*4)) : -90;
      gate.setAttribute('transform',`translate(552 181) rotate(${angle})`);
      verdict.textContent = passed ? (diverted?'Diverted in time':'Missed the gate') :
        answered ? `Answer at ${latency} ms` : `${Math.floor(time)} ms`;
      if(time < duration) {
        lab.animation = requestAnimationFrame(drawFrame);
        return;
      }
      const next = lab.choice===0
        ? 'The night shift has no technician on site. Who can keep the computer running?'
        : diverted ? 'The remote answer arrived in time, but the line is now moving at half speed. Is that tradeoff worth it?'
                   : 'Try moving the computer closer, or slow the conveyor and run the same inspection again.';
      lab.feedback.innerHTML = `<strong>${latency} ms to answer · ${deadline} ms available</strong>
        <p>${diverted?'The gate diverted the bottle.':'The bottle passed the gate before the answer arrived.'} ${next}</p>`;
      lab.canvas.querySelector('svg').setAttribute('aria-label',lab.feedback.textContent);
    }
    drawFrame(start);
  }

  const definitions = {
    5: {
      title:'Whose drawing is this?',
      hint:'Choose a role, then explore the parts of a rack.',
      choices:rackParts.map(part=>part.audience),
      show(lab) {
        const {title,body,product,page} = rackParts[lab.choice];
        lab.canvas.innerHTML = rack(lab.choice);
        lab.feedback.innerHTML = `<strong>${title}</strong><p>${body}</p>
          <p>See a rack in the OCP Marketplace and follow its link to the approved contribution.</p>
          <a class="lab-listing" target="_blank" rel="noopener" href="${marketplace}${page}/"
             aria-label="${product} in the OCP Marketplace (opens in a new tab)">${product}
             <svg viewBox="0 0 24 24" aria-hidden="true">${path('M14 4h6v6M20 4L10 14M10 5H5v14h14v-5','currentColor',2)}</svg>
          </a>`;
      }
    },
    6: {
      title:'What if a link goes down?',
      hint:'Interrupt a route between two sites. See what happens when the other route is available.',
      choices:['Cut direct link','Cut backup link'],
      show(lab) {
        lab.broken[lab.choice] = !lab.broken[lab.choice];
        const [direct,backup] = lab.broken;
        lab.controls.forEach((button,i)=>{
          button.textContent = `${lab.broken[i]?'Restore':'Cut'} ${i?'backup':'direct'} link`;
          button.removeAttribute('aria-pressed');
        });
        lab.canvas.innerHTML = network(lab.broken);
        const note = direct && backup ? 'Both routes are down. Restore either link to reconnect the sites.'
          : direct ? 'Traffic takes the backup route. Would that path have enough capacity for the training job?'
          : backup ? 'The direct route still works. What happens if the two fiber routes share a trench and both fail?'
          : 'The direct route carries traffic again. The backup is ready if it’s needed.';
        lab.feedback.innerHTML = `<p>${note}</p><p>This example assumes automatic rerouting and two available routes at the start.</p>`;
      }
    },
    7: {
      title:'What would you request first?',
      hint:'Compare what each piece of evidence tells you about a second supplier’s part.',
      choices:['Photo','Interface drawing','Test record'],
      show(lab) {
        const evidence = [
          ['It looks familiar.','A photo shows the shape. Can you verify the dimensions or the electrical requirements from the image?'],
          ['The drawings agree.','The dimensions, pin spacing and electrical ratings match in this example. Check whether anyone has tested these exact parts together.'],
          ['This pair passed.','The sample report covers these two revisions under the stated conditions. Compare those conditions with your installation before placing an order.']
        ];
        lab.canvas.innerHTML = connector(lab.choice);
        const [title,body] = evidence[lab.choice];
        lab.feedback.innerHTML = `<strong>${title}</strong><p>${body}</p>`;
      }
    },
    9: {
      title:'Can you catch the bottle?',
      hint:'Choose where to inspect the cap. These timings are illustrative, shown in slow motion.',
      choices:['On site','Remote data center'],
      show:runFactory
    }
  };

  let active = null;
  function restore(resume) {
    if(!active) return;
    const lab = active;
    active = null;
    cancelAnimationFrame(lab.animation);
    lab.frame.hidden = true;
    lab.back.hidden = true;
    lab.canvas.replaceChildren();
    lab.panel.hidden = false;
    if(lab.caption) lab.caption.hidden = false;
    lab.feedback.replaceChildren();
    lab.broken = [false,false];
    lab.slow = false;
    lab.controls.forEach((button,i)=>{
      button.textContent = lab.spec.choices[i];
      if(lab.number!==6) button.setAttribute('aria-pressed','false');
    });
    if(lab.extras) lab.extras.forEach(button=>button.hidden=true);
    if(resume && currentSlide===lab.number) {
      lab.controls[lab.choice].focus({preventScroll:true});
      if(lab.playing && !audioPlayer.ended) attemptAudioPlayback();
    }
  }
  function choose(lab,index) {
    if(currentSlide!==lab.number) return;
    if(active!==lab) {
      restore(false);
      active = lab;
      lab.playing = !audioPlayer.paused && !audioPlayer.ended;
      disarmAutoplayFallback();
      audioPlayer.pause();
      setAudioPlaying(false);
      lab.panel.hidden = true;
      if(lab.caption) lab.caption.hidden = true;
      lab.frame.hidden = false;
      lab.back.hidden = false;
      lab.back.querySelector('span').textContent = lab.playing ? 'Resume video' : 'Back to video';
    }
    cancelAnimationFrame(lab.animation);
    lab.choice = index;
    lab.controls.forEach((button,i)=>button.setAttribute('aria-pressed',String(index===i)));
    if(lab.extras) lab.extras.forEach(button=>button.hidden=false);
    lab.spec.show(lab);
    // On phones the controls can be scrolled below the figure.
    const area = lab.frame.getBoundingClientRect();
    if(area.top < 55) lab.frame.scrollIntoView({block:'center',behavior:'instant'});
  }

  function mount(number, spec) {
    const side = document.querySelector(`.market-activity[data-activity="${number}"]`);
    const wrap = side?.closest('.market-layout')?.querySelector('.figure-wrap');
    const panel = wrap?.querySelector('.figure-panel');
    if(!side || !panel) return;
    const frame = document.createElement('div');
    frame.className = 'lab-frame';
    frame.hidden = true;
    frame.innerHTML = `<div class="lab-canvas" id="lab-canvas-${number}"></div>`;
    const back = document.createElement('button');
    back.type = 'button';
    back.className = 'lab-back';
    back.hidden = true;
    back.innerHTML = `<svg viewBox="0 0 24 24" aria-hidden="true">${path('M10 5L3 12l7 7M4 12h17','currentColor',2.3)}</svg><span>Back to video</span>`;
    wrap.append(frame,back);
    side.innerHTML = `<h3 id="activity${number}">${spec.title}</h3>
      <p class="lab-instructions">${spec.hint}</p>
      <div class="market-options lab-controls">${spec.choices.map(copy=>
        `<button type="button" aria-controls="lab-canvas-${number}" ${number===6?'':'aria-pressed="false"'}>${copy}</button>`).join('')}</div>
      <div class="lab-feedback" role="status" aria-live="polite"></div>`;
    const controls = Array.from(side.querySelectorAll('button'));
    const lab = {
      number, spec, frame, panel, back, controls, broken:[false,false], slow:false,
      caption:wrap.querySelector('.figure-caption'),canvas:frame.firstElementChild,
      feedback:side.querySelector('.lab-feedback')
    };
    controls.forEach((button,i)=>button.addEventListener('click',()=>choose(lab,i)));
    back.addEventListener('click',()=>restore(true));
    if(number===5) {
      frame.addEventListener('click',event=>{
        const part = event.target.closest('[data-part]');
        if(!part) return;
        const index = Number(part.dataset.part);
        choose(lab,index);
        if(part.tagName==='BUTTON') frame.querySelector(`button[data-part="${index}"]`).focus({preventScroll:true});
      });
    }
    if(number===9) {
      const slow = document.createElement('button');
      const replay = document.createElement('button');
      lab.extras = [slow,replay];
      lab.extras.forEach(button=>{
        button.type='button';
        button.hidden=true;
        button.className='lab-secondary';
        side.querySelector('.lab-controls').append(button);
      });
      replay.textContent = 'Replay';
      replay.addEventListener('click',()=>choose(lab,lab.choice));
      const speedLabel = ()=>{ slow.textContent = lab.slow ? 'Restore normal speed' : 'Try half speed'; };
      speedLabel();
      slow.addEventListener('click',()=>{
        lab.slow=!lab.slow;
        speedLabel();
        choose(lab,lab.choice);
      });
      controls.forEach(button=>button.addEventListener('click',speedLabel));
    }
  }
  for(const [number,spec] of Object.entries(definitions)) mount(Number(number),spec);
  window.addEventListener('academy:slide',()=>restore(false));
  audioPlayer.addEventListener('play',()=>{ if(!audioPlayer.paused) restore(false); });
  audioPlayer.addEventListener('seeking',()=>{ if(active && !audioPlayer.paused) restore(false); });
})();
