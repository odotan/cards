# Up and down at a much shallower angle (Ofir 2026-12-26 16:46); and wider (16:46); left and right stay. Drawn at three times the size, so lines are smooth
import importlib.util,math
def mod(n,f):
    s=importlib.util.spec_from_file_location(n,f);m=importlib.util.module_from_spec(s);s.loader.exec_module(m);return m
pf=mod('pf','pad-final.py');sf,pa=pf.sf,pf.pa
from PIL import Image,ImageDraw,ImageFont
S=3
def pad(im,ink,bg,name,deg,half=.085):
    C0,R0=sf.C,sf.R;b=im.resize((sf.N*S,)*2,Image.LANCZOS);sf.C,sf.R=C0*S,R0*S;pa.sf.C,pa.sf.R=sf.C,sf.R;P=sf.P
    try:
        al=b.split()[3];b=b.convert('RGB');k=sf.hx(ink);g=sf.hx(bg);d=ImageDraw.Draw(b);d.rectangle((*P(-.3,.73),*P(.3,.86)),fill=g);W=10*S
        A,B,X,Y=pa.shape(.085);T=.088;xs=[X-T+T*i/6 for i in range(7)]
        for s in(1,-1): pa.stroke(d,[(s*x,pa.up(B,x)) for x in xs]+[(s*x,pa.lo(A,x)) for x in xs[::-1][1:]],k,W)
        u,l=pa.up(B,0),pa.lo(A,0);h=half*math.tan(math.radians(deg))
        pa.stroke(d,[(-half,u+h),(0,u),(half,u+h)],k,W);pa.stroke(d,[(-half,l-h),(0,l),(half,l-h)],k,W)
        d.text(P(0,(u+l)/2),name,font=sf.f(.066),fill=k,anchor='mm');b.putalpha(al)
    finally: sf.C,sf.R=C0,R0;pa.sf.C,pa.sf.R=C0,R0
    return b
if __name__=='__main__':
    X,K=pf.COL[0][1:];base=sf.poem(X,K,sf.LONG,('#F0EDC2','#494612'),(K,X),(K,X));co=sf.qr('above');D=720;P=sf.P
    x0,y0=P(-.80,.50);x1,y1=P(.80,1.03);H=int(D*(y1-y0)/(x1-x0));o=Image.new('RGB',(3*(D+24)+24,H+D+110),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',34)
    for i,(n,a) in enumerate((('A  Shallow',(24,.10)),('B  Shallower and wider',(17,.145)),('C  Widest',(12,.20)))):
        x=24+i*(D+24);d.text((x+D/2,34),n,font=T,fill=(200,211,234),anchor='mm')
        m=pad(base,X,K,'Any text',*a).crop(tuple(int(v*S) for v in(x0,y0,x1,y1))).resize((D,H),Image.LANCZOS);o.paste(m,(x,62),m)
        q=pad(co,'#494612','#F0EDC2','Addresses',*a).resize((D,D),Image.LANCZOS);o.paste(q,(x,H+86),q)
    o.save('/mnt/project-files/puck-firmware/previews/pad-shallow.png',optimize=True)
