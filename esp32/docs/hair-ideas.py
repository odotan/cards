import math,glob
from PIL import Image,ImageDraw,ImageFont
src=open('/mnt/project-files/puck-firmware/docs/headphone-shapes.py').read().split("def face(")[0];exec(src)
E=190
def chain(*segs):
    o=[]
    for s in segs:o+=bez(s,40)
    return o
quiff=chain([(113,166),(106,120),(118,88),(150,82)],[(150,82),(176,76),(180,52),(222,50)],[(222,50),(258,50),(262,82),(244,92)],[(244,92),(262,108),(262,140),(255,166)],
            [(255,166),(249,150),(247,136),(238,126)],[(238,126),(214,122),(196,124),(176,112)],[(176,112),(168,124),(140,124),(130,128)],[(130,128),(121,138),(119,152),(113,166)])
sp=[(112,166),(104,132),(116,134),(106,102),(126,110),(122,76),(146,92),(152,58),(172,82),(188,50),(200,82),(222,60),(222,92),(248,78),(242,108),(264,104),(252,134),(264,134),(256,166),(248,132),(232,118),(220,130),(206,116),(192,130),(176,116),(160,130),(148,118),(134,128),(120,136)]
def hair(d,k):
    if k in(0,1):
        p=[(x*S,y*S) for x,y in quiff]
        if k==0: line(d,quiff+quiff[:1],5); line(d,bez([(150,100),(182,98),(196,74),(226,72)]),4)
        else: d.polygon(p,fill=L); line(d,bez([(146,102),(182,102),(196,76),(230,74)]),4,D)
    if k==2:
        for x,y,r in [(117,150,11),(114,130,13),(121,108,15),(138,90,17),(162,78,18),(188,74,18),(213,80,18),(235,94,17),(249,113,14),(254,133,12),(251,152,10),(150,108,15),(175,104,17),(202,104,17),(226,113,14)]:
            d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=L)
        for x,y,r,a in [(140,92,8,200),(165,80,9,190),(191,77,9,200),(216,84,8,210),(175,104,8,20),(203,104,8,30),(237,100,7,200),(122,112,7,190)]:
            d.arc([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],a,a+230,fill=D,width=3*S)
    if k==3: d.polygon([(x*S,y*S) for x,y in sp],fill=L)
def face(k,ph,hat):
    im=Image.new('RGB',(368*S,368*S),BG);d=ImageDraw.Draw(im);d.ellipse([4*S,4*S,364*S,364*S],fill=D)
    hair(d,k)
    by=106;cx0,cx1,h=(130,238,64)
    b=rrect(109,259,86,170,30)
    if ph:
        d.rectangle([80*S,104*S,109*S,180*S],fill=D);d.rectangle([259*S,104*S,290*S,180*S],fill=D)
    if hat:
        d.rectangle([90*S,30*S,280*S,by*S],fill=D)
    if ph:
        q=[p for p in b if p[1]>by] if hat else b
        for side in ([p for p in q if p[0]<184],[p for p in q if p[0]>=184]) if hat else (q,):
            line(d,side,13,D);line(d,side,6)
        if not hat: line(d,[(150,86),(218,86)],22,D);line(d,[(150,86),(218,86)],15)
    if hat:
        line(d,bez([(cx0-32,by-6),(cx0+9,by+1),(cx1-9,by+1),(cx1+32,by-6)]),5)
        line(d,[(cx0,by-3)]+bez([(cx0+1,by-10),(cx0+5,by-h),(cx1-5,by-h),(cx1-1,by-10)])+[(cx1,by-3)],5)
    def el(x,y,r,c):d.ellipse([(x-r)*S,(y-r)*S,(x+r)*S,(y+r)*S],fill=c)
    for x in(153,215): el(x,E,25,L);el(x,E,11,D)
    el(184,E+27,6,L)
    line(d,bez([(131,153),(147,144),(160,145),(173,149)]),7);line(d,bez([(195,149),(208,145),(221,144),(237,153)]),7)
    line(d,bez([(158,236),(172,258),(196,258),(210,236)]),5)
    if ph:
        for x in(95,245):
            d.rounded_rectangle([(x-3)*S,(E-25)*S,(x+30)*S,(E+30)*S],radius=11*S,fill=D);d.rounded_rectangle([x*S,(E-22)*S,(x+27)*S,(E+27)*S],radius=9*S,fill=L)
        for x in(153,215): el(x,E,25,L);el(x,E,11,D)
    for s in(-1,1):
        line(d,bez([(184+s*10,275),(184+s*30,260),(184+s*43,254),(184+s*42,270)])+bez([(184+s*42,270),(184+s*39,282),(184+s*42,294)])+bez([(184+s*42,294),(184+s*43,310),(184+s*30,304),(184+s*10,289)]),5)
    d.rounded_rectangle([174*S,272*S,194*S,292*S],radius=7*S,outline=L,width=5*S)
    return im.crop((44*S,24*S,324*S,324*S)).resize((266,285),Image.LANCZOS)
W=ImageFont.truetype(f,20)
o=Image.new('RGB',(1140,1240),BG);d=ImageDraw.Draw(o)
for r,n in enumerate(('Just hair','Headphones','Hat','Both')): d.text((28,44+r*300+142),'',font=W,fill=L)
for i,n in enumerate(('1  Quiff, line','2  Quiff, solid','3  Curls','4  Messy')):
    for r,(ph,h) in enumerate(((0,0),(1,0),(0,1),(1,1))): o.paste(face(i,ph,h),(12+i*282,46+r*298))
    d.text((145+i*282,24),n,font=W,fill=L,anchor='mm')
o.save('/mnt/project-files/puck-firmware/previews/hair-ideas.png')
