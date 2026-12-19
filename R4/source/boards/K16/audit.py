from pathlib import Path
from collections import Counter
from hashlib import sha256
import json,math
def read(path):
 return json.loads(Path(path).read_text(encoding='utf8'))
def issues(report):
 return Counter((v['type'],tuple(sorted(i['uuid'] for i in v['items']))) for v in report['violations'] if v['severity']=='error')
def run():
 source=next(Path('input').glob('*.kicad_pcb'))
 prefix=source.read_text(encoding='utf8').rstrip()[:-1]
 data=[]
 base=read('base.json')
 for f in sorted(Path('submit').glob('*.kicad_pcb')):
  k=f.stem
  score=read('feedback/'+k+'.json')
  d=read('feedback/'+k+'.drc.json')
  print('local byte SHA-256',sha256(f.read_bytes()).hexdigest())
  assert f.read_text(encoding='utf8').startswith(prefix)
  assert issues(d)==issues(base),(k,issues(d)-issues(base))
  assert score['eligible'] and not score['new_errors'] and not score['track_errors']
  assert score['missing']==len(d['unconnected_items'])
  print(k,score['elapsed'],score['rank'],score['sha'])
  data.append(score)
 print('input',source.name,sha256(source.read_bytes()).hexdigest())
 print('same error categories and item identifiers',len(issues(base)))
 print('best',min(data,key=lambda d:d['rank'])['candidate'])
 for t in (300,900):
  print(t,min((d for d in data if d['elapsed']<=t),key=lambda d:d['rank'])['candidate'])
 print('final errors',score['errors'],'warnings',score['warnings'])
 add=f.read_text(encoding='utf8')[len(prefix):]
 print('added copper',add.count('(segment '),add.count('(via '),add.count('(zone '))
 counts=Counter();lens=Counter();bylayer=Counter()
 for s in open('finalroute'):
  n,z,x,y,a,b,*w=map(float,s.split())
  if z==3:counts[n]+=1
  else:
   assert min(abs(x-a),abs(y-b),abs(abs(x-a)-abs(y-b)))<1e-7
   length=math.hypot(x-a,y-b)
   lens[n]+=length;bylayer[z]+=length
 print('lengths',bylayer,'total',sum(lens.values()))
 print('ground vias',counts[192],'VAA vias',counts[218],'VCC vias',counts[219],'total',sum(counts.values()))
 for p in [(84,294),(85,293)]:print(p,'USB trace length',sum(lens[n] for n in p),'via',sum(counts[n] for n in p))
 assert sum(counts.values())==score['rank'][5] and abs(sum(lens.values())-score['rank'][6])<.005
if __name__=='__main__':run()
