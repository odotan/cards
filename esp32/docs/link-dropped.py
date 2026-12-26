# Everything dropped onto each other at random, as in the app (Ofir 2026-12-26 17:17: "kind of scattered around, kind of like randomly... somewhat overlapping... the big circles and the small circles")
exec(open('link-eth.py').read().split("\nif __name__")[0])
import random,math,sys
CO=['btc','eth','xrp','sol','doge','zec']
# what must stay in sight: boxes (x0,y0,x1,y1) round his face and hands, the poem's words, the code; set from the big circles
def tries(seed):
    r=random.Random(seed);j=lambda a:r.uniform(-a,a)
    H=(672+j(10),318+j(18),204);A=(985+j(22),170+j(14),156);B=(1020+j(24),472+j(8),160);big=[('him',*H),('pE0',*A),('qE',*B)];r.shuffle(big)
    hx,hy,_=H;ax,ay,_=A;bx,by,_=B
    keep=[(hx-105,hy-150,hx+105,hy+165),(hx-190,hy-15,hx-105,hy+85),(hx+100,hy-85,hx+190,hy+12),(ax-88,ay-128,ax+88,ay+52),(bx-78,by-130,bx+78,by+78),(20,95,430,535)]
    for n,(x0,y0,x1,y1) in (('him',keep[0]),('him',keep[1]),('him',keep[2]),('pE0',keep[3]),('qE',keep[4])):   # no big circle hides another's own
        me=[i for i,b in enumerate(big) if b[0]==n][0]
        for b in big[me+1:]:
            qx,qy=min(max(b[1],x0),x1),min(max(b[2],y0),y1)
            if math.hypot(qx-b[1],qy-b[2])<b[3]+4: return None
    it=[];sz=[62,56,52,48,44,40];r.shuffle(sz)
    for c,rad in sorted(zip(CO,sz),key=lambda t:-t[1]):
        best=None
        for _ in range(1500):
            x,y=r.uniform(430,1195),r.uniform(18,612);ok=all(math.hypot(min(max(x,a),q)-x,min(max(y,b),e)-y)>rad+3 for a,b,q,e in keep)
            if not ok or x+rad>1212 or y-rad<-14 or y+rad>644: continue
            ov=[(R+rad-math.hypot(x-u,y-v))/(2*rad) for u,v,R in [(b[1],b[2],b[3]) for b in big]+[(i[1],i[2],i[3]) for i in it]];t=[o for o in ov if o>0]
            if not t or max(ov[:3])>.55 or any(o>.26 for o in ov[3:]): continue
            free=sum(1 for i in it if math.hypot(x-i[1],y-i[2])<210);s=len(t)*.22+r.random()-.30*free
            if best is None or s>best[0]: best=(s,x,y)
        if not best: return None
        hid=sum(max(0,(b[3]+rad-math.hypot(best[1]-b[1],best[2]-b[2]))/(2*rad)) for b in big);it.append((c,best[1],best[2],rad,r.uniform(-24,24),hid>.34 or r.random()<.5))  # each coin shows its logo
    return big,it
def draw(seed):
    t=tries(seed)
    if not t: return None
    big,it=t;sys.argv=['x','0','/tmp/none.png'];g={'__name__':'c'};a,b=src.split("if kind == '1'");exec(a,g);im=g['im'];FB=FACE.resize((2400,1260),Image.LANCZOS)
    def co(c,x,y,rad,ang,_):
        q=g['COINS'][c];U,CP=g['U'],g['CP'];n=q['r']*U-1.5;p=CP.crop(tuple(round(v) for v in(q['x']*U-n,q['y']*U-n,q['x']*U+n,q['y']*U+n))).rotate(ang,Image.BICUBIC);m=p.size[0]/2;g['disc'](p,m,m,m-1,x,y,rad,9)
    for i in it:
        if not i[5]: co(*i)
    for k,x,y,R in big: g['disc'](FB,1370,630,427,x,y,R,20) if k=='him' else g['screen']('sq_'+k,x,y,R)
    for i in it:
        if i[5]: co(*i)
    g['d']=ImageDraw.Draw(im);exec(b[b.index("for y, t, w, px"):].split('\nim.resize')[0],g);return im.resize((1200,630),Image.LANCZOS)
if __name__=='__main__':
    S=[int(v) for v in sys.argv[2:]] if len(sys.argv)>2 else None;w,h=600,315;O=sys.argv[1] if S else '/tmp/drop.png';f=[]
    s=0
    while len(f)<(len(S) if S else 9) and s<400:
        k=S[len(f)] if S else s;s+=1;a=list(sys.argv);im=draw(k);sys.argv=a
        if im: f.append((k,im))
    if S: w,h=900,472
    C=2 if S else 3;R=(len(f)+C-1)//C;o=Image.new('RGB',(C*w+(C+1)*10,R*(h+50)+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26)
    for i,(k,im) in enumerate(f):
        if S: im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-dropped-%d.png'%(i+1),optimize=True)
        x=10+(i%C)*(w+10);y=(i//C)*(h+50);d.text((x+8,y+26),str(i+1) if S else 's%d'%k,font=W,fill=L,anchor='lm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+50))
    o.save(O,optimize=True)
