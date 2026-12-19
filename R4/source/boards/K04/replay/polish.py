import subprocess,sys
from statr import stats
def polish(src,dst,seed,iterations,depth,exe='local'):
 with open(dst+'.log','w') as f:
  subprocess.run(['.\\'+exe+'.exe',src,dst,str(seed),str(iterations),str(depth)],stdout=f,stderr=f,check=True)
 stats(dst+str(iterations-1))
if __name__=='__main__':polish(sys.argv[1],sys.argv[2],*map(int,sys.argv[3:]))
