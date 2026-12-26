import sys,glob
from PIL import Image
fs=sorted(glob.glob(sys.argv[1]+'/'+(sys.argv[3] if len(sys.argv)>3 else 'mv')+'*.png'));fr=[]
for f in fs:
    m=Image.open(f).convert('RGBA');b=Image.new('RGB',m.size,'#C8D3EA');b.paste(m,(0,0),m);fr.append(b)
pal=Image.new('RGB',(360*3,360));[pal.paste(fr[i],(k*360,0)) for k,i in enumerate((5,70,30))];pal=pal.quantize(255,method=Image.Quantize.MEDIANCUT)
q=[f.quantize(palette=pal,dither=Image.Dither.NONE) for f in fr];q[0].save(sys.argv[2],save_all=True,append_images=q[1:],duration=40,loop=0,optimize=True)
