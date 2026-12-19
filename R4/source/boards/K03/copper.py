from pcb import *
def scan(tag,src):
 shutil.copyfile(src,'filled.kicad_pcb')
 shutil.copyfile(orig.with_suffix('.kicad_pro'),'filled.kicad_pro')
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--all-track-errors','--format','json','-o',tag+'.json','filled.kicad_pcb'],check=True,stderr=open(tag+'.log','w'))
 j=json.load(open(tag+'.json',encoding='utf8'))
 print(tag,len(j['unconnected_items']),collections.Counter((a['type'],a['severity']) for a in j['violations']))
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\python.exe','refill.py',tag+'pcb'],check=True)
 text=Path(tag+'pcb.kicad_pcb').read_text(encoding='utf8')
 out=[]
 for seg in text.split('(filled_polygon')[1:]:
  layer=re.search(r'\(layer "([FB]).Cu"',seg)[1]
  points=[tuple(map(float,m)) for m in re.findall(r'\(xy (\S+) ([^\s)]+)\)',seg.split('(pts')[1].split(chr(10)+chr(9)*3+')')[0])]
  edges=list(zip(points,points[1:]+points[:1]))
  area=abs(sum((x*u-y*v) for (x,y),(v,u) in edges))*.5
  def inside(x,y):
   return sum((b>y)!=(d>y) and a+(c-a)*(y-b)/(d-b)>x for (a,b),(c,d) in edges)%2
  spokes={}
  for n,x,y,w,h,r,sm,ref in pads:
   if n!=2:continue
   dirs=[(1,0),(-1,0),(0,1),(0,-1)]
   if w==h and w==2*r:dirs=[(i*.7071,j*.7071) for i in [1,-1] for j in [1,-1]]
   hits=sum(inside(x+dx*(w/2+.15),y+dy*(h/2+.15)) for dx,dy in dirs)
   if hits:spokes[ref]=hits
  print(layer,len(points),round(area,2),len(spokes),{k:v for k,v in spokes.items() if v<3 or area<100})
  out.append((layer,area,points,spokes))
 for n,x,y,w,h,r,sm,ref in pads:
  if n!=2:continue
  s=sum(s.get(ref,0) for l,a,p,s in out)
  if s<6:print(ref,s,[(l,b[ref]) for l,a,p,b in out if a>10 and ref in b])
 return out
if __name__=='__main__':scan(sys.argv[1],sys.argv[2])
