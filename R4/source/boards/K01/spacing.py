from geometry import *
def point(p,a,b):
    x,y=p
    u,v=a
    dx,dy=b[0]-u,b[1]-v
    t=min(max(((x-u)*dx+(y-v)*dy)/(dx*dx+dy*dy),0),1)
    return math.hypot(u+t*dx-x,v+t*dy-y)
def seg(a,b,c,d):
    def ccw(a,b,c):
        return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
    if ccw(a,b,c)*ccw(a,b,d)<0 and ccw(c,d,a)*ccw(c,d,b)<0:return 0
    return min(point(a,c,d),point(b,c,d),point(c,a,b),point(d,a,b))
def pad(p,a,b):
    x,y,n,w,h,k=p
    if k!='rect':
        assert w==h
        return point((x,y),a,b)-w/2
    vs=[(x+i*w/2,y+j*h/2) for i,j in [(-1,-1),(-1,1),(1,1),(1,-1)]]
    return min(seg(a,b,u,v) for u,v in zip(vs,vs[1:]+vs[:1]))
def checks(tracks):
    gaps={}
    for i,(n,l,w,a,b) in enumerate(tracks):
        ds=[(pad(p,a,b)-w/2,k) for k,p in P.items() if p[2]!=n]
        ds.extend((seg(a,b,u,v)-(w+r)/2,str(j)) for j,(m,t,r,u,v) in enumerate(tracks) if l==t and m!=n)
        gaps[i]=min(ds)
        print(i,n,a,b,'min %.4f to %s'%gaps[i])
    return min(gaps.values())
if __name__=='__main__':
    from ast import literal_eval
    import sys
    for tag in sys.argv[1:]:
        ts=list(map(literal_eval,Path(tag+'.log').read_text().splitlines()[2:]))
        print('overall',checks(ts))
