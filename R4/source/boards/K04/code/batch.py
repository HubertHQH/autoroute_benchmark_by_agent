import sys
from series import run
from polish import polish
def batch(s,seed,price,turn,rounds=10):
 run(s,price,rounds,'guided',seed,turn)
 if 'success 200' in open(s+'.log').read():
  polish(s+'2',s+'g',seed,5,18,'improve')
if __name__=='__main__':
 for i,p in enumerate([(351,1110,18),(27,990,14),(420,1340,20),(34,830,15)]):
  batch('h'+str(i)+'_',*p)
