// Slide 2. The camera continues at the exact camera position of slide 1.
// OCP's November 2026 brand palette and the Open Sans alternate face.
// https://www.opencompute.org/about/brand-guidelines/
const fs=require('node:fs'), path=require('node:path');
module.exports = ({ctx,layer,pos,cue,rect,line,circle,clamp,lerp,hash,phases,ImageData})=>{
  const W='#ffffff',G='#8dc63f',Y='#f6b71c',gray='#5f6062',N='#151845',I='#343895',B='#262673',P='#707ee1',D='#19194d';
  const blob=path.join(process.env.CAMERA_DIR || __dirname,'move.rgba');
  let t=0,fd,frame;
  function camera(){
    if(fd===undefined) {
      if (!fs.existsSync(blob))throw Error('Render the opening camera with bridge.py, then set CAMERA_DIR to that working directory');
      fd=fs.openSync(blob,'r');
      frame=new ImageData(1920,1080);
    }
    const n=Math.min(Math.round(t*24),122);
    const got=fs.readSync(fd,frame.data,0,frame.data.byteLength,frame.data.byteLength*n);
    if(got!==frame.data.byteLength)throw Error('Incomplete bridge camera frame '+n);
    ctx.putImageData(frame,0,0);
  }
  function bg(){
    const grad=ctx.createLinearGradient(0,0,960,0);
    grad.addColorStop(0,N);grad.addColorStop(1,I);
    ctx.fillStyle=grad;ctx.fillRect(0,0,960,540);
    // A quiet, continuous drift of the drawing grid under the fixed type.
    const dx=t*1.9%22,dy=t*2.4%22;
    for(let y=-14+dy;y<544;y+=22)for(let x=-2+dx;x<964;x+=22)circle(x,y,.76,W+'20');
  }
  function say(s,x,y,size,col=W,weight=600,align='left',max=860){
    weight=Math.round(weight/100)*100;
    ctx.font=weight+' '+size+'px "OCP Sans"';
    const w=ctx.measureText(s).width;
    if(w>max)ctx.font=weight+' '+(size*max/w)+'px "OCP Sans"';
    ctx.textAlign=align;ctx.textBaseline='middle';ctx.fillStyle=col;ctx.fillText(s,x,y);
    if(!phases.has(s)&&ctx.globalAlpha>.2)phases.set(s,t);
  }
  const center=(s,x,y,k,c=W,w=600,max=860)=>say(s,x,y,k,c,w,'center',max);
  function poly(ps,fill,edge,width=1.4){
    ctx.beginPath();ctx.moveTo(...ps[0]);ps.slice(1).forEach(p=>ctx.lineTo(...p));ctx.closePath();
    if(fill){ctx.fillStyle=fill;ctx.fill()}
    if(edge){ctx.strokeStyle=edge;ctx.lineWidth=width;ctx.stroke()}
  }
  function ring(x,y,r,col,width=2){ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.strokeStyle=col;ctx.lineWidth=width;ctx.stroke()}
  function tick(x,y,k=1){
    pos(x,y,k,()=>{circle(0,0,29,G);line([[-14,-1],[-4,10],[15,-10]],N,5.7)});
  }
  function pulse(x,y,c,r=5){
    circle(x,y,r*3,c+'20');circle(x,y,r*1.65,c+'45');circle(x,y,r,c);
  }
  function trace(x,y,len,speed,offset,hue=G){
    const u=(t*speed+offset)%1;
    const f=Math.sin(u*Math.PI);
    layer(f,()=>{
      const end=x+len*u;
      line([[end-Math.min(u,.18)*len,y],[end,y]],hue,2.3);
      pulse(end,y,hue,3.3);
    });
  }
  function celebrate(start,duration){
    const sz=(t-start)/duration;
    if(sz<0||sz>1)return;
    for(let i=0;i<124;i++){
      const u=(sz-hash(i+15)*.25)*1.37;
      if(u<=0||u>=1)continue;
      const dir=i%2?1:-1;
      const x=480+dir*(515-(160+hash(i+68)*338)*u)+19*Math.cos(9*u+i);
      const y=363-u*(1068+hash(i+64)*968)+u*u*1630;
      const border=clamp(Math.max((104-x)/70,(x-865)/70,(160-y)/84,(y-365)/84));
      layer(Math.sin(u*Math.PI)*border*.94,()=>{ctx.translate(x,y);ctx.rotate(23*u+i);rect(-2,-5,Math.max(.95,4*Math.abs(Math.sin(i+u*16))),9,[G,Y,W][i%3],.75)});
    }
  }
  // This illustrative rack model is drawn from a front face and two receding faces.
  function rack(x,y,k,opts={}){
    const {turn=1,service=false,compact=false}=opts;
    pos(x,y,k,()=>{
      const dx=turn*92,dy=turn*43,L=-83,R=83,T=-144,H=288;
      const component=service?cue(6.11,1.13):1;
      const tested=service?cue(8.68,.52):1;
      const endColor=tested>.55?G:Y;
      const body=compact?'#ffffff':B;
      const edge=compact?N:W;
      if(turn>.012){
        poly([[L,T],[L+dx,T-dy],[R+dx,T-dy],[R,T]],compact?P:I,edge,1.6);
        poly([[R,T],[R+dx,T-dy],[R+dx,T+H-dy],[R,T+H]],compact?I:N,edge,1.6);
        for(let j=1;j<10;j++){
          const v=j/10;
          line([[R+dx*v,T+12-dy*v],[R+dx*v,T+H-13-dy*v]],(compact?W:P)+'78',1.25);
        }
      }
      rect(L,T,166,H,body,4,edge);
      for(let i=0;i<2;i++){
        const xx=(i?1:-1)*74;
        line([[xx,-136],[xx,136]],compact?N:P,2);
        for(let k=0;k<16;k++)circle(xx,k*16-119,1.25,edge);
        rect(xx-5,145,10,7,edge,1);
      }
      for(let j=0;j<11;j++){
        const z=-129+23.6*j;
        if(j===4)continue;
        rect(-64,z,128,18,compact?N:D,2,compact?N:P);
        for(let p=0;p<11;p++)rect(-57+p*7.4,z+4,3.6,10,compact?W+'77':P+'ac',1);
        const packet=.5+.5*Math.cos(t*6.3-j*.8+x*.008);
        for(let i=0;i<3;i++)circle(38+i*8.6,z+9,i===1?2.4:1.8,i===1?G:W);
        layer(packet**5,()=>pulse(46.6,z+9,G,3.25));
      }
      rect(-64,-35,128,19,compact?N:D,2,component>.99?endColor:P);
      for(let j=0;j<4;j++)rect(-56+15*j,-30,10,9,P,1);
      if(service){
        const x1=R+dx-8,y1=-33-dy;
        ctx.save();ctx.setLineDash([4,6]);ctx.lineDashOffset=-23*t;
        line([[x1,y1],[R-4,-25],[43,-25]],endColor+'b8',2);
        ctx.restore();
        const xx=lerp(x1,43,component),yy=lerp(y1,-25,component)-43*Math.sin(component*Math.PI);
        pulse(xx,yy,endColor,13);ring(xx,yy,23+4*Math.sin(t*4.7),endColor,1.9);
        pos(xx,yy,1,()=>{
          rect(-17,-11,34,22,endColor,4,N);rect(-12,-6,24,12,N,1);
          for(let i=0;i<6;i++)rect(-10+i*3.5,0,2,5,endColor,.2);
        });
        layer(tested,()=>tick(84,-66,.83));
      }else rect(29,-32,26,13,G,2);
    });
  }
  function sheet(x,y,k){
    pos(x,y,k,()=>{
      poly([[-88,-112],[50,-112],[88,-74],[88,112],[-88,112]],W);
      poly([[50,-112],[50,-74],[88,-74]],P);
      rect(-66,-84,70,8,I,1);rect(-66,-68,44,4,G,1);
      for(let j=0;j<3;j++){
        rect(-65+45*j,-37,38,94,N,2);
        for(let row=0;row<8;row++)rect(-61+45*j,-32+row*11,30,7,(row===3&&j===1)?G:W,1);
      }
      rect(-65,76,130,3,P,1);rect(19,86,46,7,I,1);
    });
  }
  function connector(){
    // Match the seven elevations on the physical sheet, then pull one out into space.
    if(t<4.85)camera();
    const paper=cue(3.87,.97);
    if(t<4.85)layer(paper,()=>bg());
    const open=cue(4.08,1.28);
    layer(cue(3.97,.67),()=>{
      layer(1-open,()=>{
        for(let i=-3;i<=3;i++)if(i!==0){
          const x=480+68*i;
          rect(x-25,151,50,242,N,3,W);
          for(let j=0;j<9;j++)rect(x-19,160+26*j,38,16,W,1);
        }
      });
      const ship=cue(9.63,1.3);
      const x=480+174*open*(1-ship), y=270+17*open-17*ship;
      layer(1-cue(9.93,.65),()=>{
        const close=cue(4.84,5.58);
        rack(x+close*22,y,lerp(.36,1.12,open)*(1-ship*.56)*(1+.096*close),{service:true,turn:open*(1-.48*close)});
      });
      layer(cue(4.86,.47)*(1-cue(7.97,.4)),()=>{
        say('Could we move',56,197,48,W,650);
        say('the connector',56,256,48,W,650);
        say('to the front?',56,315,48,G,650);
      });
      layer(cue(8.04,.55)*(1-cue(9.93,.46)),()=>{
        say('Test the change',55,250,48,W,650,'left',440);
        const p=cue(8.5,.7);
        rect(57,312,389,5,W+'44',2);rect(57,312,389*p,5,G,2);
      });
    });
    const share=cue(10.49,1.27);
    layer(cue(9.93,.65),()=>{
      for(const sign of [-1,1]){
        const deploy=cue(11.27,5.42);
        const x=480+sign*(282+42*deploy);
        const e=480+sign*share*(282+42*deploy);
        line([[480,253],[e,253]],P,2.4);
        for(let i=0;i<4;i++){
          const u=((t-9.9)*.65+i*.25)%1;
          pulse(lerp(480,e,u),253,G,4);
        }
        layer(cue(11.02,.9),()=>rack(x-sign*17,257,(.61+.13*deploy)*share,{turn:.94-.48*deploy}));
      }
      layer(cue(11.21,.8),()=>center('One drawing, shared',480,448,41,W,600));
    });
    if(t<15.52)layer(cue(9.98,.62),()=>sheet(480,lerp(269,249,share),lerp(.41,1.085,cue(9.95,1.35))+.105*cue(10.95,4.57)));
  }
  function record(){
    const f=cue(15.52,1.16);
    const main={x:702,y:273};
    layer(1-f,()=>connector());
    // Individual shared designs, each with a different set of marks. 10 × 13 + 12.
    layer(f,()=>{
      for(let i=0;i<142;i++){
        let row=Math.floor(i/13),col=i%13;
        const k=cue(15.84+hash(i+5)*1.67+(row+col)*.026,.66);
        if(!k)continue;
        const sweep=Math.exp(-((t-18.18-col*.155-row*.128)**2)/.105);
        const expand=cue(17.30,4.76);
        const x=main.x+(col-6+(row===10?.5:0))*(30.25+2.55*expand);
        const y=main.y+(row-5)*(31+3.1*expand)-sweep*2.5;
        pos(lerp(480,x,k),lerp(249,y,k),.35+.65*k+sweep*.134,()=>{
          const c=i%6===0?W:G;
          poly([[-10,-12],[4,-12],[10,-6],[10,12],[-10,12]],c);
          poly([[4,-12],[4,-6],[10,-6]],N+'96');
          for(let j=0;j<3;j++)rect(-6,-3+j*4,6+6*hash(i+j),1.75,N,1);
        });
      }
    });
    layer(1-cue(17.04,.6),()=>sheet(lerp(480,702,f),lerp(249,273,f),1.19-f*1.08));
    layer(cue(15.91,.67),()=>{
      const rise=1-cue(17.45,.92);
      say('OCP COMMUNITY',55,119+118*rise,24,W,600);
      say('2026',55,174+118*rise,41,W,600);
      const shown=cue(18.09,.55);
      layer(shown,()=>{
        say('142',46,lerp(291,268,shown),140,G,700);
        say('contributions',53,368,42,W,600);
        say('A new record',55,424,28,W,500);
      });
    });
    celebrate(18.45,3.36);
  }
  function product(x,y,k,j){
    pos(x,y,k,()=>{
      if(j===0){rack(-12,8,.39,{compact:true,turn:.94-.6*cue(22.27,7.31)});return}
      if(j===1){
        for(let i=0;i<3;i++){
          const y=-37+34*i;
          poly([[-74,y],[-41,y-21],[76,y-21],[44,y]],P,N,1.6);
          poly([[44,y],[76,y-21],[76,y+6],[44,y+27]],B,N,1.6);
          rect(-74,y,118,27,N,2);
          for(let j=0;j<10;j++)rect(-68+j*9.5,y+6,6.7,15,(Math.floor(t*7+i*3)%10===j)?G:W,1);
          circle(32,y+13,3,G);
        }
        return;
      }
      poly([[-73,-18],[-16,-53],[82,-53],[25,-18]],P,N,1.4);
      poly([[25,-18],[82,-53],[82,-2],[25,34]],B,N,1.4);
      rect(-73,-18,98,52,N,3);
      for(let n=0;n<2;n++){
        const x=-50+n*41;
        ring(x,8,15,W,1.8);circle(x,8,4,G);
        for(let j=0;j<6;j++){const a=j*Math.PI/3+t*2.8;line([[x+4*Math.cos(a),8+4*Math.sin(a)],[x+12*Math.cos(a+.45),8+12*Math.sin(a+.45)]],W,1.85)}
      }
      circle(15,5,2.8,G);
    });
  }
  function market(){
    const f=cue(21.35,1.15),list=cue(23.4,1.46);
    layer(f,()=>{
      const lead=cue(21.53,.6)*(1-cue(23.69,.54));
      layer(lead,()=>center('What can you build?',480,95,48,W,650));
      for(let i=0;i<3;i++){
        const j=cue(21.54+.32*i,1.27);
        const x=lerp(228+252*i,508+158*i,list),y=lerp(298,274,list);
        // Give each product its turn in the foreground as the catalog is introduced.
        const featured=Math.exp(-((t-(22.82+i*.55))**2)/.45)+Math.exp(-((t-(25.1+i*1.64))**2)/1.14);
        layer(j,()=>pos(x,y+35*(1-j)-21*featured,lerp(1,.714,list)*(1+.087*featured),()=>{
          rect(-97,-116,194,243,D+'6a',10);
          rect(-97,-122,194,243,W,10);
          rect(-84,-108,168,6,I,2);rect(-84,-108,.01+167.99*featured,6,G,2);
          product(0,-18,1.08,i);
          rect(-67,75,132,7,I,1.5);rect(-67,91,84,4,gray,1.5);
          circle(64,92,5,G);
        }));
      }
      layer(cue(23.91,.64),()=>{
        const rise=1-cue(25.65,.97);
        say('OCP Marketplace',52,121+118*rise,36,W,600,'left',358);
        say('2026',52,176+118*rise,32,W,500);
        const shown=cue(26.45,.57);
        layer(shown,()=>{
          say('147',44,lerp(296,269,shown),138,G,700);
          say('new product',53,367,40,W,600);
          say('listings',53,413,40,W,600);
        });
      });
    });
    celebrate(26.86,3.1);
  }
  function thanks(){
    const p=cue(29.57,.48);
    layer(p,()=>{
      for(let i=0;i<3;i++){
        const k=cue([29.53,30.77,31.74][i],1.01);
        const x=217+i*263;
        const emphasis=Math.exp(-((t-(30.65+i*1.07))**2)/.48);
        layer(k,()=>pos(x,264+36*(1-k)-emphasis*8,.965+.035*cue(32.27,2.89)+.093*emphasis,()=>{
          if(i===0)sheet(0,0,.65);
          else if(i===1){
            rect(-76,-49,152,98,D,7,W);rect(-66,-39,132,78,B,3,P);
            const signal=Array.from({length:62},(_,j)=>{
              const x=j*2-61,a=x*.095+t*4.35;
              return [x,12*Math.sin(a)+8*Math.cos(1.8*a)+4*Math.sin(a*2.71)];
            });
            line(signal,G,3.5);
            line([[0,50],[0,65]],W,4);line([[-31,65],[31,65]],W,5);
            tick(61,42,.86);
          }else rack(-15,8,.48,{turn:.92-.45*cue(31.88,3.42)});
          center(['Designers','Testers','Builders'][i],0,125,29,W,550);
        }));
      }
      for(let i=0;i<2;i++)layer(cue(30.44+i*1.05,.56),()=>{
        const x=314+263*i;
        line([[x,260],[x+63,260]],G,2.8);
        trace(x,260,63,1.15,.46*i,W);
      });
      const f=cue(32.61,.76);
      layer(f,()=>center('Thank you.',480,lerp(119,87,f),66,G,700));
      celebrate(32.57,3.59);
      celebrate(33.37,3.01);
    });
  }
  function globe(x,y,r){
    for(let i=0;i<730;i++){
      const latitude=Math.asin((i+.5)/365-1),a=i*2.39996+t*.158;
      const z=Math.cos(latitude)*Math.cos(a);
      const xx=x+r*Math.cos(latitude)*Math.sin(a), yy=y+r*Math.sin(latitude);
      circle(xx,yy,z>0?1.4+.9*z:1,z>0?W+'b8':P+'65');
      if(z>0 && i%17===0)pulse(xx,yy,G,3.2);
    }
    for(let i=0;i<3;i++){
      const spin=t*.41+i*1.65,az=i*1.06+t*.042;
      const coord=u=>[x+r*1.19*Math.cos(u)*Math.cos(az)-r*.55*Math.sin(u)*Math.sin(az),
                     y+r*1.19*Math.cos(u)*Math.sin(az)+r*.55*Math.sin(u)*Math.cos(az)];
      line(Array.from({length:85},(_,i)=>coord(spin-3.1+3.1*i/84)),W+'65',1.28);
      pulse(...coord(spin),i===1?Y:G,4.2);
    }
  }
  function travel(x0,x1,y){
    line([[x0,y],[x1,y]],P,2.5);
    for(let i=0;i<3;i++)pulse(lerp(x0,x1,(t*.37+i/3)%1),y,G,3.7);
  }
  function purchase(){
    const a=cue(36.32,1.1),b=cue(39.3,1.2);
    center('A single purchase',480,69,39);
    layer(a,()=>{travel(195,370,263);rack(135,260,.73,{turn:.58});center('Operator',152,415,30)});
    layer(b,()=>{travel(585,778,263);rack(792,260,.73,{turn:.58});center('Supplier',811,415,30)});
    pos(480,265+16*(1-cue(purchaseTime,.9)),1.09+.07*cue(purchaseTime,1.95)-a*.34,()=>{
      rect(-103,-126,206,252,W,6);rect(-80,-94,42,7,I,2);
      say('Purchase order',-80,-58,21,N,650,'left',165);
      for(let i=0;i<4;i++){
        rect(-80,-16+i*24,86+i*5,4,gray+'a0',1);
        rect(51,-16+i*24,29,4,gray+'a0',1);
      }
      rect(-81,87,162,2,gray,1);rect(21,96,60,6,G,1);
    });
    layer(cue(41.68),()=>center('Servers built to a shared design',480,478,28,G));
  }
  function spending(){
    globe(718,259,152);
    say('Worldwide spending',55,121,39,W,650);
    say('OCP-recognized equipment',56,177,28);
    ['Servers','Switches','Racks','Power and cooling'].forEach((s,i)=>{
      layer(cue([53.6,57.26,57.9,58.54][i],.48),()=>{
        const y=252+50*i;
        circle(67,y,5,G);say(s,89,y,30,i===0?G:W,600);
      });
    });
  }
  function transaction(){
    center('What IDC measures',480,105,39,W,650);
    travel(190,770,275);
    for(const [x,label] of [[180,'Buyer'],[780,'Supplier']]){
      circle(x,275,96,N);ring(x,275,96,W,2);
      center(label,x,275,30);
    }
    center('Equipment spending',480,234,27,G);
    layer(cue(63.34),()=>center('A transaction between two teams',480,433,28,W,500));
  }
  function who(){
    globe(715,262,163);
    say('Who can use',57,177,50,W,650);say('an open design?',57,239,50,W,650);
    layer(cue(69.83),()=>say('Members and nonmembers',58,320,29,G,600));
    layer(cue(72.03),()=>say('An open design can travel worldwide.',58,375,22,W,500));
  }
  const purchaseTime=require('../Opening/cut.json').purchase_frame/24;
  return function community(time,standaloneEnding=false){
    t=time;
    if(t>=4.85)bg();
    if(standaloneEnding){thanks();return}
    if(t<15.52)connector();
    if(t>=15.52 && t<22.21)layer(1-cue(21.33,.86),record);
    if(t>=21.35 && t<30.2)layer(1-cue(29.36,.59),market);
    if(t>=29.57 && t<purchaseTime)thanks();
    if(t>=purchaseTime && t<46.8)layer(1-cue(46.22,.54),purchase);
    if(t>=46.22 && t<60.71)layer(cue(46.22,.54)*(1-cue(60.04,.64)),spending);
    if(t>=60.04 && t<66.31)layer(cue(60.04,.64)*(1-cue(65.62,.66)),transaction);
    if(t>=65.62)layer(cue(65.62,.66),who);
  };
};
