from prepare import *
import uuid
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
   uid=str(uuid.uuid5(uuid.NAMESPACE_URL,f'astra63-r3/protocol-v1/{i}/{line}'))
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
