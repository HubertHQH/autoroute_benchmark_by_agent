from emit import *
import math
def prep(routes,key):
 f=open('geo','w')
 for q in p:
  ref,num,n,name,cl,x,y,_,__,ang,s,rr,h,k,ly,bb,id=q
  if not ly:continue
  X,Y,U,V=bb
  a,b=(U-X)/2,(V-Y)/2
  r=min(a,b) if s in (0,2) else rr if s==4 else 0
  print(n or -1,-1 if h else (0 if ly[0]==0 else 11),(X+U)/2,(Y+V)/2,a-r,b-r,r,.51 if not num and not h else .21 if cl=='12V' or h or s>=5 else .1,1,file=f)
 for n,l,x,y,u,v,w in routes:
  m=max(1,math.ceil(math.hypot(u-x,v-y)/.06))
  for k in range(m+1):
   print(n,l,x+(u-x)*k/m,y+(v-y)*k/m,0,0,w/2,.2 if classes[n]=='12V' else .1,int(l<0),file=f)
 f.close()
 todo=[]
 codes={v:k for k,v in nets.items()}
 for d in json.load(open(key+'.json',encoding='utf8'))['unconnected_items']:
  a,b=d['items']
  name=a['description'].split('[')[-1].split(']')[0]
  if name not in codes:continue
  n=codes[name]
  if classes[n]=='12V':continue
  def xyz(a):
   return (*a['pos'].values(),11 if 'B.Cu' in a['description'] and 'F.Cu' not in a['description'] else 0)
  x,y,l=xyz(a);u,v,o=xyz(b)
  todo.append((math.hypot(u-x,v-y),n,x,y,l,u,v,o))
 with open('todo','w') as f:
  for d,*a in sorted(todo):print(*a,file=f)
classes={q[2]:q[4] for q in p}
if __name__=='__main__':prep(json.load(open('early.json')),'first')
