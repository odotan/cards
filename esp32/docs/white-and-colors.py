# Bitcoin in white, the eyes below the shine, more poem colors (Ofir 2026-12-26 16:36)
import importlib.util
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
from PIL import Image,ImageDraw,ImageFont
O='/mnt/project-files/puck-firmware/previews/';T=ImageFont.truetype(sf.F+'SemiBold.otf',30);bg=(24,24,28);L=(200,211,234)
def sheet(cells,cols,out,D):
    rows=-(-len(cells)//cols);o=Image.new('RGB',(cols*(D+24)+24,rows*(D+66)+14),bg);d=ImageDraw.Draw(o)
    for i,(n,im) in enumerate(cells):
        x=24+(i%cols)*(D+24);y=8+(i//cols)*(D+66);d.text((x+D/2,y+26),n,font=T,fill=L,anchor='mm');q=im.resize((D,D),Image.LANCZOS);o.paste(q,(x,y+50),q)
    o.save(out,optimize=True)
def q(ink,o='#F7931A'): sf.IK=ink;sf.OR=o;return sf.qr('above')
dk=(43,24,3);W=(255,255,255)
a,b,c=q(dk),q(W),q(W,'#D9730A')
for n,i in(('dark',a),('white',b),('deep',c)): i.convert('RGB').save('/tmp/q_%s.png'%n)
if __name__=='__main__':
    sheet([('White on the Bitcoin orange',b),('White on a deeper orange',c),('As it was',a)],3,O+'bitcoin-white.png',600)
    C=[('Sunflower','#FFC62E','#3A2A05'),('Tangerine','#FF9A4D','#40200A'),('Coral','#FF8078','#43120F'),('Bubblegum','#FF9BD0','#451230'),('Turquoise','#3FD6C8','#06332F'),('Lime','#BCE34A','#2A360A'),
       ('Ocean blue','#1673E6','#FFFFFF'),('Deep teal','#087F7B','#FFFFFF'),('Forest green','#1E8A45','#FFFFFF'),('Cherry red','#D92E3C','#FFFFFF'),('Hot pink','#D92C82','#FFFFFF'),('Night blue','#1C2840','#FFD23F')]
    cells=[]
    for i,(n,x,k) in enumerate(C):
        inv=(k,x) if i<6 else (('#FFFFFF',x) if i<11 else ('#FFD23F','#1C2840'))
        cells.append(('%d  %s'%(i+1,n),sf.poem(x,k,sf.LONG,('#F0EDC2','#494612'),inv,inv)))
    sheet(cells,4,O+'poem-more-colors.png',460)
