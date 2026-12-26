from PIL import Image
for f,up,lo,hi in (('h0',1,.6,.95),('h1',0,.76,.96),('h2',0,.62,.95),('ad4',0,.76,.96),('caz',0,.76,.96),('caz',1,.76,.96),('4-rest',0,.76,.96)):
    m=Image.open(f'out/{f}.png').convert('L');c=m.width/2;S=c-6;ys=[]
    for y in range(m.width):
        r=(y-c)/S*(-1 if up else 1)
        if lo<r<hi:
            v=[m.getpixel((x,y)) for x in range(int(c-45),int(c+45))]
            if max(v)-min(v)>90: ys.append(r)
    print(f,'top' if up else 'bottom',round(min(ys),3),round(max(ys),3),'mid',round((min(ys)+max(ys))/2,3))
