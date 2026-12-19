"""Reproduce the final copper from the saved optimization output, check file identity and DRC."""
from final import *
import hashlib
if __name__=='__main__':
 T=finish(load('op4'))
 dest=Path('submit/010.kicad_pcb')
 assert board(T)==dest.read_text(encoding='utf8')
 sha=hashlib.sha256(dest.read_bytes()).hexdigest()
 feedback=json.load(open('feedback/010.json'))
 assert feedback['eligible'] and feedback['missing']==0 and feedback['loose']==0
 print('Submitted file SHA256',sha)
 print('Verdict sha field (format unspecified)',feedback['sha'])
 assert abs(sum(math.dist(t[3:5],t[5:]) for t in T)-feedback['rank'][6])<.0001
 assert sum(t[1]==4 for t in T)==feedback['rank'][5]
 assert all(t[1]==0 for t in T if t[0] in range(3,27))
 assert not any(t[1]==3 for t in T)
 r=robustness(T,'robust10',.35)
 assert not r['unconnected_items']
 audit(T,'verification')
 assert Path('operacake.kicad_pcb').read_bytes()==dest.read_bytes()
 print('Byte-identical local regeneration and submission')
 v=json.load(open('verification.json',encoding='utf8'))
 assert not v['unconnected_items']
 def buckets(v):
  return collections.Counter((i['severity'],i['type']) for i in v['violations'])
 assert buckets(v)==buckets(json.load(open('base.json',encoding='utf8')))
 print('All severity and type counts match baseline')
 print('External verification results')
 for p in sorted(Path('submit').glob('*.kicad_pcb')):
  q=json.load(open('feedback/'+p.stem+'.json'))
  print(p.stem,q['eligible'],q['elapsed'],q['missing'],q['done'],q['loose'],q['new_errors'],q['rank'][5:])
