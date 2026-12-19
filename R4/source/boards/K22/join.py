from emit import *
import re
def join(base,path,key,exclude=[]):
 routes=json.load(open(base+'.json'))
 parts=[]
 for a in open(path).read().strip().split('\n\n'):
  if not a:continue
  parts.append([[int(n),int(l),*map(float,r)] for n,l,*r in [s.split() for s in a.splitlines()]])
 ids=[-1]*len(routes)
 for i,part in enumerate(parts):
  if i in exclude:continue
  routes.extend(part);ids.extend([i]*len(part))
 emit(routes,zones0())
 uu=re.findall(rb'\(uuid "([a-f0-9-]+)"',Path('ready.kicad_pcb').read_bytes()[next(Path('input').glob('*pcb')).stat().st_size-10:])
 json.dump(dict(zip([i.decode() for i in uu],ids)),open(key+'ids.json','w'))
 json.dump(routes,open(key+'rt.json','w'))
def bad(key):
 d=json.load(open(key+'ids.json'))
 return set(d.get(i['uuid'],-1) for v in json.load(open(key+'.json',encoding='utf8'))['violations'] for i in v['items'])-{-1}
if __name__=='__main__':join('early','paths','second',bad('second') if len(sys.argv)>1 else [])

