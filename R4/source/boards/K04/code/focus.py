import sys,subprocess
from statr import stats
def focus(src,dst,seed,passes,depth,mode,net=0):
 with open(dst+'.log','w') as f:
  subprocess.run(['.\\focus.exe',src,dst,*map(str,[seed,passes,depth,mode,net])],stderr=f,check=True)
 stats(dst)
if __name__=='__main__':
 for i in [0,5,4]:focus('h1_g4',f'ft{i}',87+i,20,50,i)
