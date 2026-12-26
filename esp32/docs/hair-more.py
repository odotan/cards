exec(open('/mnt/project-files/puck-firmware/docs/hair-ideas.py').read().split("\ndef face(")[0])
def tufts(tips,base,bend):
    # each tuft: a curved lock from the head out to its tip and back
    o=[]
    for (tx,ty),(a,b) in zip(tips,zip(base,base[1:])):
        m=((a[0]+tx)/2+bend*(ty-a[1])*.25,(a[1]+ty)/2-bend*(tx-a[0])*.25-4);n=((b[0]+tx)/2+bend*(ty-b[1])*.30,(b[1]+ty)/2-bend*(tx-b[0])*.30)
        o+=bez([a,m,(tx,ty)],16)+bez([(tx,ty),n,b],16)
    return o
STY=0
def messy(d,v):
    if STY==1:   # loose strands, one line each
        for p in ([(150,112),(140,92),(122,84),(112,92)],[(162,108),(152,80),(134,66),(120,68)],[(176,106),(172,74),(158,54),(144,50)],[(190,106),(194,74),(188,54),(200,42)],[(204,107),(214,80),(218,62),(236,56)],[(217,110),(232,92),(244,80),(258,84)]): line(d,bez(p),6)
        return
    if STY==2:   # short and messy, one shape
        a=[(122,132),(118,108),(128,92),(148,84),(168,80),(190,80),(212,83),(232,92),(246,108),(246,132)]
        t=[(106,116),(108,92),(128,72),(152,62),(182,58),(212,60),(240,70),(260,90),(262,118)]
        fr=[(246,132),(232,122),(214,117),(196,120),(178,114),(160,118),(142,119),(122,132)];ft=[(243,142),(224,131),(203,131),(188,128),(168,130),(150,132),(126,143)]
        p=tufts(t,a,-.7)+tufts(ft,fr,-.5);d.polygon([(x*S,y*S) for x,y in p],fill=L);return
    if STY==3:   # a mop falling to one side
        p=chain([(116,146),(108,104),(134,72),(186,70)],[(186,70),(236,70),(262,100),(252,146)],[(252,146),(248,132),(242,124),(236,120)],[(236,120),(238,130),(234,136),(228,139)],[(228,139),(226,126),(218,118),(208,114)],[(208,114),(208,126),(202,134),(192,138)],[(192,138),(190,122),(182,114),(172,110)],[(172,110),(166,126),(154,134),(140,136)],[(140,136),(146,126),(146,120),(144,116)],[(144,116),(136,126),(126,136),(116,146)])
        d.polygon([(x*S,y*S) for x,y in p],fill=L)
        for q in ([(186,70),(176,60),(178,50),(190,48)],[(192,72),(190,60),(198,54),(208,56)]): line(d,bez(q),6)
        return

    if v==0: d.polygon([(x*S,y*S) for x,y in sp],fill=L);return
    base=[(114,150),(112,128),(120,108),(136,94),(156,86),(178,82),(200,84),(222,92),(240,106),(252,126),(254,150)]
    tips=[(98,134),(98,104),(110,80),(134,62),(166,50),(204,48),(238,58),(260,82),(270,110),(268,140)]
    fr=[(254,150),(246,130),(232,120),(214,118),(196,122),(178,116),(160,118),(142,120),(126,130),(114,150)]
    ft=[(252,166),(240,136),(226,134),(204,137),(188,133),(168,136),(150,133),(134,138),(114,168)]
    if v==1:
        p=tufts(tips,base,-1)+tufts(ft,fr,-.6);d.polygon([(x*S,y*S) for x,y in p],fill=L)
    else:
        line(d,tufts(tips,base,-1),5);line(d,tufts(ft,fr,-.6),5)
def face(v,hairon,hat,hp=True):
    im=Image.new('RGB',(368*S,368*S),BG);d=ImageDraw.Draw(im);d.ellipse([4*S,4*S,364*S,364*S],fill=D)
    def el(x,y,r,c):d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=c)
    def rr(x0,y0,x1,y1,r,c):d.rounded_rectangle([x0*S,y0*S,x1*S,y1*S],radius=r*S,fill=c)
    if hairon: messy(d,v)
    top=84
    if hat:
        by=112;d.rectangle([80*S,30*S,290*S,by*S],fill=D);top=50
        # no locks at the sides under a hat: only the fringe stays
        d.rectangle([80*S,100*S,124*S,185*S],fill=D);d.rectangle([242*S,100*S,290*S,185*S],fill=D)
        if hat==1:   # cap, peak to one side
            line(d,[(122,by)]+bez([(120,by-20),(122,56),(246,56),(246,by-20)])+[(246,by)],5)
            line(d,bez([(122,by),(160,by-9),(210,by-9),(246,by)]),5)
            line(d,bez([(246,by-14),(276,by-16),(300,by-6),(304,by+6)])+bez([(304,by+6),(290,by),(262,by-1),(246,by)]),5)
            line(d,bez([(184,60),(170,74),(166,92),(166,by-6)]),4);el(184,58,5,L)
        if hat==4:   # peak to the front
            line(d,[(124,by)]+bez([(122,by-20),(124,54),(244,54),(246,by-20)])+[(244,by)],5)
            line(d,bez([(184,64),(160,78),(154,92),(153,by-4)]),4);line(d,bez([(184,64),(208,78),(214,92),(215,by-4)]),4);el(184,62,5,L)
            p=bez([(116,by+12),(122,by-12),(246,by-12),(252,by+12)])+bez([(252,by+12),(226,by+3),(142,by+3),(116,by+12)]);d.polygon([(x*S,y*S) for x,y in p],fill=L);line(d,p,5)
        if hat==5:   # back to front
            line(d,[(122,by)]+bez([(120,by-20),(122,54),(246,54),(248,by-20)])+[(246,by)],5)
            line(d,[(122,by),(246,by)],5);line(d,bez([(160,by),(162,by-26),(206,by-26),(208,by)]),5)
            line(d,bez([(184,64),(150,70),(140,88),(138,by-4)]),4);line(d,bez([(184,64),(218,70),(228,88),(230,by-4)]),4);el(184,62,5,L)
        if hat==6:   # his first round hat
            line(d,bez([(108,by-7),(142,by+1),(226,by+1),(260,by-7)]),5)
            line(d,[(136,by-3)]+bez([(137,by-10),(141,by-60),(227,by-60),(231,by-10)])+[(232,by-3)],5)
        if hat==2:   # knitted hat with a bobble
            line(d,[(124,by-14)]+bez([(124,by-20),(126,54),(242,54),(244,by-20)])+[(244,by-14)],5)
            d.rounded_rectangle([116*S,(by-16)*S,252*S,(by+6)*S],radius=9*S,fill=L)
            for x in range(130,250,14): line(d,[(x,by-11),(x,by+1)],3,D)
            if not hp: el(184,54,12,L)
        if hat==3:   # straw hat, flat on top, with a ribbon
            line(d,[(140,by-6),(142,by-42),(226,by-42),(228,by-6)],5)
            d.polygon([(141*S,(by-20)*S),(227*S,(by-20)*S),(228*S,(by-5)*S),(140*S,(by-5)*S)],fill=L)
            line(d,[(104,by),(264,by)],7)
        x0,x1=98,270;r=58
    else: x0,x1=102,266;r=46
    if hairon and hp: # keep hair inside the arms
        d.rectangle([70*S,124*S,(x0+3)*S,185*S],fill=D);d.rectangle([(x1-3)*S,124*S,300*S,185*S],fill=D)
    e=150
    b=rrect(x0,x1,top,e,r)
    if not hp: pass
    elif v==9:
        line(d,b,22,D);line(d,b,15);line(d,b,6,D)
    elif 1:
        line(d,b,13,D);line(d,b,6)
        t=[p for p in b if p[1]<top+r*.62];line(d,t,23,D);line(d,t,16)
    else:
        line(d,b,19,D);line(d,b,12)
    for s,x in(((-1,x0),(1,x1)) if hp else ()):
        # cup: outer shell and the cushion against the head
        o=x+s*3
        rr(min(o-s*14,o+s*17)-3,155,max(o-s*14,o+s*17)+3,225,14,D)
        a,c=sorted((o-s*2,o+s*17));rr(a,158,c,222,9,L)
        a,c=sorted((o-s*14,o-s*5));rr(a,163,c,217,4,L)
        line(d,[(x,e-6),(x,160)],7)
    if 0:
        line(d,bez([(x0-8,220),(x0-4,262),(130,262),(146,246)]),5);el(148,244,7,L)
    for x in(153,215): el(x,E,27,D);el(x,E,24,L);el(x,E,11,D)
    el(184,E+27,6,L)
    line(d,bez([(131,153),(147,144),(160,145),(173,149)]),7);line(d,bez([(195,149),(208,145),(221,144),(237,153)]),7)
    m=0
    line(d,bez([(160+m,236),(173+m,256),(196+m,256),(210,236)]),5)
    for s in(-1,1):
        line(d,bez([(184+s*10,279),(184+s*30,264),(184+s*43,258),(184+s*42,274)])+bez([(184+s*42,274),(184+s*39,286),(184+s*42,298)])+bez([(184+s*42,298),(184+s*43,314),(184+s*30,308),(184+s*10,293)]),5)
    d.rounded_rectangle([174*S,276*S,194*S,296*S],radius=7*S,outline=L,width=5*S)
    return im.crop((34*S,24*S,334*S,324*S)).resize((330,330),Image.LANCZOS)

o=Image.new('RGB',(1040,1070),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(f,20)
for i,n in enumerate(('1  Loose strands','2  Short and messy','3  Mop')):
    STY=i+1
    d.text((180+i*342,24),n,font=W,fill=L,anchor='mm')
    for j,(k,h) in enumerate(((0,False),(0,True),(6,False))): o.paste(face(1,1,k,h),(15+i*342,46+j*340))
o.save('/mnt/project-files/puck-firmware/previews/hair-more.png')
