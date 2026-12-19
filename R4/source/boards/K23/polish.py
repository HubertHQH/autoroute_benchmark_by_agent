from compose import *
import subprocess
def rect(n,name,x,y,u,v,layer='F.Cu'):
 return (f'(zone (net {n})(net_name "{name}")(layer "{layer}")(hatch edge 0.5)(connect_pads yes (clearance 0.15))(min_thickness 0.18)(fill yes (thermal_gap 0.25)(thermal_bridge_width 0.25))(polygon (pts (xy {x} {y})(xy {u} {y})(xy {u} {v})(xy {x} {v}))))')
def pour():
 s=pcb.dest.read_bytes().rstrip()[:-1]
 def poly(n,name,points):
  shape=rect(n,name,0,0,0,0).split('(polygon')[0]
  return shape+'(polygon (pts '+''.join(f'(xy {x} {y})' for x,y in points)+')))'
 zones=[
 poly(438,'/SoM/SoM_VIN',[(59.04,71.05),(61.85,71.05),(61.85,84.35),(61.65,84.55),(61.65,89.58),(57.6,89.58),(57.6,85.69),(59.04,84.25)]),
 rect(763,'/Supply/5V_SW',58.38,96.37,61.03,98.14),
 rect(643,'/Supply/3V3_SW',74.62,91.12,77.88,94.56),
 poly(641,'/Supply/3V3_OUT',[(68.05,91.77),(74.41,91.77),(74.41,93.52),(73.3,93.52),(72.87,93.95),(72.87,96.2),(70.63,96.2),(70.63,93.95),(70.2,93.52),(68.05,93.52)]),
 poly(761,'/Supply/5V_OUT',[(54.11,93.88),(54.52,93.47),(59.93,93.47),(59.93,94.47),(56.03,94.47),(55.65,94.85),(55.65,99.5),(54.11,99.5)]),
 ]
 pcb.dest.write_bytes(s+('\n'+'\n'.join(zones)+'\n)\n').encode())
def dedup(paths):
 used=set()
 for n,i,j,v in paths:
  out=[]
  for p in v:
   if out and p//S==out[-1]//S:
    key=(n,min(p,out[-1]),max(p,out[-1]))
    if key in used:
     yield n,i,j,out
     out=[]
    used.add(key)
   out.append(p)
  if out:yield n,i,j,out
def make(name,src,bridges,with_pours=True):
 def paths():
  yield from read(src+'.raw')
  for f in bridges:yield from read(f+'.bridge')
 f=list(fix310(lines(dedup(paths()))))
 open(name+'.thin','w').write('\n'.join(f)+'\n')
 subprocess.run(['widen.exe',name+'.thin',name+'.txt'],check=True)
 pcb.write(open(name+'.txt'))
 if with_pours:pour()
def process(name,src,bridges):
 for j in range(5):
  tag=name+'_'+str(j)
  make(tag,src,bridges)
  with open(tag+'.log','w') as f:subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\python.exe','groups.py'],stdout=f,stderr=f,check=True)
  log=open(tag+'.log').read()
  print(log,flush=True)
  if 'unc 0\n' in log:break
  if len(log.splitlines())<=6:break
  subprocess.run(['br2.exe',src,tag]+[f+'.bridge' for f in bridges],check=True)
  if not open(tag+'.bridge').read().strip():break
  bridges.append(tag)
 print(bridges)
 open(name+'.files','w').write(' '.join([src]+bridges))
if __name__=='__main__':
 process(sys.argv[1],sys.argv[2],sys.argv[3:])
