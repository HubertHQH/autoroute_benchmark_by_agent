from statr import *
import subprocess
def run(src,dst,seed,passes,depth,mode):
 with open(dst+'.log','w') as f:
  subprocess.run(['.\\relax.exe',src,dst,*map(str,[seed,passes,depth,mode])],stderr=f,check=True)
 stats(dst+str(passes-1))
if __name__=='__main__':
 for i in range(1,4):run('h1_g4',f'z{i}_',18+i,6,22,i)
