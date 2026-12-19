from report import *
from math import hypot
from collections import defaultdict
classes={q[2]:q[4] for q in p}
codes={v:k for k,v in nets.items()}
padmap={(q[0],q[1]):q for q in p}
def zones():
 zs=zones0()
 zs[1]=zone(1,10,[(69.2,111.9),(206.55,111.9),(206.55,201.2),(147.8,201.2),(147.8,208.45),(114.25,208.45),(114.25,201.2),(83.45,201.2),(83.45,209.45),(69.2,209.45)])
 zs += [zone(38,8,[(116,197),(168,197),(168,191),(196,191),(196,140),(183,140),(183,131),(206.5,131),(206.5,201.2),(123,201.2),(123,202.3),(116,202.3)])]
 return zs
def makegeo(routes):
 f=open('geom','w')
 for q in p:
  ref,num,n,name,cl,x,y,_,__,ang,s,rr,h,k,ly,bb,id=q
  if not ly:continue
  X,Y,U,V=bb
  a,b=(U-X)/2,(V-Y)/2
  r=min(a,b) if s in (0,2) else rr if s==4 else 0
  print(n or -1,-1 if h else (0 if ly[0]==0 else 11),(X+U)/2,(Y+V)/2,a-r,b-r,r,.5 if not num and not h else .2 if cl=='12V' or h else .1,1,file=f)
 for x,y,u,v in [(103.1,163.33,123.11,169.7),(102.62,191.03,109.18,196.58)]:
  print(-1,0,(x+u)/2,(y+v)/2,(u-x)/2,(v-y)/2,0,.1,1,file=f)
 for n,l,x,y,u,v,w in routes:
  print(n,l,x,y,u,v,w/2,.2 if classes[n]=='12V' else .1,2 if l<0 else 0,file=f)
 f.close()
def location(a):
 s=a['description']
 x,y=a['pos'].values()
 l=11 if 'B.Cu' in s and 'F.Cu' not in s else 0
 for i in range(1,11):
  if f'In{i}.Cu' in s:l=i
 if a['uuid'] in byid:
  q=byid[a['uuid']]
  if q[0]=='J9':y=209
  if q[0].startswith('NT'):
   x+=.047*(1 if x>padmap[q[0],'1' if q[1]=='2' else '2'][5] else -1)
 return x,y,l
def todo(key):
 todo=[]
 for i,d in enumerate(json.load(open(key+'.json',encoding='utf8'))['unconnected_items']):
  a,b=d['items'];n=codes[nn(a)]
  x,y,l=location(a);u,v,o=location(b)
  todo.append((i,n,x,y,l,u,v,o))
 return todo
def tasks(key,base):
 routes=json.load(open(base+'.json'))
 ts=[]
 for i,n,x,y,l,u,v,o in todo(key):
  if n==1 and (y>200 or v>200):continue
  if n==38 and hypot(u-x,v-y)>4:continue
  ts.append((i,n,x,y,l,u,v,o))
 # power plane stubs
 for q in p:
  ref,num,n=q[:3]
  if n==1 and q[6]>200 and not q[12] or n==38 and (ref,num) in [('Q13','2'),('C204','2'),('C202','2'),('C173','2'),('C177','2'),('TP25','1'),('TP16','1')]:
   x,y,l=location(dict(uuid=q[-1],description='B.Cu' if q[14][0]==2 else 'F.Cu',pos={'x':q[5],'y':q[6]}))
   if ref=='J9':
    u=round(x,4)
    v=207.94 if l==0 else 207.19
    routes.extend([[1,l,u,y,u,v,.25],[1,-1,u,v,u,v,.45]])
   else:ts.append((10000+p.index(q),n,x,y,l,0,0,-1))
 makegeo(routes)
 json.dump(routes,open('base.json','w'))
 order(ts)
def order(ts):
 def priority(t):
  i,n,x,y,l,u,v,o=t
  c=classes[n]
  w=.3 if c=='12V' or n==11 else .18 if c=='Supply' and 'SEN' not in nets[n] else .13 if 'DQS' in c else .148 if '40Ohm' in c else .22 if 'PCIe' in c and (y>=208 and v>=203 or v>=208 and y>=203) else .1
  d=hypot(x-u,y-v)
  return (0 if c=='12V' or n==11 else 1 if o==-1 else 2 if d<3 else 3 if 'diff' in c else 4, d if 'diff' not in c else n, (*t,w,.2 if c=='12V' else .1))
 with open('jobs','w') as f:
  for _,__,t in sorted(map(priority,ts)):print(*t,file=f)
def results(path='result'):
 parts=defaultdict(list)
 for row in open(path):
  i,n,l,*data=row.split()
  parts[int(i)].append([int(n),int(l),*map(float,data)])
 return parts
def finish(key,exclude=[],base='base',path='result'):
 routes=json.load(open(base+'.json'));ids=[-1]*len(routes)
 for i,part in results(path).items():
  if i in exclude:continue
  ids.extend([i]*len(part));routes.extend(part)
 writeboard(key,routes,ids)
def writeboard(key,routes,ids,zs=None):
 import re
 emit(routes,zones() if zs is None else zs)
 uu=re.findall(rb'\(uuid "([a-f0-9-]+)"',Path('ready.kicad_pcb').read_bytes()[next(Path('input').glob('*pcb')).stat().st_size-10:])
 json.dump(dict(zip([i.decode() for i in uu],ids)),open(key+'ids.json','w'))
 json.dump(routes,open(key+'rt.json','w'))
if __name__=='__main__':tasks('feedback/003.drc','thirdOKrt')
