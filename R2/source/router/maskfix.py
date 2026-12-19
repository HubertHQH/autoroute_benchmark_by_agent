from round2 import *
from evaluate import py
from matched import matched
def mask(d):
 from geometry import k,mm
 b=k.LoadBoard(str(board(d/'input')));layers=list(b.GetEnabledLayers().CuStack());ls=[]
 for s in list(b.GetDrawings())+[i for f in b.GetFootprints() for i in f.GraphicalItems()]:
  if s.GetClass()!='PCB_SHAPE' or s.GetLayer() not in (k.B_Mask,k.F_Mask):continue
  bb=s.GetBoundingBox();pos=bb.GetCenter();sz=bb.GetSize()
  if max(sz.x,sz.y)>10000000:continue
  layer=1 if s.GetLayer()==k.F_Mask else (1<<(len(layers)-1))
  ls.append(f'P 0 {layer} {mm(pos.x)} {mm(pos.y)} {mm(sz.x)} {mm(sz.y)} 0 0 0 0 0')
 (d/'mask.txt').write_text('\n'.join(ls)+'\n')
def redo(d,part):
 kind='standardMask' if part=='strict' else 'flexMask'
 r=config(d,kind)
 with (r/'geometry.txt').open('a') as f:f.write((d/'mask.txt').read_text())
 solve(r);finish(r)
 a=load(r/'pcb.time.json');sel=load(d/'selection.json');base=collections.Counter(load(d/'initial.time.json')['errors'])
 extra=collections.Counter(a['errors'])-base;missing=a['unconnected']
 sel['candidates'].append(dict(name=kind,missing=missing,added=extra,score=[sum(extra.values()),missing],end=a['done']))
 dump(d/'selection.json',sel)
 if extra or missing>load(d/(part+'.stats.json'))['missing']+14:return
 temp=part+'_mask'
 copy(r/'pcb',d/temp)
 subprocess.run([py,'-c',f"""from evaluate import *
import os
d=root/'{d.name}'
from geometry import k
p=board(d/'{temp}');b=k.LoadBoard(str(p));assert k.ZONE_FILLER(b).Fill(b.Zones());b.BuildConnectivity();assert k.SaveBoard(str(p),b,True)
process(d,['{temp}'])
os._exit(0)"""],check=True)
 matched(d,temp)
 if collections.Counter(load(d/(temp+'.time.json'))['errors'])-base:return
 if part=='strict':assert not load(d/(temp+'.stats.json'))['nondefault']
 for ext in ['.time.json','.log','.json','.nets.json','.stats.json']:
  shutil.copyfile(d/(part+ext),d/(part+'_preMask'+ext))
  shutil.copyfile(d/(temp+ext),d/(part+ext))
 copy(d/part,d/(part+'_preMask'));copy(d/temp,d/part)
 sel[part]=kind;dump(d/'selection.json',sel)
 print('SWITCH',d.name,part,kind,missing)
if __name__=='__main__':
 subprocess.run([py,'-c',"from maskfix import *;import os;mask(root/'K20');mask(root/'K12');os._exit(0)"],check=True)
 for n,p in [(12,'strict'),(20,'result'),(20,'strict')]:redo(root/('K%02d'%n),p)
