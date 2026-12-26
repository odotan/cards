# The link's picture in turquoise, with the new Bitcoin screen (Ofir 2026-12-26 17:08: "I'd like to see the preview... It's a combination of the turquoise with all the other elements")
import importlib.util,os
sp=importlib.util.spec_from_file_location('ps','pad-shallow.py');ps=importlib.util.module_from_spec(sp);sp.loader.exec_module(ps);sf=ps.sf
from PIL import Image as I
X,K='#3FD6C8','#06332F';CI=('#F0EDC2','#494612')
def sq(im,n):
    o=I.new('RGB',im.size,(200,211,234));o.paste(im,(0,0),im);o.resize((1170,1170),I.LANCZOS).save(os.environ['LP']+'/'+n+'.png')
a0,b0=sf.arcbar,sf.ball;sf.arcbar=lambda im,bg,ink,w,style='plain',top=.60:a0(im,bg,ink,w,style,.68)  # a short poem has nothing to scroll: no arrows, the low arc
sq(sf.poem(X,K,sf.SH,CI,(K,X),(K,X),'plain',True),'sq_pT');sq(sf.poem(K,X,sf.SH,CI,(X,K),(X,K),'plain',True),'sq_pU');sf.arcbar=a0
sq(ps.pad(sf.qr('above'),'#494612','#F0EDC2','Addresses',17,.145),'sq_qrP')
exec(open('link-short-poem.py').read().split("if __name__=='__main__'")[0])
V=[('Poem and Bitcoin',(('pT',*A),('qrP',*B_))),('Bitcoin and poem',(('qrP',*A),('pT',*B_))),('Poem and Home',(('pT',*A),('home',*B_))),('Poem, Bitcoin and Home',(('pT',*T[0]),('qrP',*T[1]),('home',*T[2])))]
w,h=900,472;o=Image.new('RGB',(2*w+30,2*(h+50)+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26)
for i,(n,q) in enumerate(V):
    im=make(q);im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-turquoise-%d.png'%(i+1),optimize=True);x=10+(i%2)*(w+10);y=(i//2)*(h+50)
    d.text((x+w/2,y+26),'%d  %s'%(i+1,n),font=W,fill=L,anchor='mm');o.paste(im.resize((w,h),Image.LANCZOS),(x,y+50))
o.save('/mnt/project-files/puck-firmware/previews/link-turquoise.png',optimize=True)
