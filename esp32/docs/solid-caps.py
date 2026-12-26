exec(open('/mnt/project-files/puck-firmware/docs/hair-ideas.py').read().split("\ndef face(")[0])
def tufts(tips,base,bend):
    # each tuft: a curved lock from the head out to its tip and back
    o=[]
    for (tx,ty),(a,b) in zip(tips,zip(base,base[1:])):
        m=((a[0]+tx)/2+bend*(ty-a[1])*.25,(a[1]+ty)/2-bend*(tx-a[0])*.25-4);n=((b[0]+tx)/2+bend*(ty-b[1])*.30,(b[1]+ty)/2-bend*(tx-b[0])*.30)
        o+=bez([a,m,(tx,ty)],16)+bez([(tx,ty),n,b],16)
    return o
def messy(d,v):
    if v==0: d.polygon([(x*S,y*S) for x,y in sp],fill=L);return
    base=[(114,150),(112,128),(120,108),(136,94),(156,86),(178,82),(200,84),(222,92),(240,106),(252,126),(254,150)]
    tips=[(98,134),(98,104),(110,80),(134,62),(166,50),(204,48),(238,58),(260,82),(270,110),(268,140)]
    fr=[(254,150),(246,130),(232,120),(214,118),(196,122),(178,116),(160,118),(142,120),(126,130),(114,150)]
    ft=[(252,166),(240,136),(226,134),(204,137),(188,133),(168,136),(150,133),(134,138),(114,168)]
    if v==1:
        p=tufts(tips,base,-1)+tufts(ft,fr,-.6);d.polygon([(x*S,y*S) for x,y in p],fill=L)
    else:
        line(d,tufts(tips,base,-1),5);line(d,tufts(ft,fr,-.6),5)
EX=0
def mini(d,k):
    # a small hat standing on the headphones' pad, a little to one side and tilted
    a=math.radians(12);cx,cy=212,79
    def T(p): return [(cx+x*math.cos(a)-y*math.sin(a),cy+x*math.sin(a)+y*math.cos(a)) for x,y in p]
    def shp(p,f):
        q=T(p);line(d,q+q[:1],11,D);d.polygon([(x*S,y*S) for x,y in q],fill=f);line(d,q+q[:1],4)
    def ln(p,w): line(d,T(p),w+6,D);line(d,T(p),w)
    if k==1:
        shp([(-19,-4),(-23,-44),(23,-44),(19,-4)],D);d.polygon([(x*S,y*S) for x,y in T([(-20,-16),(20,-16),(19,-4),(-19,-4)])],fill=L);line(d,T([(-34,-3),(34,-3)]),6)
    if k==2:
        shp([(-20,-4)]+bez([(-17,-14),(-17,-42),(-8,-42)])+bez([(-8,-42),(-3,-42),(-2,-37),(0,-37)])+bez([(0,-37),(2,-37),(3,-42),(8,-42)])+bez([(8,-42),(17,-42),(17,-14),(20,-4)]),D)
        d.polygon([(x*S,y*S) for x,y in T([(-18,-13),(18,-13),(20,-4),(-20,-4)])],fill=L);ln(bez([(-46,-20),(-34,0),(-18,-1),(0,-1)])+bez([(0,-1),(18,-1),(34,0),(46,-20)]),6)
    if k==3:
        shp([(-22,-3),(0,-48),(22,-3)],D)
        for p in ([(-16,-14),(8,-32)],[(-9,-6),(14,-20)]): line(d,T(p),4)
        x,y=T([(0,-50)])[0];d.ellipse([(x-7)*S,(y-7)*S,(x+7)*S,(y+7)*S],fill=L)
def buds(d,k):
    if k in(120,121,122,123):   # big rounded headphones: round band, tall soft cups; 121 = a hat covers the top
        cov=k in(121,123);cut=126 if k==123 else 113
        d.rectangle([60*S,146*S,103*S,240*S],fill=D);d.rectangle([265*S,146*S,308*S,240*S],fill=D)
        b=bez([(101,172),(99,58),(269,58),(267,172)],160)
        if k==122: b=bez([(97,172),(80,-16),(288,-16),(271,172)],200)   # the band goes over the cap
        for q in (([p for p in b if p[1]>cut and p[0]<184],[p for p in b if p[1]>cut and p[0]>184]) if cov else (b,)):
            line(d,q,17 if not cov else 15,D);line(d,q,9)
        for s in(-1,1):
            r=lambda a,b,t,u,q,c:d.rounded_rectangle([min(184+s*a,184+s*b)*S,t*S,max(184+s*a,184+s*b)*S,u*S],radius=q*S,fill=c)
            r(60,112,150,232,20,D);r(75,109,153,229,16,L);r(62,71,160,222,4.5,L)
        return
    if k>=70:   # square band: 70 soft corners, 71 square, 72 padded; +10 when a hat covers the top
        cov=k>=80;q=k%10
        d.rectangle([60*S,125*S,107*S,240*S],fill=D);d.rectangle([261*S,125*S,308*S,240*S],fill=D)
        b=rrect(109,259,90,172,16 if q==1 else 32)
        parts=([p for p in b if p[1]>105 and p[0]<184],[p for p in b if p[1]>105 and p[0]>184]) if cov else (b,)
        for w in parts: line(d,[p for p in w if not cov or p[1]>124],14,D);line(d,w,6)
        if q==2 and not cov: line(d,[(148,90),(220,90)],23,D);line(d,[(148,90),(220,90)],16)
        for x in(95,246):
            d.rounded_rectangle([(x-3)*S,165*S,(x+30)*S,220*S],radius=11*S,fill=D);d.rounded_rectangle([x*S,168*S,(x+27)*S,217*S],radius=9*S,fill=L)
        return
    if k in(5,6):   # the first headphones: thin round band, plain pads
        if HAIR: d.rectangle([60*S,130*S,106*S,240*S],fill=D);d.rectangle([262*S,130*S,308*S,240*S],fill=D)
        b=bez([(109,172),(109,60),(259,60),(259,172)])
        for q in (([p for p in b if p[1]>cut and p[0]<184],[p for p in b if p[1]>cut and p[0]>184]) if k==6 else (b,)): line(d,[p for p in q if k==5 or p[1]>123],14,D);line(d,q,6)
        for x in(95,246):
            d.rounded_rectangle([(x-3)*S,165*S,(x+30)*S,220*S],radius=11*S,fill=D);d.rounded_rectangle([x*S,168*S,(x+27)*S,217*S],radius=9*S,fill=L)
        return
    if k==4:   # the same headphones with no hat: the band goes over the hair
        d.rectangle([60*S,118*S,104*S,240*S],fill=D);d.rectangle([264*S,118*S,308*S,240*S],fill=D)
        b=rrect(104,264,82,150,50);line(d,b,11,D);line(d,b,4)
        t=[p for p in b if p[1]<112];line(d,t,21,D);line(d,t,14);k=3
    if k==3:   # large over-ear headphones: thin steel arms from under the brim, tall rounded cups
        for s in(-1,1):
            X=lambda p:[(184+s*a,b) for a,b in p]
            line(d,X([(80,113),(80,160)]),11,D);line(d,X([(80,113),(80,160)]),4);line(d,X([(80,140),(80,160)]),7)
            a,b=sorted((184+s*64,184+s*102));d.rounded_rectangle([(a-3)*S,151*S,(b+3)*S,231*S],radius=20*S,fill=D)
            a,b=sorted((184+s*74,184+s*102));d.rounded_rectangle([a*S,154*S,b*S,228*S],radius=13*S,fill=L)
            a,b=sorted((184+s*63,184+s*71));d.rounded_rectangle([a*S,160*S,b*S,222*S],radius=4*S,fill=L)
            a,b=sorted((184+s*86,184+s*95));d.rounded_rectangle([a*S,148*S,b*S,157*S],radius=3*S,fill=L)
        return
    # ears, and in them 1 wireless or 2 wired ear buds
    for s in(-1,1):
        X=lambda p:[(184+s*a,b) for a,b in p]
        if k==2:
            line(d,X([(74,222)]+bez([(74,230),(60,250),(22,276),(0,296)])),4)
        if k==2 and s==1:
            line(d,[(184,296),(184,345)],4)
            for t in(-1,1):
                w=bez([(184+t*10,279),(184+t*30,264),(184+t*43,258),(184+t*42,274)])+bez([(184+t*42,274),(184+t*39,286),(184+t*42,298)])+bez([(184+t*42,298),(184+t*43,314),(184+t*30,308),(184+t*10,293)])
                line(d,w+w[:1],13,D)
            for t in(-1,1):
                w=bez([(184+t*10,279),(184+t*30,264),(184+t*43,258),(184+t*42,274)])+bez([(184+t*42,274),(184+t*39,286),(184+t*42,298)])+bez([(184+t*42,298),(184+t*43,314),(184+t*30,308),(184+t*10,293)])
                d.polygon([(x*S,y*S) for x,y in w],fill=D);line(d,w,5)
            d.rounded_rectangle([174*S,276*S,194*S,296*S],radius=7*S,fill=D,outline=L,width=5*S)
        ear=bez([(62,178),(70,160),(94,166),(90,190)])+bez([(90,190),(88,204),(80,206),(76,214)])+bez([(76,214),(72,222),(62,218),(62,208)])
        line(d,X(ear),5)
        x=184+s*71;d.ellipse([(x-10)*S,181*S,(x+10)*S,201*S],fill=D);d.ellipse([(x-8)*S,183*S,(x+8)*S,199*S],fill=L)
        line(d,X([(74,194),(74,222)]),13,D);line(d,X([(74,194),(74,222)]),8)
def face(v,hairon,hat,hp=True):
    im=Image.new('RGB',(368*S,368*S),BG);d=ImageDraw.Draw(im);d.ellipse([4*S,4*S,364*S,364*S],fill=D)
    def el(x,y,r,c):d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=c)
    def rr(x0,y0,x1,y1,r,c):d.rounded_rectangle([x0*S,y0*S,x1*S,y1*S],radius=r*S,fill=c)
    if hairon: messy(d,v)
    top=84
    if hat:
        by=106;d.rectangle([80*S,30*S,290*S,by*S],fill=D);top=50
        # no locks at the sides under a hat: only the fringe stays
        d.rectangle([80*S,100*S,124*S,185*S],fill=D);d.rectangle([242*S,100*S,290*S,185*S],fill=D)
        if hat in(11,19): line(d,bez([(104,by-9),(142,by+3),(226,by+3),(264,by-9)]),17,D)   # the gap between hat and hair
        if hat==14: line(d,[(120,by),(248,by)],19,D)
        if hat==13: line(d,bez([(92,by-28),(110,by+8),(150,by+4),(184,by+4)])+bez([(184,by+4),(218,by+4),(258,by+8),(276,by-28)]),19,D)
        if hat==2: d.rectangle([110*S,by*S,258*S,(by+12)*S],fill=D)
        if hat==15: line(d,bez([(118,by),(170,by-2),(220,by-4),(284,by+8)]),21,D)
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
        def shape(p,fill=D):
            d.polygon([(x*S,y*S) for x,y in p],fill=fill);line(d,p+p[:1],5)
        def band(p): d.polygon([(x*S,y*S) for x,y in p],fill=L)
        if hat==17:   # knitted, snug under the band
            shape([(116,by-10)]+bez([(114,40),(150,56),(184,56)])+bez([(184,56),(218,56),(254,40),(252,by-10)]))
            rb=[116*S,(by-18)*S,252*S,(by+6)*S];d.rounded_rectangle(rb,radius=9*S,fill=L)
            for x in range(130,250,14): line(d,[(x,by-12),(x,by)],3,D)
        if hat in(11,18):   # top hat
            shape([(142,by-3)]+bez([(142,by-20),(136,56),(132,36)])+bez([(132,36),(160,31),(208,31),(236,36)])+bez([(236,36),(232,56),(226,by-20),(226,by-3)]))
            band([(140,by-22),(228,by-22),(227,by-4),(141,by-4)]);line(d,bez([(106,by-7),(142,by+2),(226,by+2),(262,by-7)]),6)
        if hat==19:   # short top hat, wider
            shape([(138,by-3)]+bez([(138,by-20),(134,74),(132,64)])+bez([(132,64),(160,60),(208,60),(236,64)])+bez([(236,64),(234,74),(230,by-20),(230,by-3)]))
            band([(138,by-18),(230,by-18),(230,by-4),(138,by-4)]);line(d,bez([(104,by-9),(142,by+2),(226,by+2),(264,by-9)]),6)
        if hat==20:   # bucket hat
            shape([(140,by-16)]+bez([(140,by-30),(146,58),(160,58)])+[(208,58)]+bez([(208,58),(222,58),(228,by-30),(228,by-16)]))
            shape([(138,by-16),(230,by-16)]+bez([(230,by-16),(240,by-6),(256,by+6)])+bez([(256,by+6),(220,by+12),(148,by+12),(112,by+6)])+bez([(112,by+6),(128,by-6),(138,by-16)]),L)
            line(d,bez([(126,by+1),(154,by+6),(214,by+6),(242,by+1)]),2,D)
        if hat==12:   # fedora, pinched
            shape([(134,by-3)]+bez([(136,by-24),(140,52),(162,48)])+bez([(162,48),(176,46),(178,58),(186,58)])+bez([(186,58),(194,58),(196,44),(210,46)])+bez([(210,46),(230,50),(232,by-24),(236,by-3)]))
            band([(136,by-20),(233,by-20),(236,by-3),(133,by-3)]);line(d,bez([(100,by+1),(136,by+4),(222,by+4),(270,by-14)]),7)
        if hat==13:   # cowboy
            shape([(138,by-4)]+bez([(144,by-24),(146,50),(166,46)])+bez([(166,46),(178,46),(178,56),(184,56)])+bez([(184,56),(190,56),(190,46),(202,46)])+bez([(202,46),(222,50),(224,by-24),(230,by-4)]))
            band([(142,by-18),(226,by-18),(230,by-4),(138,by-4)]);line(d,bez([(92,by-28),(110,by+8),(150,by+4),(184,by+4)])+bez([(184,by+4),(218,by+4),(258,by+8),(276,by-28)]),7)
        if hat==14:   # beret
            shape(bez([(128,by),(86,by-8),(104,62),(180,58)])+bez([(180,58),(262,56),(280,by-6),(240,by)]));line(d,[(128,by),(240,by)],9);line(d,bez([(186,58),(186,50),(190,46),(196,44)]),6)
        if hat==15:   # flat cap
            shape(bez([(126,by),(114,70),(150,58),(190,60)])+bez([(190,60),(242,62),(270,84),(270,by-6)])+bez([(270,by-6),(230,by-10),(170,by-4),(126,by)]))
            band(bez([(196,by-7),(236,by-14),(276,by-10),(284,by+8)])+bez([(284,by+8),(258,by),(226,by-2),(196,by-2)]));el(190,60,6,L)
            line(d,bez([(190,62),(170,72),(160,86),(158,by-6)]),4)
        if hat==16:   # captain
            shape(bez([(136,by-20),(104,70),(140,52),(184,52)])+bez([(184,52),(228,52),(264,70),(232,by-20)]))
            band([(134,by-22),(234,by-22),(236,by-6),(132,by-6)]);band(bez([(130,by-3),(150,by+12),(218,by+12),(238,by-3)]));el(184,by-34,8,L)
        if hat in(71,72,73,74,75):   # filled crowns: 71 solid with a gap, 72 solid with no gap, 73 half tint, 74 light tint, 75 solid crown, half tint visor
            mix=lambda t:tuple(round(a+(b-a)*t) for a,b in zip(D,L))
            cr={71:L,72:L,73:mix(.5),74:mix(.25),75:L}[hat];vi=mix(.5) if hat==75 else L
            p=bez([(113,by+9),(126,by-31),(242,by-31),(255,by+9)])+bez([(255,by+9),(224,by-6),(144,by-6),(113,by+9)])
            c=bez([(121,by-6),(114,by-74),(254,by-74),(247,by-6)])
            line(d,p+p[:1],19,D);d.rectangle([118*S,(by-26)*S,250*S,(by-8)*S],fill=D)
            d.polygon([(x*S,y*S) for x,y in c],fill=cr);line(d,c,6,L if hat in(71,72,75) else cr);el(184,by-59,5,L if hat in(71,72,75) else cr)
            b,h=(D,L) if cr==L else (L,cr)
            el(184,by-40,12,b);el(184,by-45,4.6,h)
            if hat!=72: line(d,p+p[:1],11,D)
            d.polygon([(x*S,y*S) for x,y in p],fill=vi);line(d,p+p[:1],4,vi)
            # nothing of the crown below the visor
        if hat==61:   # the same cap turned to the side: solid peak, the badge turned with it
            line(d,bez([(116,by+2),(150,by+1),(218,by+1),(252,by+2)]),17,D)
            line(d,bez([(121,by-6),(114,by-74),(254,by-74),(247,by-6)]),6);el(184,by-59,5,L)
            line(d,bez([(121,by-6),(160,by-3),(210,by-3),(247,by-6)]),6)
            for r,dy,c in((12,0,L),(4.6,-5,D)): d.ellipse([(218-r*.76)*S,(by-33+dy-r)*S,(218+r*.76)*S,(by-33+dy+r)*S],fill=c)
            p=bez([(250,by-23),(276,by-28),(304,by-16),(312,by+3)])+bez([(312,by+3),(292,by-5),(268,by-6),(250,by-5)])
            line(d,p+p[:1],10,D);d.polygon([(x*S,y*S) for x,y in p],fill=L);line(d,p+p[:1],4)
        if hat in(51,52,53,54):   # front caps with a solid peak: 51 arched, 52 bill hanging down, 53 bill and seams, 54 bill and a badge
            line(d,bez([(121,by-6),(114,by-74),(254,by-74),(247,by-6)]),6);el(184,by-59,5,L)
            if hat!=52: p=bez([(113,by+9),(126,by-31),(242,by-31),(255,by+9)])+bez([(255,by+9),(224,by-6),(144,by-6),(113,by+9)])
            else: p=bez([(115,by-4),(140,by-25),(228,by-25),(253,by-4)])+bez([(253,by-4),(246,by+17),(122,by+17),(115,by-4)])
            q=[(x,y) for x,y in p];line(d,q+q[:1],19,D);d.rectangle([118*S,(by-26)*S,250*S,(by-8)*S],fill=D)
            line(d,bez([(121,by-6),(114,by-74),(254,by-74),(247,by-6)]),6)
            if hat in(52,53): line(d,bez([(184,by-58),(160,by-50),(154,by-36),(153,by-20)]),4);line(d,bez([(184,by-58),(208,by-50),(214,by-36),(215,by-20)]),4)
            if hat==54: el(184,by-40,12,L);el(184,by-45,4.6,D)   # the badge: our circle, its hole near the top
            line(d,q+q[:1],11,D);d.polygon([(x*S,y*S) for x,y in q],fill=L);line(d,q+q[:1],4)
        if hat in(41,42,43,44):   # peak to the side: 41 a quarter turn, 42 all the way, 43 tipped up, 44 tipped down
            A=math.radians({41:0,42:0,43:-8,44:8}[hat])
            def T(p): return [(184+(x-184)*math.cos(A)-(y-by)*math.sin(A),by+(x-184)*math.sin(A)+(y-by)*math.cos(A)) for x,y in p]
            line(d,T(bez([(116,by+1),(150,by-1),(218,by-1),(252,by+1)])),17,D)
            line(d,T(bez([(124,by-6),(118,by-68),(250,by-68),(244,by-6)])),6);q=T([(184,by-55)])[0];el(q[0],q[1],5,L)
            if hat==41:
                line(d,T(bez([(124,by-6),(140,by-4),(158,by-4),(176,by-5)])),6)
                p=T(bez([(166,by-6),(190,by-32),(264,by-30),(290,by+5)])+bez([(290,by+5),(264,by-3),(210,by-1),(166,by-6)]))
            else:
                line(d,T(bez([(124,by-6),(160,by-4),(210,by-4),(246,by-6)])),6)
                p=T(bez([(243,by-22),(268,by-26),(300,by-16),(308,by-1)])+bez([(308,by-1),(290,by-7),(266,by-7),(243,by-6)]))
            d.polygon([(x*S,y*S) for x,y in p],fill=D);line(d,p+p[:1],6)
        if hat in(31,32,33):   # baseball caps in two strokes: crown and peak
            base=bez([(120,by-3),(150,by-9),(218,by-9),(248,by-3)])
            line(d,bez([(116,by+1),(150,by-1),(218,by-1),(252,by+1)]),17,D)
            line(d,bez([(124,by-6),(118,by-68),(250,by-68),(244,by-6)]),6);el(184,by-55,5,L)
            if hat==31:
                p=bez([(124,by-6),(150,by-26),(218,by-26),(244,by-6)])+bez([(244,by-6),(276,by+8),(250,by+4),(184,by+1)])+bez([(184,by+1),(118,by+4),(92,by+8),(124,by-6)])
                d.polygon([(x*S,y*S) for x,y in p],fill=D);line(d,p,6)
            if hat==32: line(d,bez([(124,by-6),(170,by-13),(240,by-14),(302,by-1)]),7)
            if hat==33: line(d,bez([(124,by-6),(150,by-3),(218,by-3),(244,by-6)]),6);line(d,bez([(162,by-5),(164,by-31),(204,by-31),(206,by-5)]),5)
        if hat in(26,21,22):   # two strokes: one for the brim, one for the crown
            brim={26:bez([(108,by-8),(142,by+3),(226,by+3),(260,by-8)]),21:bez([(92,by-28),(110,by+8),(150,by+4),(184,by+4)])+bez([(184,by+4),(218,by+4),(258,by+8),(276,by-28)]),22:bez([(106,by-7),(142,by+2),(226,by+2),(262,by-7)])}[hat]
            crown={26:bez([(138,by-5),(134,by-64),(234,by-64),(230,by-5)]),
                21:bez([(142,by-2),(148,by-24),(148,44),(166,42)])+bez([(166,42),(178,42),(178,54),(184,54)])+bez([(184,54),(190,54),(190,42),(202,42)])+bez([(202,42),(220,44),(220,by-24),(226,by-2)]),
                22:bez([(142,by-3),(142,by-20),(136,56),(132,36)])+bez([(132,36),(160,31),(208,31),(236,36)])+bez([(236,36),(232,56),(226,by-20),(226,by-3)])}[hat]
            line(d,brim,17,D);line(d,brim,6);line(d,crown,6)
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
    if hat==18: x0,x1=108,260
    b=rrect(x0,x1,top,e,r)
    if not hp: pass
    elif v==9:
        line(d,b,22,D);line(d,b,15);line(d,b,6,D)
    elif 1:
        for q in (([p for p in b if p[1]>by+4 and p[0]<184],[p for p in b if p[1]>by+4 and p[0]>184]) if hat==18 else (b,)): line(d,q,13,D);line(d,q,6)
        t=[p for p in b if p[1]<top+r*.62] if hat!=18 else [];line(d,t,23,D);line(d,t,16)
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
    if EX: buds(d,EX)
    return im.crop((34*S,24*S,334*S,324*S)).resize((330,330),Image.LANCZOS)

o=Image.new('RGB',(1724,790),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(f,19)
HAIR=1
for j,(m,e) in enumerate((('Headphones',123),('Ear buds',1))):
    for i,(n,h) in enumerate((('solid, with a line',71),('solid, no line',72),('half see-through',73),('light tint',74),('softer visor',75))):
        EX=e;x=15+i*342;y=j*390
        d.text((x+165,y+24),'%d  %s, %s'%(j*5+i+1,m,n),font=W,fill=L,anchor='mm');o.paste(face(1,1,h,False),(x,y+50))
o.save('/mnt/project-files/puck-firmware/previews/solid-caps.png')
