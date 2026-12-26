exec(open('/mnt/project-files/puck-firmware/docs/hair-ideas.py').read().split("\ndef face(")[0])
def face(v,hairon,hat):
    im=Image.new('RGB',(368*S,368*S),BG);d=ImageDraw.Draw(im);d.ellipse([4*S,4*S,364*S,364*S],fill=D)
    def el(x,y,r,c):d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=c)
    def rr(x0,y0,x1,y1,r,c):d.rounded_rectangle([x0*S,y0*S,x1*S,y1*S],radius=r*S,fill=c)
    if hairon: hair(d,1)
    top=84
    if hat:
        by=112;d.rectangle([90*S,30*S,280*S,by*S],fill=D);top=48
        line(d,bez([(104,by-6),(142,by+1),(226,by+1),(264,by-6)]),5)
        line(d,[(134,by-3)]+bez([(135,by-10),(139,by-58),(229,by-58),(233,by-10)])+[(234,by-3)],5)
        x0,x1=98,270;r=58
    else: x0,x1=102,266;r=46
    if hairon: # keep hair inside the arms
        d.rectangle([70*S,124*S,(x0+3)*S,185*S],fill=D);d.rectangle([(x1-3)*S,124*S,300*S,185*S],fill=D)
    e=150
    b=rrect(x0,x1,top,e,r)
    if v==0:
        line(d,b,22,D);line(d,b,15);line(d,b,6,D)
    elif v==1:
        line(d,b,13,D);line(d,b,6)
        t=[p for p in b if p[1]<top+r*.62];line(d,t,23,D);line(d,t,16)
    else:
        line(d,b,19,D);line(d,b,12)
    for s,x in((-1,x0),(1,x1)):
        # cup: outer shell and the cushion against the head
        o=x+s*3
        rr(min(o-s*14,o+s*17)-3,155,max(o-s*14,o+s*17)+3,225,14,D)
        a,c=sorted((o-s*2,o+s*17));rr(a,158,c,222,9 if v!=2 else 9,L)
        a,c=sorted((o-s*14,o-s*5));rr(a,163,c,217,4,L)
        line(d,[(x,e-6),(x,160)],10 if v!=1 else 7)
    if v==2:
        line(d,bez([(x0-8,220),(x0-4,262),(130,262),(146,246)]),5);el(148,244,7,L)
    for x in(153,215): el(x,E,27,D);el(x,E,24,L);el(x,E,11,D)
    el(184,E+27,6,L)
    line(d,bez([(131,153),(147,144),(160,145),(173,149)]),7);line(d,bez([(195,149),(208,145),(221,144),(237,153)]),7)
    m=6 if v==2 else 0
    line(d,bez([(160+m,236),(173+m,256),(196+m,256),(210,236)]),5)
    for s in(-1,1):
        line(d,bez([(184+s*10,279),(184+s*30,264),(184+s*43,258),(184+s*42,274)])+bez([(184+s*42,274),(184+s*39,286),(184+s*42,298)])+bez([(184+s*42,298),(184+s*43,314),(184+s*30,308),(184+s*10,293)]),5)
    d.rounded_rectangle([174*S,276*S,194*S,296*S],radius=7*S,outline=L,width=5*S)
    return im.crop((34*S,24*S,334*S,324*S)).resize((330,330),Image.LANCZOS)
o=Image.new('RGB',(1040,1070),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(f,20)
for i,n in enumerate(('1  Double band','2  Big pad','3  With a microphone')):
    d.text((180+i*342,24),n,font=W,fill=L,anchor='mm')
    for j,(h,t) in enumerate(((0,0),(1,0),(1,1))): o.paste(face(i,h,t),(15+i*342,46+j*340))
o.save('/mnt/project-files/puck-firmware/previews/headphones-real.png')
