import subprocess,sys,time
from statr import stats
def run(name,price,rounds,exe='soft',*args):
 t=time.time()
 with open(name+'.log','w') as f:
  subprocess.run(['.\\'+exe+'.exe',name,str(price),str(rounds),*map(str,args)],stdout=f,stderr=f,check=True)
 print(name,'seconds',round(time.time()-t,2),flush=True)
 if 'success ' in open(name+'.log').read():stats(name+'2')
if __name__=='__main__':
 for i,(price,rounds) in enumerate([(680,6),(925,8),(1200,4),(560,12)]):
  run('s'+str(i)+'_',price,rounds)

