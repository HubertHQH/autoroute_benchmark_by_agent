import re,math,collections,pathlib
board=pathlib.Path('input/interf_u.kicad_pcb').read_text(encoding='utf8')
def parse():
 stack=[[]]
 for t in re.findall(r'"(?:[^"\\]|\\.)*"|[()]|[^\s()"]+',board):
  if t=='(': stack.append([])
  elif t==')':
   a=stack.pop()
   stack[-1].append(a)
  else: stack[-1].append(t.strip('"'))
 return stack[0][0]
def allof(s,k):return [a for a in s if type(a)==list and a[0]==k]
def field(s,k,d=[]):return next(iter(allof(s,k)),[k]+d)[1:]
root=parse()
names={int(n):v for _,n,v in allof(root,'net')}
pads=[]
nets=collections.defaultdict(list)
for fp in allof(root,'footprint'):
 x,y,*a=map(float,field(fp,'at'));a=math.radians((a+[0])[0])
 ref=field(fp,'property')[1]
 vals=collections.Counter()
 for p in allof(fp,'pad'):
  u,v,*b=map(float,field(p,'at'));b=(b+[0])[0]
  xx=round(x+math.cos(a)*u+math.sin(a)*v,6); yy=round(y+math.cos(a)*v-math.sin(a)*u,6)
  w,h=map(float,field(p,'size'))
  if b%180==90:w,h=h,w
  assert b%90==0
  n=int(field(p,'net',[0])[0])
  z={'*.Cu':2,'F.Cu':0,'B.Cu':1}[field(p,'layers')[0]]
  rad=min(w,h)*float(field(p,'roundrect_rratio',[.5 if p[3] in ('circle','oval') else 0])[0])
  vals[(w,h,rad,z)]+=1
  nets[n].append(len(pads))
  pads.append((n,xx,yy,w,h,rad,z,ref+'.'+p[1]))
 if __name__=='__main__':print(ref,x,y,vals)
if __name__=='__main__':
 with open('pads','w') as f:
  for p in pads:print(*p,file=f)
 for n,ps in sorted(nets.items()):
  if n and len(ps)>1:print(n,names[n],*(pads[i][-1] for i in ps))
 print(len(pads),sum(len(ps)-1 for n,ps in nets.items() if n))
