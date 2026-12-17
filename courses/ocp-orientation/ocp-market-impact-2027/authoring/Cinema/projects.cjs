// The moving focus follows the four paths through the OCP community.
module.exports = function makeProjectFilm({energy,ctx,layer,pos,cue,text,rect,glow,rack,globe,line,signal,circle,dot,ice,lime,snow,steel,amber,ink}){
  const paths=[
    ['Rack & Power','What should be on','a supplier’s drawing?'],
    ['Networking','What changes in','a second building?'],
    ['Energy'],
    ['AI Computing Continuum','What can run','on the factory floor?']
  ];
  function facility(x,y,k,tint){
    pos(x,y,k,()=>{
      rect(-69,-39,138,84,ink,5,tint);
      rect(-32,-58,76,19,'#254059',3,tint);
      for(let j=0;j<2;j++) for(let i=0;i<4;i++) rect(-54+22*i,-23+23*j,13,13,tint,2);
      rect(39,5,18,38,tint,1);
    });
  }
  return function projectFilm(time){
    const starts=[0,7.39,12.41,56.2,63.19];
    const a=starts.findLastIndex(v=>time>=v);
    if(a===4){
      for(const [i,[name]] of paths.entries()){
        const u=cue(starts[4]+.19*i,.5);
        layer(u,()=>{
          const y=115+i*102;
          line([[180,271],[284,y],[365,y]],'#547488',2.5);
          dot(365,y,6,lime);
          text(name,404+(1-u)*18,y,36,snow,560,'left',504);
        });
      }
      glow(180,271,155,'#689cf7');
      circle(180,271,65,ink);ctx.strokeStyle=ice;ctx.lineWidth=2;ctx.stroke();
      text('You',180,271,33,lime,580,'center');
      return;
    }
    if(a===2){energy.scene(time);return;}
    const p=cue(starts[a]-.05,.56)*(1-cue(starts[a+1]-.4,.4));
    const [name,first,second]=paths[a];
    layer(a===0&&time<1?1:p,()=>{
      text(name,54,139,30,ice,550);
      text(first,53,246,42,snow,610);
      text(second,53,302,42,snow,610);
      for(let i=0;i<4;i++)rect(55+66*i,404,55,6,i===a?lime:'#486482',3);
      glow(730,270,235,'#4283ba');
      if(a===0){
        rack(716,265,1.14);
        layer(cue(4.05),()=>{
          for(const sign of [-1,1]){
            const x=716+sign*118;
            line([[x,101],[x,429]],ice,1.6);
            for(const y of [101,429])line([[x-9,y],[x+9,y]],lime,2.5);
          }
        });
      }else if(a===1){
        facility(602,188,.91,ice);
        const k=cue(8.14,1.2);
        layer(k,()=>{facility(813,333,1,lime);signal(602,230,602,332);signal(602,332,743,332);});
      }else{
        for(let i=0;i<8;i++){
          const x=535+i*45;
          circle(x,349,14,'#254365');circle(x,349,4,ice);
        }
        line([[518,330],[870,330]],ice,4);
        for(let i=0;i<3;i++){
          const px=540+(i*107+(time-starts[3])*32)%321;
          rect(px-12,274,26,52,'#41809b',5,ice);rect(px-6,259,14,16,'#41809b',3,ice);rect(px-9,254,20,7,lime,2);
        }
        line([[764,214],[764,133],[681,133],[681,166]],steel,6);
        rect(655,166,52,31,ink,5,ice);rect(671,197,20,9,lime,2);
        line([[681,212],[657,250]],'#a8efab',1.6);line([[681,212],[705,250]],'#a8efab',1.6);
        text('Space, power and support',696,417,23,ice,530,'center');
      }
    });
  };
};
