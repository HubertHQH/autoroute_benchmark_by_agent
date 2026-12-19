import re,math,sys,shutil,subprocess,json,uuid,collections
from pathlib import Path
orig=Path('input/pic_programmer.kicad_pcb')
data=orig.read_text(encoding='utf8')
def parse():
 stack=[[]]
 for s in re.findall(r'"(?:[^"\\]|\\.)*"|[()]|[^\s()"]+',data):
  if s=='(':stack.append([])
  elif s==')':
   v=stack.pop();stack[-1].append(v)
  else:stack[-1].append(s.strip('"'))
 return stack[0][0]
def items(f,t):return [a for a in f if type(a)==list and a[0]==t]
def get(f,t,d=[]):return next((a[1:] for a in items(f,t)),d)
pads=[]
nets=['']
for f in items(parse(),'footprint'):
 ref=get(f,'property')[1]
 X,Y,A=map(float,(get(f,'at')+['0'])[:3])
 c=math.cos(math.radians(A));s=math.sin(math.radians(A))
 for p in items(f,'pad'):
  x,y,a=map(float,(get(p,'at')+['0'])[:3])
  assert a%90==0
  w,h=map(float,get(p,'size'))
  if a%180:w,h=h,w
  n=get(p,'net',[''])[0]
  if n not in nets:nets.append(n)
  radius=min(w,h)*float(get(p,'roundrect_rratio',[0.5 if p[3] in ('oval','circle') else 0])[0])
  if p[3]=='custom':w=1.3;h=1.5
  pads.append((nets.index(n),round(X+x*c+y*s,6),round(Y+y*c-x*s,6),w,h,radius,int(p[2]=='smd'),ref+'.'+p[1]))
def emit(src='out.txt',name='pic_programmer.kicad_pcb',extra=''):
 lines=[]
 for row in Path(src).read_text().splitlines():
  i,l,x,y,u,v,w=row.split()
  n=nets[int(i)]
  t=f'(segment (start {x} {y}) (end {u} {v}) (width {w}) (layer "{"FB"[int(l)]}.Cu")' if l!='2' else f'(via (at {x} {y}) (size {w}) (drill 0.5) (layers "F.Cu" "B.Cu")'
  lines.append(t+f' (net "{n}") (uuid "{uuid.uuid4()}"))\n')
 Path(name).write_text(data.rstrip()[:-1]+''.join(lines)+extra+')\n',encoding='utf8')
def drc(tag):
 shutil.copyfile(orig.with_suffix('.kicad_pro'),'pic_programmer.kicad_pro')
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',tag+'.json','pic_programmer.kicad_pcb'],check=True,stderr=open(tag+'.log','w'))
 j=json.load(open(tag+'.json',encoding='utf8'))
 print(tag,len(j['unconnected_items']),collections.Counter((a['type'],a['severity']) for a in j['violations']))
def submit(i):
 p=Path('submit')/(i+'.kicad_pcb')
 assert not p.exists() and len(i)==3
 shutil.copyfile('pic_programmer.kicad_pcb','hold.pcb')
 Path('hold.pcb').rename(p)
if __name__=='__main__':
 if len(sys.argv)==1:
  with open('pads.txt','w') as o:
   for p in pads:print(*p,file=o)
  for i,n in enumerate(nets):
   a=[p for p in pads if p[0]==i]
   if len(a)>1:print(i,n,len(a),' '.join(p[-1] for p in a))
  print(collections.Counter(p[3:7] for p in pads))
  shutil.copyfile(orig,'pic_programmer.kicad_pcb')
  drc('base')
 else:
  if sys.argv[1]=='send':submit(sys.argv[2])
  else:emit();drc(sys.argv[1])
