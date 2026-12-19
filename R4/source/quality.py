"""Post hoc analysis. Use the same pair detector as scoring.py on nets present and completed in both boards."""
from aggregate import *
def compute():
 a=read(pub/'results.json');index={v['id']:v for v in read(ROOT/'index.json')}
 result=[];per=[]
 for v in a['data']:
  if not (v['m']['60']['full'] and v['m']['human']['full']):continue
  sid=v['id'];d=ROOT/'evidence'/index[sid]['token']
  inputs=read(d/'base/input.nets.json')
  crit={n for n,vv in inputs.items() if vv['open'] and vv['critical']}
  agent=read(d/'submissions'/v['m']['60']['trial']/'pcb.nets.json')
  human=read(R3/'comparison'/sid/'pcb.nets.json')
  def good(n,b):return n in b and b[n]['pads']==inputs[n]['pads'] and b[n]['open']==0
  this=[]
  for n in sorted(crit):
   for pat,repl in [(r'([_-])P$',r'\1N'),(r'\+$','-'),(r'([_-])P(\d+)$',r'\1N\2'),(r'(TX|RX|CLK|D)P$',r'\1N')]:
    x=re.sub(pat,repl,n,flags=re.I)
    if x==n or x not in crit:continue
    if all(good(j,b) for b in (agent,human) for j in (x,n)):
     row={'board':sid,'pair':len(this)+1}
     for name,b in [('R4',agent),('human',human)]:
      row[name]=round(abs(b[n]['length']-b[x]['length']),6)
      row[name+'_vias']=b[n]['via']+b[x]['via']
     this.append(row)
    break
  if this:
   per.append(dict(board=sid,count=len(this),**{k:statistics.median(r[k] for r in this) for k in ['R4','human']}))
   result.extend(this)
 csvout(pub/'matched_pairs.csv',result)
 summary=dict(count=len(result),boards=len(per),more_boards=sum(q['R4']>q['human'] for q in per),larger=sum(q['R4']>q['human'] for q in result),**{k:statistics.median(q[k] for q in result) for k in ['R4','human']})
 print(summary,flush=True);put(pub/'pair_summary.json',dict(overall=summary,per_board=per))
if __name__=='__main__':compute()
