from pathlib import Path
import random,hashlib,json,shutil
root=Path(__file__).resolve().parent
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def stage():
 cases=[]
 for folder in sorted(root.parent.glob('K[0-9][0-9]_*')):
  inputs=list((folder/'unrouted').glob('*.kicad_pcb'))
  if not inputs:continue
  p,=inputs
  i=folder.name[:3];case=hashlib.sha256(('r3:a63:'+sha(p)).encode()).hexdigest()[:12]
  d=root/'cases'/case/'source';d.mkdir(parents=True)
  data={}
  for ext in ['.kicad_pcb','.kicad_pro','.pro','.kicad_dru']:
   file=p if ext=='.kicad_pcb' else folder/'original'/(p.stem+ext)
   if not file.is_file():continue
   q=d/file.name;shutil.copyfile(file,q);assert sha(q)==sha(file)
   data[q.name]=sha(q)
  assert len(data)>1
  cases.append(dict(id=i,case=case,project=folder.name,hashes=data))
 assert [a['id'] for a in cases]==['K%02d'%n for n in range(1,31)]
 random.Random(6303).shuffle(cases)
 (root/'index.json').write_text(json.dumps(cases,indent=2),encoding='utf8')
 print(len(cases))
if __name__=='__main__':stage()
