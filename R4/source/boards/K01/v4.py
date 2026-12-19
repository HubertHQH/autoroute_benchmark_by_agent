from writer import *
from v2 import fork
from steiner import median
def build():
    route('B',1,'P3.1','C1.1','U1.6')
    route('B',.8,'P2.1',(130.91,116.76),'R3.1','C2.1')
    fork('B',.8,'R1.2','U1.8','C2.2')
    corner=(163.65,103.39)
    j=median([corner,P['R4.1'][:2],P['U1.2'][:2]])
    route('B',.8,'P1.2',corner,j,'R4.1')
    route('B',.8,'U1.2',j)
    route('B',1,'P4.1',(146.85,124.15),'U1.9')
    knee=(148.72,124.15)
    j=median([knee,P['U1.5'][:2],P['U1.4'][:2]])
    route('B',1,'P4.2',knee,j,'U1.4')
    route('B',1,'U1.5',j)
    route('B',.8,'R1.1','U1.7')
    route('F',.8,'U1.7','U1.1')
    route('B',.8,'R2.1','U1.3')
if __name__=='__main__':
    build()
    save(sys.argv[1],plane(1.55))
