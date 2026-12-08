const name = document.body.dataset.scene;
const timing = window.telemetryTiming[name];
const svg = document.querySelector('svg');
const ns = 'http://www.w3.org/2000/svg';
const ink = '#242b39', muted = '#526077', purple = '#343895', green = '#8DC63F';
function el(tag, attrs, parent=svg) {
  const node = document.createElementNS(ns, tag);
  for (const [key,val] of Object.entries(attrs)) node.setAttribute(key,val);
  parent.appendChild(node); return node;
}
function label(parent,x,y,s,size=40,weight=600,color=ink,anchor='start') {
  const t=el('text',{x,y,fill:color,'font-size':size,'font-weight':weight,'text-anchor':anchor},parent);
  t.textContent=s; return t;
}
function line(p,x1,y1,x2,y2,color=purple,w=5) {
  return el('line',{x1,y1,x2,y2,stroke:color,'stroke-width':w},p);
}
function right(p,x,y,end,color=purple) {
  line(p,x,y,end-16,y,color);el('polygon',{points:[end-16,y-9,end,y,end-16,y+9].join(' '),fill:color},p);
}
function rect(p,x,y,width,height,fill='#f4f6fa',stroke='none',radius=18){
  return el('rect',{x,y,width,height,rx:radius,fill,stroke,'stroke-width':2},p);
}
const reveals=[];
const motions=[];
function stage(cue,offset=0) {
  const group=el('g',{});reveals.push({group,cue,offset});return group;
}
function card(p,x,y,w,h,kicker,title,sub,fill='#f3f4fa') {
  rect(p,x,y,w,h,fill);
  label(p,x+32,y+53,kicker,30,700,purple);
  label(p,x+32,y+119,title,45);
  label(p,x+32,y+171,sub,33,400,muted);
}
function rowHead(p,x,y,n,title){
  rect(p,x,y-34,12,38,green,'none',4);
  label(p,x+33,y,title,47,650);
}
if(name==='latency'){
 const a=stage(0);rowHead(a,90,107,1,'One command, two timing windows');
 const ticks=[190,660,1260,1730];
 label(a,960,204,'Host-observed latency',42,650,purple,'middle');
 line(a,190,240,1730,240);for(const x of [190,1730])line(a,x,226,x,254);
 for(const [i,words] of [['Host','submits'],['Controller','fetches'],['Controller posts','completion'],['Host observes','completion']].entries()){
   const x=ticks[i];el('circle',{cx:x,cy:400,r:12,fill:i===0||i===3?purple:'#667283'},a);
   label(a,x,465,words[0],39,600,ink,'middle');label(a,x,513,words[1],36,450,muted,'middle');
   if(i<3)right(a,x+16,400,ticks[i+1]-13,'#8c96a5');
 }
 const packet=el('circle',{cx:190,cy:400,r:10,fill:green},a);
 motions.push(seconds=>{
   const phase=Math.min(1,Math.max(0,(seconds-timing.cues[0])/(timing.cues[2]-timing.cues[0])));
   packet.setAttribute('cx',190+1540*phase);
 });
 const b=stage(1);label(b,960,312,'Device-measured latency',42,650,'#426713','middle');
 line(b,660,341,1260,341,green,7);for(const x of [660,1260])line(b,x,328,x,354,green,6);
 const c=stage(2);rowHead(c,90,638,2,'C3h latency monitor');
 card(c,90,700,575,249,'CONFIGURED THRESHOLDS','Active buckets','Crossings counted by bucket');
 label(c,122,915,'Measured latency + timestamp',32,500,muted);
 for(let i=0;i<4;i++){
   rect(c,90+145*i,971,133,55,i===2?'#e9f4da':'#f3f4fa','none',8);
   label(c,157+145*i,1008,'B'+i+(i===2?'  +1':''),29,650,i===2?'#426713':muted,'middle');
 }
 const d=stage(3);right(d,665,819,775);
 card(d,775,700,520,249,'AT TIMER THRESHOLD','Static buckets','Snapshot of the active window');
 const debug=stage(2,.37);
 rect(debug,1360,700,470,249,'#f0f6e9');
 label(debug,1392,753,'CAh DEBUG TELEMETRY',30,700,'#426713');
 label(debug,1392,819,'Debug capture',45);
 label(debug,1392,872,'When the configured',33,400,muted);
 label(debug,1392,915,'trigger fires',33,400,muted);
} else {
 const a=stage(0);rowHead(a,90,110,1,'Host-driven recovery');
 label(a,90,212,'Entry condition',36,650,muted);
 rect(a,90,245,590,100,'#f3f4fa');label(a,122,309,'Asynchronous event notification',33);
 rect(a,90,365,590,100,'#f3f4fa');label(a,122,429,'Controller fatal status',36);
 line(a,680,295,733,295);line(a,680,415,733,415);line(a,733,295,733,415);
 const b=stage(1);right(b,733,355,805);
 card(b,805,245,1025,220,'WHEN COMMUNICATION IS AVAILABLE','Consult C1h when supported','Follow the indicated recovery action and reset if directed.');
 const c=stage(2);
 rowHead(c,90,585,2,'Verify service before clearing the current Error ID');
 rect(c,90,645,430,108,'#f0f6e9');label(c,305,713,'Admin test passes',40,650,ink,'middle');
 label(c,555,714,'+',47,650,purple,'middle');
 rect(c,590,645,410,108,'#f0f6e9');label(c,795,713,'I/O test passes',40,650,ink,'middle');
 right(c,1000,699,1120);
 rect(c,1120,645,710,108,'#f3f4fa');label(c,1475,713,'Clear the current Error ID',40,650,ink,'middle');
 const d=stage(3);rect(d,90,837,1740,153,'#f7f9f5');
 rect(d,90,837,12,153,green,'none',5);
 label(d,130,903,'08h   Controller-Initiated Telemetry',42);
 label(d,130,954,'When available, retain debug evidence before any action that can clear it.',36,450,muted);
}
document.body.dataset.durationMs=timing.duration*1000;
document.body.dataset.posterMs=Math.max(0,timing.duration-.5)*1000;
window.renderAt=function(seconds){
 for(const update of motions) update(seconds);
 for(const {group,cue,offset} of reveals){
   const start=timing.cues[cue], end=timing.cues[cue+1]??timing.duration;
   const t=Math.max(0,Math.min(1,(seconds-start-(end-start)*offset)/.5));
   group.setAttribute('opacity',cue===0?1:t*t*(3-2*t));
 }
};
window.setTeachingTime=ms=>window.renderAt(ms/1000);
window.renderAt(0);
