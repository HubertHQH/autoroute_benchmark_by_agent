from writer import *
from steiner import median
def fork(l,w,a,b,c,j=None):
    if not j:j=median([P[k][:2] for k in (a,b,c)])
    for k in (a,b,c):route(l,w,k,j)
def signals():
    route('B',1,'P3.1','C1.1','U1.6')
    route('B',.8,'P2.1',(131.8,116.306),'R3.1','C2.1')
    fork('B',.8,'R1.2','U1.8','C2.2')
    j=(160.95,114.33)
    route('B',.8,'P1.2',(162.37,104.41),j,'R4.1')
    route('B',.8,'U1.2',j)
    route('B',1,'P4.1',(147.25,127.491),(147.25,121.465),'U1.9')
    route('B',1,'P4.2',(149.1,127.491),(149.1,119),(150.9,109.8),'U1.4')
    route('B',1,'U1.5',(150.9,109.8))
    route('F',.8,'R1.1','U1.7','U1.1')
    route('B',.8,'R2.1','U1.3')
def ground():
    route('F',1.2,'R3.2','P2.2',(124.9,114.406),(124.9,112.1),'P3.2','C1.2','R2.2','P1.1',(167.15,117.475),'R4.2')
if __name__=='__main__':
    signals()
    ground()
    save(sys.argv[1])
