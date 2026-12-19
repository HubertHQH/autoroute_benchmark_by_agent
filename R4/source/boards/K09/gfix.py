from refine import *
def gfix(T):
 for x,y,b in [(154.2,133.25,132.33),(128.1,137.6,136.56)]:
  T=T+[(1,0,.254,x,b,x,y),(1,4,.6858,x,y,x,y)]
 return T
if __name__=='__main__':check(gfix(load('op2')),'fix2')
