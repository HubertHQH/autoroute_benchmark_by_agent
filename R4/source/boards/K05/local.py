from refine import *
# RF module ground land adjacent to antenna keepout. Central tie to reference planes.
def rf(ts):
 out=[t for t in ts if not (t[0]==1 and t[1]==168.9 and t[3]==168.9)]
 out.append([1,168.9,103.15,168.9,103.15,-1,.35])
 return out
def board(ts):return build(ts,zones()+plane('GND','F',168.56,169.49,100.58,105.77))
if __name__=='__main__':
 a=rf(read('outtry16'))
 check(board(a),'try17')

