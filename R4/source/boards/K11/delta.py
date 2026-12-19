from clean import *
import subprocess,json
keep=[]
counter=0
def test(v):
 global counter
 counter+=1
 clean('pair.txt','clean.txt',v)
 name='iter'+str(counter)
 subprocess.run([sys.executable,'emit.py','clean.txt',name],stdout=subprocess.DEVNULL,check=True)
 d=json.load(open(name+'.json',encoding='utf8'))
 count=len(d['unconnected_items'])+sum(x['type'] in ('via_dangling','track_dangling') for x in d['violations'])
 print(counter,v,count,file=log,flush=True)
 return count
with open('delta.log','w') as log:
 for m in (2,1):
  trial=sorted(skip-set(keep))
  while len(trial)>1:
   k=len(trial)//2
   if test(keep+trial[:k])<m:trial=trial[:k]
   else:trial=trial[k:]
  keep+=trial
 test(keep)
