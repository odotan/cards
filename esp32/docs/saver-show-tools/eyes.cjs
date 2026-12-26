// every act, frame by frame: with no lid moving, both eyes are whole circles (12 points just inside each rim are the eye's colour), unless a hand, the hat or a marble passes
const H=require('./h.cjs');const act=process.argv[2],h=H(360,+process.argv[3]||5);const w=h.w;
const pr=w.CIRCLE_FACE;h.step(27000);let bad=0,n=0,shut=0,ex=[];h.press(act);
const x0=h.real.getContext('2d');for(let i=0;i<260;i++){w.__e=null;h.step(33.3);const E=w.__e;if(!E)continue;n++;if(E.lid>.02||E.lidR>.02){shut++;continue}const d=x0.getImageData(0,0,360,360).data;
 for(const u of[-1,1]){let m=0;for(let a=0;a<12;a++){const q=a*Math.PI/6,lx=u*1.2*E.e+Math.cos(q)*.915*E.e,ly=E.y+Math.sin(q)*.915*E.e,c=Math.cos(E.lean),s=Math.sin(E.lean),X=Math.round(180+lx*c-(ly-E.n)*s),Y=Math.round(180+E.n+lx*s+(ly-E.n)*c);if(X<0||Y<0||X>359||Y>359)continue;const v=d[(Y*360+X)*4];if(v<100)m++}if(m){bad++;if(ex.length<4)ex.push([i,u,m,E.hat])}}}
console.log(act.padEnd(16),'frames',n,'lids',shut,'eyes touched',bad,JSON.stringify(ex));
