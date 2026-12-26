# Four-way arrow icons for the bottom arc (Ofir 2026-12-26 16:42: "show me some four-way arrow icons or something that could work here")
import importlib.util,math
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
sa=importlib.util.spec_from_file_location('pa','pad-arcs.py');pa=importlib.util.module_from_spec(sa);sa.loader.exec_module(pa)
from PIL import Image,ImageDraw,ImageFont
R=sf.R;P=sf.P;DIR=[0,math.pi/2,math.pi,-math.pi/2]
def rot(pts,a,cx=0,cy=0): c,s=math.cos(a),math.sin(a);return [(cx+x*c-y*s,cy+x*s+y*c) for x,y in pts]
def ln(d,pts,k,w):
    q=[P(*p) for p in pts];d.line(q,fill=k,width=w,joint='curve')
    for x,y in q: d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=k)
def poly(d,pts,k,rd=.008):
    q=[P(*p) for p in pts];d.polygon(q,fill=k);w=int(2*rd*R);d.line(q+q[:2],fill=k,width=w,joint='curve')
    for x,y in q: d.ellipse((x-w/2,y-w/2,x+w/2,y+w/2),fill=k)
def dot(d,x,y,r,k): x,y=P(x,y);r*=R;d.ellipse((x-r,y-r,x+r,y+r),fill=k)
def icon(im,n,ink,bg,name):
    al=im.split()[3];b=im.convert('RGB');k=sf.hx(ink);g=sf.hx(bg);d=ImageDraw.Draw(b);d.rectangle((*P(-.3,.73),*P(.3,.86)),fill=g);c=.745;w=9
    around=n in(7,8,9);ty=.80 if around else .905
    if n==1:
        for a in DIR: ln(d,rot([(0,0),(.09,0)],a,0,c),k,w);ln(d,rot([(.062,-.03),(.092,0),(.062,.03)],a,0,c),k,w)
    if n==2:
        for a in DIR: ln(d,rot([(.061,-.030),(.092,0),(.061,.030)],a,0,c),k,w)
    if n==3:
        for a in DIR: poly(d,rot([(.042,-.028),(.084,0),(.042,.028)],a,0,c),k)
    if n==4:
        dot(d,0,c,.021,k)
        for a in DIR: poly(d,rot([(.050,-.030),(.086,0),(.050,.030)],a,0,c),k,.006)
    if n==5:
        m=sf.mix(g,k,.30)
        for q in((.092,.034),(.034,.092)): d.rounded_rectangle((*P(-q[0],c-q[1]),*P(q[0],c+q[1])),.016*R,fill=m)
        for a in DIR: poly(d,rot([(.054,-.017),(.075,0),(.054,.017)],a,0,c),k,.004)
    if n==6:
        for a in DIR: ln(d,rot([(.030,0),(.092,0)],a,0,c),k,w);ln(d,rot([(.066,-.026),(.092,0),(.066,.026)],a,0,c),k,w)
    if n==7:
        for x,y,a in((.34,ty,0),(-.34,ty,math.pi),(0,.688,-math.pi/2),(0,.912,math.pi/2)): poly(d,rot([(-.024,-.042),(.024,0),(-.024,.042)],a,x,y),k)
    if n==8:
        A,B,X,Y=pa.shape(.085);t=.085;xs=[X-t+t*i/20 for i in range(21)]
        for s in(1,-1): poly(d,[(s*x,pa.up(B,x)) for x in xs]+[(s*x,pa.lo(A,x)) for x in xs[::-1]],k,.005)
        u,l=pa.up(B,0),pa.lo(A,0);poly(d,[(-.06,u+.036),(0,u),(.06,u+.036)],k,.005);poly(d,[(-.06,l-.036),(0,l),(.06,l-.036)],k,.005)
    if n==9:
        for x,y,a in((.33,ty,0),(-.33,ty,math.pi),(0,.690,-math.pi/2),(0,.912,math.pi/2)): ln(d,rot([(-.034,-.034),(0,0),(-.034,.034)],a,x+(.01 if a==0 else -.01 if a==math.pi else 0),y-(.012 if a==-math.pi/2 else -.012 if a==math.pi/2 else 0)),k,w)
    if n==10:
        x,y=P(0,c);r=.108*R;d.ellipse((x-r,y-r,x+r,y+r),outline=k,width=7)
        for a in DIR: ln(d,rot([(.048,-.024),(.072,0),(.048,.024)],a,0,c),k,8)
    if n==11:
        for a in DIR:
            o=[(.018+.072*i/12,.026*math.sin(math.pi*(i/12)**.75)) for i in range(13)];poly(d,rot(o+[(x,-y) for x,y in o[::-1]],a,0,c),k,.003)
    if n==12:
        for a in DIR: ln(d,rot([(.030,-.016),(.047,0),(.030,.016)],a,0,c),sf.mix(g,k,.5),8);ln(d,rot([(.062,-.030),(.092,0),(.062,.030)],a,0,c),k,w)
    d.text(P(0,ty),name,font=sf.f(.066 if around else .060),fill=k,anchor='mm');b.putalpha(al);return b
NM=['Move cross','Four small corners','Four triangles','Triangles and a dot','Game pad','Four arrows','Triangles around the name','Your shape, filled in','Corners around the name','In a circle','Petals','Double']
if __name__=='__main__':
    X,K='#3FD6C8','#06332F';base=[sf.poem(X,K,sf.LONG,('#F0EDC2','#494612'),(K,X),(K,X)),sf.qr('above')]
    Wd=620;x0,y0=P(-.80,.50);x1,y1=P(.80,1.03);H=int(Wd*(y1-y0)/(x1-x0));o=Image.new('RGB',(3*(Wd+24)+24,4*(H+70)+16),(24,24,28));d=ImageDraw.Draw(o);T=ImageFont.truetype(sf.F+'SemiBold.otf',32)
    for i,n in enumerate(NM):
        x=24+(i%3)*(Wd+24);y=10+(i//3)*(H+70);m=icon(base[0],i+1,X,K,'Any text').crop((int(x0),int(y0),int(x1),int(y1))).resize((Wd,H),Image.LANCZOS)
        d.text((x+Wd/2,y+28),'%d  %s'%(i+1,n),font=T,fill=(200,211,234),anchor='mm');o.paste(m,(x,y+56),m)
    o.save('/mnt/project-files/puck-firmware/previews/pad-icons.png',optimize=True)
