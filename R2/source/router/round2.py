from check import *
import uuid,math
def config(d,kind,step=None):
 r=d/kind;r.mkdir(exist_ok=True)
 cfg=load(d/'rules.json');mins=cfg['minima'];g=load(d/'geometry.json')
 rows=(d/'geometry.txt').read_text().splitlines()
 table={}
 for n,x in cfg['nets'].items():
  w,c,vd,dr=[x[j] for j in ('w','c','via','drill')]
  if not kind.startswith('standard'):
   w=min(w,max(mins['w'],.10 if len(g['layers'])>2 else .16))
   dr=min(dr,max(.2,mins['drill']))
   vd=min(vd,max(mins['via'],dr+2*max(.075,mins['ann'])))
  table[n]=tuple(round(t,6) for t in (w,c,vd,dr))
 profiles=list(collections.Counter(table.values()))
 profiles.sort(key=lambda k:k[0]+k[1]+k[2])
 v=rows[0].split()
 step=step or {'K01':.127,'K02':.127,'K03':.127,'K04':.127,'K05':.05,'K06':.1,'K07':.05,'K08':.05,'K11':.08,'K12':.08,'K14':.08,'K19':.1,'K28':.15875,'K29':.127,'K30':.127}.get(d.name,float(v[1]))
 ax,ay=(131.68,80.2) if d.name=='K12' else (0,0)
 v[1]=str(step);v[6]=str(mins['edge'])
 hdr=[' '.join(v),f'{len(profiles)} {ax} {ay}']+[' '.join(map(str,p)) for p in profiles]
 for j,row in enumerate(rows):
  if row.startswith('N '):
   _,n,c,crit=row.split();rows[j]=f'N {n} {table[n][1]} {crit} {profiles.index(table[n])}'
 (r/'geometry.txt').write_text('\n'.join(hdr+rows[1:])+'\n')
 dump(r/'profile.json',dict(grid=step,table=table))
 return r
def solve(r,exe='route.exe',limit=360):
 if (r/'route.json').exists():return
 stamp=now();t=time.perf_counter()
 with (r/'geometry.txt').open('rb') as i,(r/'search.log').open('wb') as o:
  subprocess.run([root/exe],cwd=r,stdin=i,stderr=o,check=True,timeout=limit)
 data=dict(start=stamp,seconds=time.perf_counter()-t,end=now(),stages=(r/'search.log').read_text().splitlines(),exe=exe,code=sha(root/('classes.cpp' if exe=='route.exe' else 'negotiate.cpp')))
 dump(r/'route.json',data);print(r.parent.name,r.name,data['stages'][-1],flush=True)
def write(r,skip):
 d=r.parent;g=load(d/'geometry.json');table=load(r/'profile.json')['table']
 p=board(d/'base');dst=r/'pcb';dst.mkdir(exist_ok=True)
 for f in p.parent.iterdir():
  if f.suffix in ('.pro','.kicad_pro','.kicad_dru'):shutil.copyfile(f,dst/f.name)
 raw=p.read_bytes().rstrip()
 assert raw.endswith(b')')
 ids={}
 with (dst/p.name).open('wb') as out:
  out.write(raw[:-1])
  for i,line in enumerate((r/'paths.txt').read_text().splitlines()):
   rid,n,kind,x,y,*more=line.split()
   if rid in skip:continue
   uid=str(uuid.uuid5(uuid.NAMESPACE_URL,f'astra63-r2/{d.name}/{i}/{line}'))
   ids[uid]=rid
   net=json.dumps(g['names'][n],ensure_ascii=False)
   w,c,vd,dr=table[n]
   if kind=='T':
    u,v,l=more
    layer=['F.Cu']+['In%d.Cu'%j for j in range(1,len(g['layers'])-1)]+['B.Cu']
    data=f'(segment (start {x} {y}) (end {u} {v}) (width {w:.6f}) (layer "{layer[int(l)]}")'
   else:
    data=f'(via (at {x} {y}) (size {vd:.6f}) (drill {dr:.6f}) (layers "F.Cu" "B.Cu")'
   out.write(f'\t{data} (net {net}) (uuid "{uid}"))\n'.encode())
  out.write(b')\n')
 return ids
def finish(r):
 if (r/'finish.json').exists():return
 stamp=now();t=time.perf_counter();skip=set();passes=[]
 for i in range(6):
  ts=time.perf_counter()
  ids=write(r,skip)
  w=time.perf_counter()-ts
  a=drc(r,'pcb',240)
  bad=set()
  for v in a['violations']:
   if v['severity']!='error' and v['type'] not in ('track_dangling','via_dangling'):continue
   rids=[ids[x['uuid']] for x in v['items'] if x['uuid'] in ids]
   if rids:bad.add(max(rids,key=int))
  passes.append(dict(write_s=w,**load(r/'pcb.time.json'),bad=sorted(bad,key=int)))
  if not bad or i==5:break
  shutil.copyfile(r/'pcb.json',r/f'drc_{i}.json')
  skip.update(bad)
 dump(r/'finish.json',dict(start=stamp,seconds=time.perf_counter()-t,done=now(),passes=passes,removed=len(skip),board=sha(board(r/'pcb'))))
 print('DONE',r.parent.name,r.name,passes[-1]['unconnected'],len(skip),flush=True)
def main():
 kind=sys.argv[1]
 ids=[int(x) for x in sys.argv[3:]] or [12]+[i for i in range(1,31) if i!=12]
 for i in ids:
  d=root/('K%02d'%i);r=d/kind
  if sys.argv[2]=='search':
   if not (r/'route.json').exists():solve(config(d,kind))
  elif sys.argv[2]=='finish':
   for _ in range(360):
    if (r/'route.json').exists():break
    time.sleep(1)
   finish(r)
if __name__=='__main__':main()
