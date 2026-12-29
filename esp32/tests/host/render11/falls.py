import struct,sys
E={}
def load(p):
    b=open(p,'rb').read(); i=0; L=[]
    while i+16<=len(b):
        n,fn,st,k=struct.unpack_from('<4i',b,i); i+=16
        if i+48*n+8*fn*st>len(b): break   # the walk was cut off in the middle of it
        inp=[struct.unpack_from('<5f?3x',b,i+j*24) for j in range(n)]; i+=24*n; out=[struct.unpack_from('<5f?3x',b,i+j*24) for j in range(n)]; i+=24*n
        xy=struct.unpack_from('<%df'%(2*fn*st),b,i); i+=8*fn*st; L.append((k,inp,out,fn,st,xy))
    return L
if __name__=='__main__':
    tot=0; good=0; keys=set()
    for p in sys.argv[1:]:
        L=load(p); print(p,len(L))
        for q,(k,inp,out,fn,st,xy) in enumerate(L):
            key=tuple((round(a[0],4),round(a[1],4),a[4]) for a in inp)
            if key in keys: continue
            keys.add(key); last=q+1>=len(L) or L[q+1][0]==0
            tot+=1; good+=last; E[key]=(last,fn,st)
    print('different',tot,'good',good,'bytes 60fps',sum(4*fn*st for l,fn,st in E.values() if l),'steps max',max(st for l,fn,st in E.values()), 'circles max',max(map(len,E)))
