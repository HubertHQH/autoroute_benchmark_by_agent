from geometry import *
from math import dist
def median(pts):
    z=tuple(sum(v)/len(pts) for v in zip(*pts))
    for i in range(500):
        w=[1/max(1e-9,dist(z,p)) for p in pts]
        new=tuple(sum(c*d for c,d in zip(coords,w))/sum(w) for coords in zip(*pts))
        if dist(z,new)<1e-8:break
        z=new
    return tuple(round(x,6) for x in z)
if __name__=='__main__':
    for i in [2,3,4,5,6,7,12,13,('P2.2','P3.2','R3.2'),('P1.1','R2.2','R4.2')]:
        pts=[p[:2] for k,p in P.items() if (p[2]==i if type(i)==int else k in i)]
        m=median(pts)
        print(i,pts,m,sum(dist(m,p) for p in pts))
