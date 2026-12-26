# the same coins at the three edges, and the two smallest up close, at Dome 2x (and 3x below when asked)
import json,sys
from PIL import Image,ImageDraw,ImageFont
import glob
o='out/';W=int(sys.argv[2]);sm=json.load(open(o+'small.json'));q0=W/360
F=[f for f in glob.glob('/usr/share/fonts/**/*.ttf',recursive=True) if 'Bold' in f and 'Sans' in f]
f=ImageFont.truetype(F[0],int(20*q0)) if F else None
R=Image.new('RGB',(int(1140*q0),int(620*q0)),'#C8D3EA');d=ImageDraw.Draw(R)
for k,n in enumerate(('Thin','Medium','Thick')):
    m=Image.open(f'{o}e{k}{W}.png').convert('RGBA');x0=int((10+k*380)*q0);R.paste(m,(x0,int(40*q0)),m);d.text((x0+W/2,int(20*q0)),n,fill='#1C2840',anchor='mm',font=f)
    for j,(x,y,r) in enumerate(sm):
        c=W/2;S=c-6;q=r*S+4;b=m.crop((int(c+x*S-q),int(c+y*S-q),int(c+x*S+q),int(c+y*S+q))).resize((int(170*q0),int(170*q0)),3);R.paste(b,(x0+int((6+j*178)*q0),int(425*q0)),b)
R.save(sys.argv[1])
