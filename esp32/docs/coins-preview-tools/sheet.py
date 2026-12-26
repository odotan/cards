import sys,glob
from PIL import Image
fs=sys.argv[2:];ims=[Image.open(f).convert('RGBA') for f in fs];w,h=ims[0].size;n=int(sys.argv[1].split(':')[1]);r=-(-len(ims)//n)
o=Image.new('RGB',(w*n,h*r),'#C8D3EA')
for i,m in enumerate(ims):o.paste(m,(i%n*w,i//n*h),m)
o.save(sys.argv[1].split(':')[0])
