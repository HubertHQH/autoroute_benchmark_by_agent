from pathlib import Path
import sys,hashlib,json,collections,subprocess
from trim import *
import emit
i=sys.argv[1]
target=Path('submit/'+i+'.kicad_pcb')
report=json.loads(Path('feedback/'+i+'.json').read_text())
sha=hashlib.sha256(target.read_bytes()).hexdigest()
print('External sha field (unspecified scope)',report['sha'],'matches raw bytes',sha==report['sha'])
assert emit.emit(i+'.txt').replace('\n','\r\n').encode('utf8')==target.read_bytes()
assert target.read_text().startswith(emit.s[:emit.s.rindex(')')])
print('Candidate',i,'SHA256',sha,'input board prefix preserved, regenerated board text identical')
B=Board(i+'.txt')
B.save('audit-routes.txt')
for l in B.lines:
 if l[3]==2:continue
 for t in B.near(l)[1]:
  if t<l and t[3]==l[3] and t[0]==l[0]:assert len(set(intersection(t,l)))<=1
 x,y,u,v=axis(l)
 assert min(abs(x-u),abs(y-v),abs(abs(x-u)-abs(y-v)))<.00001
print('No collinear overlaps, all tracks at multiples of 45 degrees')
print('via diameters',collections.Counter(l[6] for l in B.lines if l[3]==2))
print('rail vias',collections.Counter(l[0] for l in B.lines if l[3]==2 and l[0] in (32,52,53)))
print('trace widths',collections.Counter(l[6] for l in B.lines if l[3]!=2))
for n in range(10,18,2):
 p,q=[ll([t for t in B.lines if t[0]==a]) for a in [n,n+1]]
 print(nets[n],nets[n+1],'F only',all(t[3]==0 for t in B.lines if t[0] in [n,n+1]),'lengths %.6f %.6f delta %.6f'%(p,q,abs(p-q)))
results=[]
for name,src in [('baseline',Path('input/neapolitan.kicad_pcb')),('recheck'+i,target)]:
 dst=Path('neapolitan.kicad_pcb')
 dst.write_bytes(src.read_bytes())
 Path('neapolitan.kicad_pro').write_bytes(Path('input/neapolitan.kicad_pro').read_bytes())
 with open(name+'.log','w') as out:
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--format','json','--refill-zones','--all-track-errors','-o',name+'.json',str(dst)],stdout=out,stderr=out,check=True)
 d=json.loads(Path(name+'.json').read_text(encoding='utf8'))
 c=collections.Counter((x['type'],x['severity']) for x in d['violations'])
 print(name,'missing',len(d['unconnected_items']),'categories',c)
 errors=collections.Counter((x['type'],x['description'],tuple(sorted((tuple(y['pos'].values()),y['description']) for y in x['items']))) for x in d['violations'] if x['severity']=='error')
 results.append(errors)
assert not d['unconnected_items']
print('New errors by position and item description:',results[1]-results[0])
assert not results[1]-results[0]
print('PASS')
