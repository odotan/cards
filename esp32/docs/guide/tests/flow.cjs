// node flow.cjs out.png: presses the real buttons through the whole way of making a wallet and of signing, and says which screen it is on
const H=require('./h.cjs'),out=process.argv[2],h=H(360),o=[],log=[];h.step(50);const T=h.t;h.t.closeIntro(),see=(ms,n=1)=>{for(let i=0;i<n;i++){h.step(ms);o.push(h.snap());log.push(T.here.id+(T.G.speaking?'*':''))}};
const kid=i=>{const b=T.place(T.here.kids[i]);h.tap(b.d?b.x*180*.82:b.x*180,b.d?b.y*180*.82:b.y*180)};
see(2600);kid(0);see(1600);see(1800);kid(0);see(3500);kid(1);see(1300);see(1900);see(1500);see(4500);h.tap(45,152);see(700);see(700);see(2400);h.tap(45,152);see(1500);see(2500);kid(0);see(700);see(3500);kid(0);see(1400);see(2000);see(5000);see(4200);see(1500);see(1500);see(2200);see(1800);see(4000);
h.ev('pointerdown',45,152);see(900);h.step(800);h.ev('pointerup',45,152);see(500);see(1500);see(2500);see(4000);h.tap(0,152);see(600);see(1200);see(1500);
if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);console.log(log.join(' '));H.sheet(o,7,out,200);
