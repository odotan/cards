# The pad: left and right are the open corners of the arc's own inset shape, up and down open right angles (Ofir 2026-12-26 16:45: shape and direction of 8, open like 9)
import importlib.util,math
def mod(n,f):
    s=importlib.util.spec_from_file_location(n,f);m=importlib.util.module_from_spec(s);s.loader.exec_module(m);return m
pi=mod('pi','pad-icons.py');sf,pa=pi.sf,pi.pa
from PIL import Image,ImageDraw,ImageFont
P,R=sf.P,sf.R;M,TIP,V,W=.085,.088,.040,10
def pad(im,ink,bg,name):
    al=im.split()[3];b=im.convert('RGB');k=sf.hx(ink);g=sf.hx(bg);d=ImageDraw.Draw(b);d.rectangle((*P(-.3,.73),*P(.3,.86)),fill=g)
    A,B,X,Y=pa.shape(M);xs=[X-TIP+TIP*i/24 for i in range(25)]
    for s in(1,-1): pa.stroke(d,[(s*x,pa.up(B,x)) for x in xs]+[(s*x,pa.lo(A,x)) for x in xs[::-1][1:]],k,W)
    u,l=pa.up(B,0),pa.lo(A,0)
    pa.stroke(d,[(-V,u+V),(0,u),(V,u+V)],k,W);pa.stroke(d,[(-V,l-V),(0,l),(V,l-V)],k,W)
    d.text(P(0,(u+l)/2),name,font=sf.f(.066),fill=k,anchor='mm');b.putalpha(al);return b
COL=[('Turquoise','#3FD6C8','#06332F'),('Sunflower','#FFC62E','#3A2A05'),('Coral','#FF8078','#43120F'),('Ocean blue','#1673E6','#FFFFFF')]
def poem(x,k,L=sf.LONG,big=False): return pad(sf.poem(x,k,L,('#F0EDC2','#494612'),(k,x),(k,x),'plain',big),x,k,'Any text')
coin=lambda:pad(sf.qr('above'),'#494612','#F0EDC2','Addresses')
if __name__=='__main__':
    Wd=1130;x0,y0=P(-.80,.50);x1,y1=P(.80,1.03);H=int(Wd*(y1-y0)/(x1-x0));D=560;o=Image.new('RGB',(4*(D+24)+24,H+D+170),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',34);c=(200,211,234)
    for i,(n,m) in enumerate((('On the poem screen',poem(*COL[0][1:])),('On the coin screen',coin()))):
        q=m.crop((int(x0),int(y0),int(x1),int(y1))).resize((Wd,H),Image.LANCZOS);x=24+i*(Wd+38);d.text((x+Wd/2,34),n,font=T,fill=c,anchor='mm');o.paste(q,(x,62),q)
    for i,(n,m) in enumerate([('With '+n.lower(),poem(x,k)) for n,x,k in COL]):
        q=m.resize((D,D),Image.LANCZOS);x=24+i*(D+24);d.text((x+D/2,H+106),n,font=T,fill=c,anchor='mm');o.paste(q,(x,H+134),q)
    o.save('/mnt/project-files/puck-firmware/previews/pad-final.png',optimize=True)
