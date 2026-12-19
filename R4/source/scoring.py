from collections import Counter
import re,statistics
def rate(a,b):return round(100*a/b,5) if b else None
def evalrow(stats,nets,inputs,initial,errs,warnings):
 eligible=[n for n,x in inputs.items() if x['open']]
 crit=[n for n in eligible if inputs[n]['critical']]
 def done(n):return n in nets and inputs[n]['pads']==nets[n]['pads'] and nets[n]['open']==0
 ok=sum(done(n) for n in eligible);c=sum(done(n) for n in crit)
 diffs=[]
 for n in crit:
  for pat,repl in [(r'([_-])P$',r'\1N'),(r'\+$','-'),(r'([_-])P(\d+)$',r'\1N\2'),(r'(TX|RX|CLK|D)P$',r'\1N')]:
   x=re.sub(pat,repl,n,flags=re.I)
   if x!=n and x in crit:
    if done(n) and done(x):diffs.append(abs(nets[n]['length']-nets[x]['length']))
    break
 m=stats['missing']
 return dict(missing=m,cc=rate(initial-m,initial),targets=len(eligible),done=ok,nc=rate(ok,len(eligible)),critical=len(crit),cdone=c,cq=rate(c,len(crit)),critical_vias=sum(nets.get(n,{}).get('via',0) for n in crit),critical_mm=round(sum(nets.get(n,{}).get('length',0) for n in crit),3),pairs=len(diffs),median_delta_mm=round(statistics.median(diffs),4) if diffs else None,vias=stats['vias'],length_mm=stats['length'],bends=stats['bends'],zones=stats['zones'],drc_errors=sum(errs.values()),capped=any(x in (199,499,999) for x in errs.values()),warnings=warnings,full=m==0,clean=m==0 and not sum(errs.values()),sha256=stats['board'])
