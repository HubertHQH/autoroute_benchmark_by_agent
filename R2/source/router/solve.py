from check import *
import concurrent.futures,uuid
def solve(d):
 if (d/'route.json').exists():return
 stamp=now();t=time.perf_counter()
 with (d/'geometry.txt').open('rb') as i,(d/'search.log').open('wb') as o:
  subprocess.run([root/'route.exe'],cwd=d,stdin=i,stderr=o,check=True,timeout=3000)
 data=dict(start=stamp,seconds=time.perf_counter()-t,end=now(),stages=(d/'search.log').read_text().splitlines(),code=sha(root/'search.cpp'))
 dump(d/'route.json',data);print(d.name,data['stages'][-1],flush=True)
def write(d,skip):
 g=load(d/'geometry.json')
 p=board(d/'base')
 dst=d/'routed';dst.mkdir(exist_ok=True)
 for f in p.parent.iterdir():
  if f.suffix in ('.pro','.kicad_pro','.kicad_dru'):shutil.copyfile(f,dst/f.name)
 raw=p.read_bytes().rstrip()
 assert raw.endswith(b')')
 ids={}
 with (dst/p.name).open('wb') as out:
  out.write(raw[:-1])
  for i,line in enumerate((d/'paths.txt').read_text().splitlines()):
   rid,n,kind,x,y,*more=line.split()
   if rid in skip:continue
   uid=str(uuid.uuid5(uuid.NAMESPACE_URL,f'astra63-routing/{d.name}/{i}/{line}'))
   ids[uid]=rid
   net=json.dumps(g['names'][n],ensure_ascii=False)
   if kind=='T':
    u,v,l=more
    layer=['F.Cu']+['In%d.Cu'%j for j in range(1,len(g['layers'])-1)]+['B.Cu']
    data=f'(segment (start {x} {y}) (end {u} {v}) (width {g["width"]:.6f}) (layer "{layer[int(l)]}")'
   else:
    data=f'(via (at {x} {y}) (size {g["via"]:.6f}) (drill {g["drill"]:.6f}) (layers "F.Cu" "B.Cu")'
   out.write(f'\t{data} (net {net}) (uuid "{uid}"))\n'.encode())
  out.write(b')\n')
 return ids
def finish(d):
 if (d/'finish.json').exists():return
 stamp=now();t=time.perf_counter();skip=set();passes=[]
 for i in range(6):
  ts=time.perf_counter()
  ids=write(d,skip)
  w=time.perf_counter()-ts
  a=drc(d,'routed')
  bad=set()
  for v in a['violations']:
   if v['severity']!='error' and v['type'] not in ('track_dangling','via_dangling'):continue
   rids=[ids[x['uuid']] for x in v['items'] if x['uuid'] in ids]
   if rids:bad.add(max(rids,key=int))
  passes.append(dict(write_s=w,**load(d/'routed.time.json'),bad=sorted(bad,key=int)))
  if not bad or i==5:break
  shutil.copyfile(d/'routed.json',d/f'drc_{i}.json')
  skip.update(bad)
 dump(d/'finish.json',dict(start=stamp,seconds=time.perf_counter()-t,done=now(),passes=passes,removed=len(skip),board=sha(board(d/'routed'))))
def main():
 targets=[root/j for j in sys.argv[2:]] or sorted(root.glob('K??'))
 func=solve if sys.argv[1]=='search' else finish
 for d in targets:
  try:func(d)
  except Exception as exc:print(d.name,repr(exc),flush=True)
if __name__=='__main__':main()
