# The link's picture with the new QR and poem screens (Ofir 2026-12-26 16:26: "And then we can post a preview")
import importlib.util,os
sp=importlib.util.spec_from_file_location('sf','screens-fix.py');sf=importlib.util.module_from_spec(sp);sp.loader.exec_module(sf)
from PIL import Image as I
def sq(im,n):
    o=I.new('RGB',im.size,(200,211,234));o.paste(im,(0,0),im);o.resize((1170,1170),I.LANCZOS).save(os.environ['LP']+'/'+n+'.png')
sq(sf.qr('rim'),'sq_qrB');sq(sf.qr('above'),'sq_qrA')
for i,c in enumerate(sf.COL): sq(sf.poem(c[1],c[2],sf.SH,c[3],c[4],c[5],'plain',True),'sq_p%d'%(i+1))
exec(open('link-short-poem.py').read().split("if __name__=='__main__'")[0])
V7=[('Yellow poem and Bitcoin code',(('p1',*A),('qrA',*B_))),('Pink poem and Bitcoin code',(('p2',*A),('qrA',*B_))),('Violet poem and Bitcoin code',(('p5',*A),('qrA',*B_))),('Yellow poem and Home',(('p1',*A),('home',*B_)))]
w,h=900,472;o=Image.new('RGB',(2*w+30,2*(h+50)+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26)
for i,(n,q) in enumerate(V7):
    im=make(q);im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-new-%d.png'%(i+1),optimize=True);x=10+(i%2)*(w+10);y=(i//2)*(h+50)
    d.text((x+w/2,y+26),'%d  %s'%(i+1,n),font=W,fill=L,anchor='mm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+50))
o.save('/mnt/project-files/puck-firmware/previews/link-new-screens.png',optimize=True)
