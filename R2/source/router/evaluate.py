from prepare import *
import subprocess
py=r'C:\Program Files\KiCad\10.0dsh\bin\python.exe'
def process(d,parts):
 from measure2 import measure
 from geometry import k
 import collections
 for part in parts:
  dest=d/(part+'.stats.json')
  if not (d/part).is_dir() or dest.exists():continue
  measure(d,part)
  data=load(dest)
  b=k.LoadBoard(str(board(d/part)))
  rules=load(d/'rules.json')['nets'];names=load(d/'geometry.json')['names']
  expected={names[n]:val for n,val in rules.items()}
  tracks=collections.Counter();via=collections.Counter();mismatch=collections.Counter()
  for tr in b.GetTracks():
   net=tr.GetNetname();cfg=expected.get(net)
   if tr.GetClass()=='PCB_VIA':
    v=tr.GetWidth(tr.GetLayer())/1e6;h=tr.GetDrillValue()/1e6
    via[f'{v:g}/{h:g}']+=1
    if not cfg or (v,h)!=(cfg['via'],cfg['drill']):mismatch['via']+=1
   else:
    w=tr.GetWidth()/1e6;tracks[f'{w:g}']+=1
    if not cfg or cfg['w']!=w:mismatch['track']+=1
  data.update(widths=dict(tracks.most_common()),dimensions=dict(via.most_common()),nondefault=dict(mismatch))
  if part=='strict':
   assert not mismatch,(d.name,mismatch)
  dump(dest,data)
if __name__=='__main__':
 for i in range(1,31,3):
  subprocess.run([py,'-u','-c',f"""from evaluate import *
import os
for n in range({i},{min(31,i+3)}):process(root/('K%02d'%n),{sys.argv[1:]!r})
os._exit(0)"""],check=True,timeout=360)
