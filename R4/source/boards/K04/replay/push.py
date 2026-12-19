import sys,subprocess
from statr import stats
def run(src,dst,seed,passes,depth,mode,net,prefer,alt):
 with open(dst+'.log','w') as f:
  subprocess.run(['.\\push.exe',src,dst,*map(str,[seed,passes,depth,mode,net,prefer,alt])],stderr=f,check=True)
 stats(dst)
if __name__=='__main__':
 run('k_4','u15b',91,14,76,0,15,-1,1)
 run('k_4','u15a',311,14,76,0,15,-1,0)
 run('k_4','u37',857,22,66,0,37,-1,0)
