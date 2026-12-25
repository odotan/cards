import sys,glob,os
from PIL import Image,ImageDraw
files=sorted(glob.glob(sys.argv[1])); out=sys.argv[2]; per=int(sys.argv[3]) if len(sys.argv)>3 else 12; cols=4
for k in range(0,len(files),per):
    chunk=files[k:k+per]; rows=(len(chunk)+cols-1)//cols
    W=250; sheet=Image.new('RGB',(cols*W,rows*270),(20,24,34)); d=ImageDraw.Draw(sheet)
    for i,f in enumerate(chunk):
        im=Image.open(f).convert('RGB').resize((240,240))
        x=(i%cols)*W; y=(i//cols)*270; sheet.paste(im,(x,y)); d.text((x+4,y+244),os.path.basename(f).split('.')[0][:38],fill=(230,230,230))
    sheet.save(out.replace('#',str(k//per)))
