from prepare import *
import subprocess,collections
cli=Path(r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe')
def drc(d,name,limit=500):
 p=board(d/name)
 start=now(); t=time.perf_counter()
 out=d/(name+'.json')
 r=subprocess.run([str(cli),'pcb','drc','--refill-zones','--all-track-errors','--format','json','-o',str(out),str(p)],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=limit)
 dt=time.perf_counter()-t
 (d/(name+'.log')).write_bytes(r.stdout)
 r.check_returncode()
 a=load(out)
 errors=collections.Counter(x['type'] for x in a['violations'] if x['severity']=='error')
 res=dict(start=start,seconds=dt,done=now(),unconnected=len(a['unconnected_items']),errors=errors)
 dump(d/(name+'.time.json'),res)
 print(d.name,name,round(dt,2),res['unconnected'],dict(errors),flush=True)
 return a
if __name__=='__main__':
 for d in sorted(root.glob('K??')):
  if not (d/(sys.argv[1]+'.time.json')).exists():
   try:drc(d,sys.argv[1])
   except Exception as e:print(d,e,flush=True)
