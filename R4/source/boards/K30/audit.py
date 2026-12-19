from pathlib import Path
import hashlib,json,sys,re,collections
source=next(Path('input').glob('*.kicad_pcb')).read_text(encoding='utf8').rstrip()[:-1]
def audit(num):
 path=Path('submit')/(num+'.kicad_pcb')
 text=path.read_text(encoding='utf8')
 assert text.startswith(source)
 data=text[len(source):].strip()[:-1]
 types=collections.Counter(re.findall(r'^\((\w+)',data,re.M))
 assert set(types)=={'zone','via','segment'} and types['zone']==2
 vr=json.load(open('feedback/'+num+'.json'))
 sha=hashlib.sha256(path.read_bytes()).hexdigest()
 print(num,'time',round(vr['elapsed'],2),vr['eligible'],'input-prefix preserved',dict(types),'local SHA-256',sha,'rank',vr['rank'])

 if vr['eligible']:
  assert not vr['new_errors'] and not vr['track_errors']
  assert types['via']==vr['rank'][5]
 return vr
if __name__=='__main__':
 winners={}
 for p in sorted(Path('feedback').glob('???.json')):
  v=audit(p.stem)
  if v['eligible']:
   for limit in (300,900,1800,3600):
    if v['elapsed']<=limit and (limit not in winners or v['rank']<winners[limit]['rank']):winners[limit]=v
 print('validated best so far',[(k,v['candidate']) for k,v in winners.items()])
