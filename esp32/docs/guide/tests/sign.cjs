// node sign.cjs out.png : the signing steps: listening, Check, a hold let go early, a full hold; then the screens with Next
const H=require('./h.cjs'),h=H(360),o=[],T=h.t,s=()=>o.push(h.snap());h.step(50);h.press('Off');T.jump(2);h.step(200);T.travel(T.listen);
const until=(f,n=900)=>{while(!f()&&n--)h.step(33);if(n<0)console.log('never',f)};
until(()=>T.st.bar?.t==='Part 1 of 4');h.step(400);s();until(()=>T.st.bar?.t==='Part 3 of 4');h.step(400);s();until(()=>T.here===T.check&&!T.go);h.step(600);s();
h.ev('pointerdown',0,155);h.step(700);s();h.ev('pointerup',0,155);h.step(1200);s();console.log('let go: still on',T.here.name,T.st.open);
h.ev('pointerdown',0,155);h.step(1650);s();h.step(600);s();h.step(150);s();h.ev('pointerup',0,155);h.step(1500);s();console.log('now on',T.here.id);
T.jump(2);h.step(100);T.travel(T.check);h.step(2500);h.tap(-155,-4);h.step(2500);console.log('left circle leads to',T.here.name);
h.press('On');T.jump(2);h.step(100);T.travel(T.check);h.step(4200);s();h.ev('pointerdown',0,155);h.step(800);s();h.ev('pointerup',0,155);h.step(900);
for(const i of[0,1]){T.jump(1);h.step(100);T.travel(T.HOME.kids[0].kids[0].kids[i]);h.step(1500);h.press('Off');h.step(900);s();h.press('On')}
h.tap(155,-4);h.step(300);s();h.step(1400);h.press('Off');h.step(800);s();console.log('Next leads to',T.here.id);h.tap(155,-4);h.step(250);s();h.step(1600);s();console.log('then',T.here.id);
T.jump(3);h.step(1);h.press('Off');until(()=>T.st.bar?.at===-1);h.step(500);s();until(()=>T.st.bar?.t==='Play it again');h.step(500);s();h.press('On');h.step(300);
if(h.errs.length)console.log(h.errs[0].stack||h.errs[0]);H.sheet(o,5,process.argv[2],300);
