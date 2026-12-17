// The utility and the facility stay in the same place while the question
// moves from the grid connection to power delivery inside the building.
module.exports = function energyScenes({ctx,layer,pos,cue,text,rect,glow,line,circle,dot,ice,lime,snow,steel,amber,ink}){
  const green='#8DC63F', blue='#343895', dark='#112b45', edge='#668aa5';
  function pylon(x,y,k) {
    pos(x,y,k,()=>{
      for(const d of [-1,1]){
        line([[0,-94],[d*15,-28],[d*47,86]],ice,3);
        line([[d*15,-28],[-d*26,17],[d*37,54],[-d*47,86]],edge,2.5);
      }
      for(let j=0;j<3;j++){
        const v=-67+23*j,w=35+9*j;
        line([[-w,v],[0,v-15],[w,v],[-w,v]],snow,3);
        for(const d of [-1,1])line([[d*(w-4),v],[d*(w-4),v+10]],ice,3.5);
      }
      line([[-62,87],[62,87]],edge,3);
    });
  }
  function site(x,y,k,t) {
    pos(x,y,k,()=>{
      rect(-82,-38,164,124,dark,5,ice);
      rect(-75,-55,61,17,ink,2,ice);rect(2,-55,61,17,ink,2,ice);
      for(let i=0;i<3;i++){
        rect(-68+48*i,-21,39,89,ink,3,edge);
        for(let j=0;j<6;j++) {
          const left=-63+48*i, top=-14+j*13;
          rect(left,top,28,8,'#334b68',1.6);
          circle(left+23,top+4,1.8,(j+Math.floor(t*3)+i)%5===0?ice:lime);
        }
      }
      line([[-97,87],[97,87]],edge,3);
    });
  }
  function flow(a,b,c,t,offset=0){
    const point=u=>[0,1].map(i=>a[i]*(1-u)*(1-u)+2*b[i]*(1-u)*u+c[i]*u*u);
    line(Array.from({length:31},(_,i)=>point(i/30)),edge,2.6);
    for(let j=0;j<2;j++)dot(...point((t*.54+offset+j*.5)%1),3.5,j?lime:snow);
  }
  function pair(x,y,k,t){
    pos(x,y,k,()=>{
      pylon(-121,0,.92);
      for(let i=0;i<3;i++)flow([-92+i*8,-52+i*21],[-36,-18+i*17],[44,-29+i*19],t,i*.21);
      site(117,0,.91,t);
    });
  }
  function headline(t,from,to,name,lines,detail){
    const enter=cue(from,.39);
    layer(enter*(1-cue(to-.28,.28)),()=>{
      const x=54+(1-enter)*12;
      text(name,x,123,29,ice,560,'left',436);
      lines.forEach((s,i)=>text(s,x,229+(i-(lines.length-1)/2)*52,41,snow,620,'left',433));
      if(detail)text(detail,x,348,24,lime,530,'left',431);
    });
  }
  function trace(time){
    const pct=cue(19.49,2.44),pts=[];
    const pt=u=>{
      const ease=x=>.5+.5*Math.sin(Math.max(-1,Math.min(1,x))*Math.PI/2);
      return [530+374*u,313+63*(ease((u-.305)*29)-ease((u-.62)*13))];
    };
    for(let i=0;i<=100;i++)pts.push(pt(pct*i/100));
    line([[530,300],[530,398],[910,398]],edge,1.8);
    line(pts,green,5);dot(...pt(pct),5,lime);
    text('Grid voltage',718,439,23,steel,520,'center');
  }
  function meeting(t){
    // Represent people gathering without encoding unsourced participation counts.
    pos(715,260,1,()=>{
      ctx.beginPath();ctx.ellipse(0,0,126,68,0,0,Math.PI*2);
      ctx.fillStyle=blue;ctx.fill();ctx.strokeStyle=ice;ctx.lineWidth=2.5;ctx.stroke();
      text('DCF',0,0,39,snow,640,'center');
      for(let i=0;i<10;i++){
        const a=2*Math.PI*(i*3%10)/10, show=cue(47.43+.36*i,.65);
        const lift=Math.sin(2.7*t+i)*1.9;
        pos(Math.cos(a)*172,Math.sin(a)*132+lift,show,()=>{
          const tint=[ice,lime,snow][i%3];
          circle(0,-11,10,tint);
          ctx.beginPath();ctx.moveTo(-19,17);ctx.bezierCurveTo(-19,-4,19,-4,19,17);
          ctx.closePath();ctx.fillStyle=tint;ctx.fill();
        });
      }
    });
  }
  function scene(t){
    headline(t,12.31,19.41,'Energy',['Where does policy','meet the grid?'],'Data Center Facility · DCF');
    headline(t,19.41,24.42,'Energy',['When voltage dips,','what can a utility','count on?']);
    headline(t,24.42,27.16,'Energy',['Who pays for','the upgrades?']);
    headline(t,27.16,31.03,'Data Center Facility',['Grid disturbance','performance','specification']);
    headline(t,31.03,35.52,'Energy',['Government','Utilities','Research'],'Bring your perspective.');
    headline(t,35.52,40.48,'Grid research',['Electric Power','Research Institute'],'OCP alliance partner · EPRI');
    headline(t,40.48,47.49,'Power Distribution',['How does power','reach each rack?']);
    layer(cue(45.45,.4)*(1-cue(47.21,.28)),()=>text('OCP alliance partner · Current/OS',54,348,24,lime,530,'left',435));
    headline(t,47.49,56.16,'Data Center Facility',['Energy','Power Distribution']);
    layer(cue(54.46,.25)*(1-cue(55.94,.27)),()=>text('No liquid cooling required.',54,348,25,lime,540,'left',434));
    layer(cue(12.32,.55)*(1-cue(40.09,.42)),()=>{
      const v=cue(18.81,1.11)*(1-cue(30.49,.89));
      pair(704,255-82*v,(1-.17*v)*(1+.025*Math.sin(t*.91)),t);
      layer(v,()=>trace(t));
    });
    layer(cue(40.46,.52)*(1-cue(47.14,.42)),()=>{
      pos(708,248,1,()=>{
        rect(-185,-104,370,237,dark,6,ice);rect(-146,-121,91,17,ink,2,ice);
        rect(55,-121,91,17,ink,2,ice);
        line([[-223,-67],[135,-67]],green,5);
        for(let i=0;i<3;i++){
          const x=-112+112*i;
          line([[x,-67],[x,-22]],green,4);
          rect(x-34,-22,68,132,ink,3,ice);
          for(let j=0;j<8;j++) {
            rect(x-29,-14+15*j,58,11,'#405b77',2);
            circle(x+19,-8+15*j,2.6,(Math.floor(t*4)+i+j)%6?lime:snow);
          }
          const u=(t*.88+.24*i)%1;
          dot(-223+(x+223)*Math.min(1,u*1.36),-67+45*Math.max(0,(u-1/1.36)/(1-1/1.36)),4.4,snow);
        }
      });
    });
    layer(cue(47.48,.45)*(1-cue(55.87,.32)),()=>meeting(t));
    for(let i=0;i<4;i++)rect(55+66*i,404,55,6,i===2?lime:'#486482',3);
  }
  return {scene,pair};
};
