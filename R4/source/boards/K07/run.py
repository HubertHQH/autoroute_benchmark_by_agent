from pathlib import Path
import sys,json,subprocess,collections,uuid,time,shutil
root=Path('.')
inputfile=next(Path('input').glob('*.kicad_pcb'))
work=Path("work.kicad_pcb")
def gen(rows,zones=None):
 board=inputfile.read_text(encoding='utf8').rstrip()[:-1]
 layers=['F.Cu','B.Cu','In2.Cu','In3.Cu','In1.Cu','In4.Cu']
 items=[]
 for row in rows:
  n,l,x,y,X,Y,*rest=row.split()
  w=rest[0] if rest else "0.13"
  if l=="-1":
   a=f'(via (at {x} {y})(size 0.45)(drill 0.3)(layers "F.Cu" "B.Cu")'
  else:a=f'(segment(start {x} {y})(end {X} {Y})(width {w})(layer "{layers[int(l)]}")'
  items.append(f'{a}(net {n})(uuid "{uuid.uuid4()}"))')
 if zones==None:zones=[(1,'GND','In1.Cu',76,20,136,85),(1,'GND','In4.Cu',76,20,136,85),(97,'+5V','In3.Cu',76,20,136,85),(130,'M2_3V3','In2.Cu',98,24,132,75)]
 for n,name,l,x,y,X,Y in zones:
  items.append(f'(zone(net {n})(net_name "{name}")(layer "{l}")(uuid "{uuid.uuid4()}")(hatch edge 0.5)(connect_pads yes(clearance 0.2))(min_thickness 0.15)(fill yes(thermal_gap 0.3)(thermal_bridge_width 0.3))(polygon(pts(xy {x} {y})(xy {X} {y})(xy {X} {Y})(xy {x} {Y}))))')
 work.write_text(board+'\n'+'\n'.join(items)+'\n)\n',encoding='utf8')
def check(tag):
 start=time.time()
 with open(f'{tag}.log','wb') as f:
  r=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',tag+'.json',str(work)],stdout=f,stderr=f)
 print('DRC',r.returncode,round(time.time()-start,2))
 r.check_returncode()
 a=json.load(open(tag+'.json',encoding='utf8'))
 print(collections.Counter((i['severity'],i['type']) for i in a['violations']),len(a['unconnected_items']))
 for i in [v for v in a['violations'] if v['severity']=='error'][:10]:print(i['description'],[(j['description'],j['pos']) for j in i['items']])
 return a
def submit(tag):
 tmp=Path('new.kicad_pcb')
 shutil.copyfile(work,tmp)
 tmp.rename(Path('submit')/(tag+'.kicad_pcb'))
 print('submitted',tag)
if __name__=='__main__':
 tag=sys.argv[1]
 if tag=='base':shutil.copyfile(inputfile,work)
 else:gen(open('routes.txt'))
 a=check(tag)
 if 'submit' in sys.argv and not any(v['severity']=='error' for v in a['violations']):submit(tag)
