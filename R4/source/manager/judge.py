from launch import *
from collections import Counter
import math
def pcb(d):
 p,=d.glob('*.kicad_pcb');return p
def judge(base,sub,remaining):
 start=time.monotonic();p=pcb(base/'input');dest=sub/'pcb';dest.mkdir()
 for f in (base/'input').iterdir():
  if f.suffix in ('.kicad_pro','.kicad_dru'):shutil.copyfile(f,dest/f.name)
 q=dest/p.name
 shutil.copyfile(sub/'entry.kicad_pcb',q)
 init=read(base/'input.stats.json');ns0=read(base/'input.nets.json');bl=read(base/'baseline.json')
 if q.stat().st_size>220*1024**2:raise ValueError('oversize')
 if b'(kicad_pcb' not in q.open('rb').read(120):raise ValueError('not kicad')
 def call(cmd,path):
  with path.open('wb') as log:
   subprocess.run(cmd,cwd=sub,stdout=log,stderr=subprocess.STDOUT,check=True,timeout=min(300,max(0.01,remaining())),creationflags=subprocess.CREATE_NO_WINDOW)
 call([BIN/'kicad-cli.exe','pcb','drc','--all-track-errors','--refill-zones','--save-board','--format','json','-o',sub/'drc.json',q],sub/'drc.log')
 drct=time.monotonic()-start
 if sha(q.with_suffix('.kicad_pro'))!=bl['project']:shutil.copyfile(p.with_suffix('.kicad_pro'),q.with_suffix('.kicad_pro'))
 assert sha(q.with_suffix('.kicad_pro'))==bl['project']
 call([BIN/'python.exe','-IB','-u',ROOT/'manager'/'measure.py'],sub/'measure.log')
 raw=read(sub/'drc.json');s=read(sub/'pcb.stats.json');audit=read(sub/'audit.json');ns=read(sub/'pcb.nets.json')
 target=[n for n,v in ns0.items() if v['open']];crit=[n for n in target if ns0[n]['critical']]
 def connected(n):return n in ns and ns[n]['pads']==ns0[n]['pads'] and ns[n]['open']==0
 done=sum(map(connected,target));cdone=sum(map(connected,crit))
 err=Counter(v['type'] for v in raw['violations'] if v['severity']=='error')
 delta=err-Counter(bl['errors'])
 loose=sum(v['type'] in ['track_dangling','via_dangling'] for v in raw['violations'])
 diff=[k for k in ['placement','pinmap','layers','size'] if init[k]!=s[k]]
 issues=[]
 if diff:issues.append('layout mismatch '+','.join(diff))
 if delta:issues.append('DRC count increase')
 if audit['track_errors']:issues.append('DRC on routed copper')
 if min(s['missing'],499)!=min(len(raw['unconnected_items']),499):issues.append('connectivity discrepancy')
 if not math.isfinite(s['length']):issues.append('invalid geometry')
 rank=[s['missing'],-done,-cdone,loose,audit['nondefault'],s['vias'],s['length'],s['bends']]
 result=dict(eligible=not issues,reasons=issues,missing=s['missing'],done=done,targets=len(target),critical_done=cdone,critical=len(crit),new_errors=delta,track_errors=audit['track_errors'],errors=err,warnings=sum(x['severity']=='warning' for x in raw['violations']),loose=loose,rank=rank,sha=s['board'],drc_s=round(drct,5),seconds=round(time.monotonic()-start,5))
 return result
