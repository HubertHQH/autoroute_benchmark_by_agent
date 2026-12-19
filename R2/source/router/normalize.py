from geometry import *
from stage import old
def normalize(d):
 t=time.perf_counter()
 for kind,src in [('previous',old/d.name/'result'),('reference',old/d.name/'human'),('initial',d/'input')]:
  dst=d/kind;dst.mkdir(exist_ok=True)
  p=board(src);q=dst/p.name
  if not q.exists():
   if kind!='previous' and not p.with_suffix('.kicad_pro').exists():
    # Only load a private copy, carrying legacy settings and no pre-existing project lock.
    clone=d/('raw_'+kind);copy(src,clone)
    b=k.LoadBoard(str(board(clone)));assert k.SaveBoard(str(q),b,True)
   else:shutil.copyfile(p,q)
  for f in (d/'base').iterdir():
   if f.suffix in ('.kicad_pro','.kicad_dru'):shutil.copyfile(f,dst/f.name)
  assert sha(q.with_suffix('.kicad_pro'))==load(d/'rules.json')['project']
 dump(d/'normalized.json',dict(seconds=time.perf_counter()-t,done=now(),project=load(d/'rules.json')['project']))
 print(d.name,'normalized',flush=True)
if __name__=='__main__':
 for d in sorted(root.glob('K??')):
  if not (d/'normalized.json').exists():normalize(d)
 os._exit(0)
