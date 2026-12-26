# The link's picture in four palettes, the coins chosen by color (Ofir 2026-12-26 17:11: "find for me a nice palette of colors to put on the preview. And based on that select the coins")
exec(open('link-few-coins.py').read().split("\nif __name__")[0])
from PIL import ImageFilter
h2=lambda s:tuple(int(s[i:i+2],16) for i in(1,3,5))
# name, page, glow, coins (top left, bottom left, top, bottom), swatches
PA=[('Sea and sun','#C8D3EA','#E8EEF9',['xlm','dash','vet','zec'],['#1C2840','#008DE4','#15BDFF','#3FD6C8','#FDDA24','#F4B728','#D9730A']),
('Warm and calm','#F3E7C9','#FBF5E6',['zec','kas','doge','atom'],['#1C2840','#3FD6C8','#70C7BA','#C2A633','#F4B728','#D9730A','#F3E7C9']),
('Cool blues, one orange','#C8D3EA','#E8EEF9',['eth','ltc','vet','xrp'],['#1C2840','#345D9D','#627EEA','#15BDFF','#3FD6C8','#C8D3EA','#D9730A']),
('Bright pop','#C8D3EA','#E8EEF9',['sol','trx','xlm','algo'],['#1C2840','#2A2AEE','#9945FF','#3FD6C8','#FDDA24','#D9730A','#DD0A26'])]
def pal(p):
    import sys;sys.argv=['x','0','/tmp/none.png'];g={'__name__':'c'};a,b=src.split("if kind == '1'");exec(a,g);im=g['im'];im.paste(Image.new('RGB',im.size,h2(p[1])),(0,0));im.paste(Image.new('RGB',im.size,h2(p[2])),(0,0),g['sh'].filter(ImageFilter.GaussianBlur(240)))
    for s,x,y,r in SC: g['screen']('sq_'+s,x,y,r)
    for c,(x,y,r) in zip(p[3],SPOT): g['coin'](c,x,y,r)
    g['disc'](FACE.resize((2400,1260),Image.LANCZOS),1370,630,427,685,315,214,20)
    g['d']=ImageDraw.Draw(im);exec(b[b.index("for y, t, w, px"):].split('\nim.resize')[0],g);return im.resize((1200,630),Image.LANCZOS)
if __name__=='__main__':
    w,h=900,472;H=h+88;o=Image.new('RGB',(2*w+30,2*H+10),BG);d=ImageDraw.Draw(o);W=ImageFont.truetype(HF,26)
    for i,p in enumerate(PA):
        im=pal(p);im.save('/mnt/project-files/phrase-to-seed-tools/previews/link-palette-%d.png'%(i+1),optimize=True);x=10+(i%2)*(w+10);y=(i//2)*H
        d.text((x+8,y+28),'%d  %s'%(i+1,p[0]),font=W,fill=L,anchor='lm')
        for k,c in enumerate(p[4]): d.ellipse((x+w-46*(len(p[4])-k),y+9,x+w-46*(len(p[4])-k)+38,y+47),fill=h2(c),outline=(90,90,100))
        o.paste(im.resize((w,h),Image.LANCZOS),(x,y+58))
    o.save('/mnt/project-files/puck-firmware/previews/link-palettes.png',optimize=True)
