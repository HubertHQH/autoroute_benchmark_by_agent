from round2 import *
def variant(d,parent,name):
 r=d/name;src=d/parent
 r.mkdir(exist_ok=True)
 for f in ['profile.json','geometry.txt','attempts.tsv','search.log','paths.txt']:shutil.copyfile(src/f,r/f)
 dump(r/'route.json',dict(parent=parent,seconds=0,exe='touchup.py',start=now(),end=now(),stages=['manual geometry correction']))
 return r
def slide():
 d=root/'K16'
 for trial in range(1,6):
  r=variant(d,'reach1','shift'+str(trial))
  p=r/'paths.txt'
  pos=f'{110.08+.08*trial:.6f} {159.44+.08*trial:.6f}'
  p.write_text(p.read_text().replace('110.080000 159.440000',pos))
  finish(r)
  if load(r/'pcb.time.json')['unconnected']==0:break
if __name__=='__main__':slide()
