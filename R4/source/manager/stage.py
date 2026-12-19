from launch import *
import random,collections
prev=ROOT.parent/'Astra63_R3_Blind'
def stage():
 assert sha(prev/'freeze.json')=='bae0bad88638c753aa3f195be94eb41f8a91059a49ef077a1e5a194c737f9ecd'
 assert sha(prev/'CLOSED.json')=='f4d601eaf356ea5687e39d7defacee0099f871622966422a89e73fa6fc8681ab'
 closed=read(prev/'CLOSED.json');items=[]
 for v in read(prev/'index.json'):
  c=v['case'];l=prev/'ledger'/c;d=prev/'cases'/c
  assert sha(l/'sealed.json')==closed['seals'][c];s=read(l/'sealed.json')
  assert sha(l/'manifest.json')==s['manifest']
  manifest=read(l/'manifest.json')
  tok=hashlib.sha256(('r4:kicad:'+c).encode()).hexdigest()[:14]
  base=ROOT/'evidence'/tok/'base';work=ROOT/'agents'/tok
  for p in [base/'input',work/'input',work/'feedback',work/'submit']:p.mkdir(exist_ok=True,parents=True)
  fs={}
  for k,w in v['hashes'].items():
   p=ROOT.parent/v['project']/('unrouted' if k.endswith('.kicad_pcb') else 'original')/k
   assert sha(p)==w
  for p in (d/'input').iterdir():
   if p.suffix not in ('.kicad_pcb','.kicad_pro','.kicad_dru'):continue
   assert sha(p)==manifest['input/'+p.name]
   if p.suffix=='.kicad_pcb':assert sha(p)==v['hashes'][p.name]
   if p.suffix=='.kicad_pro':assert sha(p)==s['baseline']['project']
   for a in [base,work]:shutil.copyfile(p,a/'input'/p.name)
   fs[p.name]=sha(p)
  for k in ['input.stats.json','input.nets.json','drc0.json','rules.json','geometry.json']:
   assert sha(d/k)==manifest[k]
   shutil.copyfile(d/k,base/k)
  # No router state or prior results enter the agent's directory.
  put(base/'baseline.json',s['baseline'])
  items.append(dict(id=v['id'],name=v['project'][4:],token=tok,files=fs,r3case=c,base={p.name:sha(p) for p in base.iterdir() if p.is_file()}))
 assert len(items)==30
 put(ROOT/'index.json',items)
 print('staged',len(items),flush=True)
if __name__=='__main__':stage()
