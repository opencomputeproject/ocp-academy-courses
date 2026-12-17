// Word-timed motion design. The source time of the voiceover controls each transition.
const fs = require('node:fs');
const path = require('node:path');
const {spawn,execFileSync} = require('node:child_process');
const {once} = require('node:events');
const {createCanvas,GlobalFonts,ImageData} = require('@napi-rs/canvas');
const root=path.resolve(__dirname,'..');
const figures=path.resolve(root,'../figures');
const media=path.join(root,'Scenes');
const ff=process.env.FFMPEG_BIN || execFileSync('python3',['-c','import imageio_ffmpeg;print(imageio_ffmpeg.get_ffmpeg_exe())'],{encoding:'utf8'}).trim();
const font=process.env.INTER_FONT;
if (!font || !fs.existsSync(font)) throw new Error('Set INTER_FONT to the variable Inter font file.');
GlobalFonts.registerFromPath(font,'Inter');
GlobalFonts.registerFromPath(path.resolve(figures,'../assets/fonts/open-sans.ttf'),'OCP Sans');
const width=1920, height=1080, fps=24;
const canvas=createCanvas(width,height);
const ctx=canvas.getContext('2d');
const lime='#b0e872',ice='#90deff',snow='#f3fbff',steel='#acc1d6',amber='#ffcb81',ink='#081628';
const phases = new Map();
let t=0;
const clamp=x=>Math.max(0,Math.min(1,x));
function smooth(x){const p=clamp(x);return p*p*(3-2*p)}
const cue=(start,d=.65)=>smooth((t-start)/d);
const hash=i=>{const n=Math.sin(i*2047.91+6.27)*43758.5453;return n-Math.floor(n)};
const lerp=(a,b,p)=>a+(b-a)*p;
const pad=n=>String(n).padStart(2,'0');
function layer(opacity,draw){
  if(opacity<=.001)return;
  ctx.save();ctx.globalAlpha*=clamp(opacity);draw();ctx.restore();
}
function pos(x,y,scale,draw){
  ctx.save();ctx.translate(x,y);ctx.scale(scale,scale);draw();ctx.restore();
}
function line(coordinates,color,w=2){
  ctx.beginPath();ctx.moveTo(...coordinates[0]);
  for(let n=1;n<coordinates.length;n++)ctx.lineTo(...coordinates[n]);
  ctx.strokeStyle=color;ctx.lineWidth=w;ctx.stroke();
}
function circle(x,y,r,fill){
  ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.fillStyle=fill;ctx.fill();
}
function rect(x,y,w,h,fill,r=0,stroke){
  ctx.beginPath();ctx.roundRect(x,y,w,h,r);ctx.fillStyle=fill;ctx.fill();
  if(stroke){ctx.strokeStyle=stroke;ctx.lineWidth=1.5;ctx.stroke();}
}
function text(s,x,y,size,fill=snow,weight=580,align='left',max=880){
  weight=Math.round(weight/100)*100;
  ctx.font=weight+' '+size+'px Inter';
  const extent=ctx.measureText(s).width;
  if(extent>max)ctx.font=weight+' '+(size*max/extent)+'px Inter';
  ctx.textAlign=align;ctx.textBaseline='middle';ctx.fillStyle=fill;ctx.fillText(s,x,y);
  if(!phases.has(s)&&ctx.globalAlpha>.15)phases.set(s,t);
}
function dot(x,y,r,col){
  circle(x,y,4*r,col+'0b');circle(x,y,2*r,col+'20');circle(x,y,r,col);
}
function glow(x,y,r,col){
  let g=ctx.createRadialGradient(x,y,0,x,y,r);g.addColorStop(0,col+'39');g.addColorStop(1,col+'00');
  ctx.fillStyle=g;ctx.fillRect(x-r,y-r,r*2,r*2);
}
function background(){
  let g=ctx.createLinearGradient(0,0,910,540);
  g.addColorStop(0,'#081523');g.addColorStop(.64,'#102740');g.addColorStop(1,'#060d1f');
  ctx.fillStyle=g;ctx.fillRect(0,0,960,540);glow(740,255,360,'#185790');
  for(let i=0;i<185;i++){
    const x=(hash(i)*960+t*1.45)%960,y=hash(i+500)*540;
    circle(x,y,.48+hash(i+11)*.85,'#9ecbff48');
  }
}
function metric(start,tag,count,lines,tint=lime){
  const u=cue(start,.6);
  layer(u,()=>pos(61,16*(1-u),1,()=>{
    text(tag,0,111,21,ice,600);
    text(count,-6,226,120,tint,640,'left',450);
    lines.forEach((label,i)=>text(label,0,333+46*i,36,snow,550,'left',445));
  }));
}
function globe(x,y,r,scale=1){
  // Longitude and latitude are projected from the rotating unit sphere.
  const spin=t*.12;
  pos(x,y,scale,()=>{
    glow(0,0,r*1.6,'#45a8dc');
    for(let i=0;i<820;i++){
      const lat=Math.asin((i+.5)/410-1),a=i*2.39996+spin;
      const z=Math.cos(lat)*Math.cos(a);
      const dx=r*Math.cos(lat)*Math.sin(a),dy=r*Math.sin(lat);
      circle(dx,dy,z>0?1.4+.7*z:.75,z>0?'#93d8ff9f':'#8dbce84a');
      if(i%23===0&&z>0)dot(dx,dy,2.5,lime);
    }
    for(let j=0;j<5;j++){
      const a=spin*.35+j*1.27;
      const at=u=>[r*1.17*Math.cos(u)*Math.cos(a)-r*.48*Math.sin(u)*Math.sin(a),r*1.17*Math.cos(u)*Math.sin(a)+r*.48*Math.sin(u)*Math.cos(a)];
      const theta=t*.48+j*1.8;
      line(Array.from({length:96},(_,i)=>at(theta-2.5+i*2.5/95)),j%2?'#adf8c363':'#a4d2ff5a',1.3);
      dot(...at(theta),3,j%2?lime:ice);
    }
  });
}
function rack(x,y,scale,rows=13){
  pos(x,y,scale,()=>{
    rect(-70,-143,140,288,'#14283e',7,'#a5cbea');
    for(let k=0;k<rows;k++){
      const y=-130+k*20;
      rect(-60,y,120,16,'#284965',2,'#668aa5');
      for(let g=0;g<10;g++)rect(-54+g*8,y+4,4,8,'#07172b',1);
      dot(46,y+8,1.9,(Math.floor(t*3)+k)%4===0?ice:lime);
    }
    for(const dx of [-66,66])line([[dx,-138],[dx,139]],'#6a91b2',2);
  });
}
function signal(x0,y0,x1,y1,offset=0){
  line([[x0,y0],[x1,y1]],'#5aa4d4',2);
  for(let i=0;i<4;i++){
    const k=((t+offset)*.4+i/4)%1;
    dot(lerp(x0,x1,k),lerp(y0,y1,k),3.3,lime);
  }
}
function drop(x,y,k){
  pos(x,y,k,()=>{
    const grad=ctx.createLinearGradient(-50,-60,50,90);
    grad.addColorStop(0,'#99edff');grad.addColorStop(1,'#347fa0');
    ctx.beginPath();ctx.moveTo(0,-79);ctx.bezierCurveTo(-18,-35,-59,-9,-59,24);ctx.bezierCurveTo(-59,105,59,105,59,24);ctx.bezierCurveTo(59,-9,18,-35,0,-79);
    ctx.fillStyle=grad;ctx.fill();ctx.strokeStyle=ice;ctx.lineWidth=2;ctx.stroke();
    ctx.beginPath();ctx.arc(0,23,42,.65,2.9);ctx.strokeStyle='#cffaff';ctx.lineWidth=4;ctx.stroke();
  });
}
function learning(){
  if(t<8.36){
    layer(1-cue(7.65,.36),()=>{
      globe(732,260,158);
      layer(1-cue(4.36,.34),()=>metric(-.6,'OCP ACADEMY   /   2026','7,000+',['people joined','in 2026']));
      layer(cue(4.7,.36),()=>metric(4.59,'DECEMBER 2026','8,300+',['registered users','in total'],ice));
    });
  }
  if(t>=7.89&&t<13.16)layer(cue(8.01,.29)*(1-cue(12.5,.33)),()=>{
    text('23 of 51',52,190,84,lime,620);
    text('course series in',56,282,34);
    text('multiple languages',56,330,34);
    for(let i=0;i<51;i++){
      const x=487+i%9*46,y=119+Math.floor(i/9)*53;
      const p=cue(8.1+i*.052,.61);
      const tint=i<23?lime:ice;
      rect(x,y,31,39,'#12324c',4,'#42617b');
      if(i<23)layer(p,()=>rect(x,y,31,39,tint,4));
      line([[x+8,y+8],[x+8,y+31]],i<23&&p>.4?ink:steel,2);
    }
  });
  if(t>=12.7&&t<19.5)layer(cue(12.83,.32)*(1-cue(18.97,.5)),()=>{
    rack(702,264,1.19);
    const v=cue(14.9,1.4);
    text('Your first project call',58,181,38,snow,610);
    layer(v,()=>{
      text('How does this fit?',58,250,36,lime,550);
      line([[59,296],[459,296],[542,214],[615,214]],ice,2);
      dot(615,214,5,lime);
    });
  });
  if(t>=18.97)layer(cue(18.97,.5),()=>{
    const grid=cue(23.92,.81),water=cue(30.9,.77);
    const left=480-273*grid-35*water;
    layer(cue(21.82),()=>text('Data Center Technologies',480,69,32,lime,590,'center'));
    rack(left,242,.85-.18*grid);text('Open Rack',left,390,30,snow,600,'center');
    layer(grid,()=>{
      const x=665-185*water;
      energy.pair(x,240,.88-.14*water,t);
      text('Grid Disturbance',x,374,28,snow,600,'center');
      text('Performance for',x,411,26,snow,580,'center');
      text('Hyperscale Data Centers',x,449,23,ice,530,'center',303);
    });
    layer(water,()=>{
      drop(795,240+Math.sin(t*3)*2,1.1);
      text('Introduction to',795,374,26,ice,490,'center');text('Liquid Cooling',795,411,29,snow,600,'center');
    });
  });
}
function forecast(){
  if(t<21.55)layer(1-cue(20.85,.67),()=>{
    const shift=cue(9.8,1);
    const x=480-245*shift;
    text('2023',x,154,72,ice,590,'center');
    text('Summit opening',x,264,33,snow,590,'center');
    text('AI prompts a rethink of',x,333,26,steel,500,'center');
    text('data center investment',x,369,26,steel,500,'center');
    layer(cue(10.22,.65),()=>{
      line([[478,92],[478,443]],'#54748f',1.4);
      text('2024',716,154,72,ice,590,'center');
      text('Forecast for 2028',716,264,33,snow,590,'center');
      layer(cue(15.36),()=>text('$73.5B',716,357,61,lime,590,'center'));
    });
  });
  if(t>=20.85&&t<53.34)layer(cue(20.85,.67)*(1-cue(52.7,.62)),()=>{
    text('Annual spending forecast for 2029',480,55,35,snow,590,'center');
    for(const amount of [0,250,500,750,1000]){
      const y=428-amount*.285;
      line([[147,y],[888,y]],amount===0?'#8eb2cb':'#33506a',amount===0?2:1);
      text(amount?'$'+amount.toLocaleString('en-US')+'B':'$0',127,y,19,steel,480,'right');
    }
    for(const [x,v,label,time] of [[314,295,'2025 study',28.79],[703,800,'2026 study',38.07]]){
      const p=cue(time,1.22);
      const tall=.285*v*p;
      text(label,x,464,26,ice,520,'center');
      if(p>0){
        const color=v===295?ice:lime;
        const g=ctx.createLinearGradient(0,428-tall,0,428);
        g.addColorStop(0,color);g.addColorStop(1,v===295?'#2f789e':'#4e8c51');
        rect(x-71,428-tall,142,tall,g,3);
        layer(p,()=>text(v===295?'$295B':'≈ $800B',x,396-tall,34,color,630,'center'));
      }
    }
    layer(cue(41.68),()=>{
      rect(427,207,164,88,ink,12,'#466985');
      text('2.7×',509,237,34,snow,620,'center');
      text('prior estimate',509,270,17,ice,500,'center');
    });
  });
  if(t>=52.7)layer(cue(52.7,.62),()=>{
    text('2030 forecast',58,126,32,ice,580);text('$892B',54,231,100,snow,610);
    text('OCP-recognized',57,329,32,steel,520);text('equipment',57,370,32,steel,520);
    const k=cue(56.23,1.41);
    ctx.lineWidth=20;ctx.lineCap='round';ctx.strokeStyle='#27465a';
    ctx.beginPath();ctx.arc(690,228,133,0,Math.PI*2);ctx.stroke();
    if(k>0){
      ctx.beginPath();ctx.arc(690,228,133,-Math.PI/2,Math.PI*(1.02*k-.5));ctx.strokeStyle=lime;ctx.stroke();
    }
    layer(k,()=>{
      text('≈ 51%',690,227,60,lime,610,'center');
      text('of spending in the categories',690,424,24,ice,510,'center');
      text('IDC measures',690,458,24,ice,510,'center');
    });
  });
}
const energy=require('./energy.cjs')({ctx,layer,pos,cue,text,rect,glow,line,circle,dot,ice,lime,snow,steel,amber,ink});
const projects=require('./projects.cjs')({energy,ctx,layer,pos,cue,text,rect,glow,rack,globe,line,signal,circle,dot,ice,lime,snow,steel,amber,ink});
const market=require('./community.cjs')({ctx,layer,pos,cue,rect,line,circle,clamp,lerp,hash,phases,ImageData});
const drawers={2:market,3:forecast,10:projects,11:learning};
function draw(slide,time,standaloneEnding=false){
  t=time;
  ctx.save();ctx.scale(2,2);ctx.lineJoin='round';ctx.lineCap='round';
  if(slide!==2)background();
  drawers[slide](time,standaloneEnding);ctx.restore();
}
async function render(slide,preview,communityPart=false){
  const stem='slide_'+pad(slide);
  const base=path.join(root,'Recordings',stem);
  const receipt=JSON.parse(fs.readFileSync(path.join(base,'receipt.json')));
  const duration=receipt.final_seconds;
  const cut=require('../Opening/cut.json');
  const firstFrame=slide===2 && !communityPart ? cut.purchase_frame : 0;
  const lastFrame=communityPart ? cut.thank_you_start_frame : Math.round(duration*fps);
  const out=communityPart ? path.join(media,'community') : path.join(figures,'scene_'+pad(slide));
  phases.clear();
  if(preview){
    const times={2:[0,2.7,4.18,5.37,7.61,9.5,11.2,14.45,16.83,18.97,20.54,22.8,24.87,26.1,28.9,30.89,32.55,33.83,35.6,43.2,58.95,63.99,68.6,78.67],3:[5,18,36.8,40,45,60],10:[5,10.5,17,22.9,25.8,29,33.4,38,46.3,55.1,60,65.2],11:[3,6,11.5,18,22,25.5,29,31.5,33.3]}[slide];
    const sheet=createCanvas(3*450,Math.ceil(times.length/3)*254);
    times.forEach((sec,i)=>{draw(slide,sec);sheet.getContext('2d').drawImage(canvas,450*(i%3),254*Math.floor(i/3),450,253);});
    fs.writeFileSync(path.join(preview,'motion'+slide+'.jpg'),sheet.toBuffer('image/jpeg',94));return;
  }
  const encoder=spawn(ff,['-v','error','-y','-f','rawvideo','-pixel_format','rgba','-video_size','1920x1080','-framerate','24','-i','-','-an','-vf','scale=out_color_matrix=bt709,format=yuv420p','-c:v','libx264','-crf','13','-preset','veryfast','-threads','3','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart',out+'.new.mp4'],{stdio:['pipe','inherit','inherit']});
  const completed=once(encoder,'exit');
  for(let i=firstFrame;i<lastFrame;i++){
    draw(slide,i/fps);
    if(!communityPart && i==={2:firstFrame,3:894,10:lastFrame-24,11:151}[slide])fs.writeFileSync(out+'.png',canvas.toBuffer('image/png'));
    if(!encoder.stdin.write(Buffer.from(canvas.data())))await once(encoder.stdin,'drain');
  }
  encoder.stdin.end();
  if((await completed)[0]!==0)throw Error('Video encoding failed');
  fs.renameSync(out+'.new.mp4',out+'.mp4');
  const labels=Array.from(phases,([text,start])=>({text,at_seconds:start-firstFrame/fps}));
  fs.writeFileSync(path.join(media,(communityPart?'community':stem)+'_labels.json'),JSON.stringify(labels,null,2));
  console.log('Encoded',out,(lastFrame-firstFrame)/fps);
}
(async()=>{
  if(process.argv[2]==='--ending'){
    const cut=JSON.parse(fs.readFileSync(path.join(root,'Opening/cut.json')));
    const output=fs.openSync(process.argv[3],'w');
    for(let i=cut.thank_you_start_frame;i<cut.thank_you_end_frame;i++){
      draw(2,i/cut.fps,true);
      fs.writeFileSync(output,canvas.data());
    }
    fs.closeSync(output);
  }else{
    for(const n of process.argv.slice(2)){
      if(n==='2' && !process.env.PROOF_DIR)await render(2,null,true);
      await render(Number(n),process.env.PROOF_DIR);
    }
  }
})().catch(e=>{console.error(e);process.exitCode=1});
