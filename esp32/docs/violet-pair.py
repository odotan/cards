# The poem screen in violet and its inverse (Ofir 2026-12-26 16:33: "let's use 5 violet and its inverse")
import importlib.util,os
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
from PIL import Image as I
VI,DK='#B596F2','#26143F';pv=(DK,VI);LV=('#D7C8EA','#2C1C40')
v=lambda L,b:sf.poem(VI,DK,L,LV,pv,pv,'plain',b);w=lambda L,b:sf.poem(DK,VI,L,(('#2C1C40','#D7C8EA') if 0 else LV),(VI,DK),(VI,DK),'plain',b)
if __name__=='__main__':
    def sq(im,n):
        o=I.new('RGB',im.size,(200,211,234));o.paste(im,(0,0),im);o.resize((1170,1170),I.LANCZOS).save(os.environ['LP']+'/'+n+'.png')
    a,b=v(sf.LONG,False),w(sf.LONG,False);sq(v(sf.SH,True),'sq_pV');sq(w(sf.SH,True),'sq_pW');sq(sf.qr('above'),'sq_qrA')
    exec(open('link-short-poem.py').read().split("if __name__=='__main__'")[0])
    D=700;o=Image.new('RGB',(1500,1300),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,28)
    for i,(n,m) in enumerate((('Violet',a),('Its inverse',b))):
        q=m.resize((D,D),Image.LANCZOS);x=30+i*740;d.text((x+D/2,34),n,font=W,fill=L,anchor='mm');o.paste(q,(x,66),q)
    for i,(n,k) in enumerate((('Link picture, violet','pV'),('Link picture, inverse','pW'))):
        im=make(((k,*A),('qrA',*B_)));im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-violet-%d.png'%(i+1),optimize=True);x=30+i*740
        d.text((x+D/2,816),n,font=W,fill=L,anchor='mm');o.paste(im.resize((D,367),Image.LANCZOS),(x,846))
    o.crop((0,0,1500,1240)).save('/mnt/project-files/puck-firmware/previews/poem-violet-pair.png',optimize=True)
