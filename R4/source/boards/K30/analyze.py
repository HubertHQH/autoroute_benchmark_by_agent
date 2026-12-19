import math,collections,json
p=json.load(open('padsB.json')); nets=json.load(open('nets.json'))
blocked=[];dup=[];same=[]
def dist(x,y,b):
 n,u,v,w,h,a,s=b[:7]
 if a%180:w,h=h,w
 return math.hypot(max(0,abs(x-u)-w/2),max(0,abs(y-v)-h/2)) if s else math.hypot(x-u,y-v)-w/2
for i,a in enumerate(p):
 n,x,y,w,h=a[:5]
 if w>.01 or not n:continue
 for j,b in enumerate(p):
  if i==j or abs(x-b[1])>5 or abs(y-b[2])>5:continue
  d=dist(x,y,b)
  if d<.199:
   if b[0]==n:
    if d<.001 and (b[3]>.01 or i>j):same.append(i)
   else:
    blocked.append(i)
    if x==b[1] and y==b[2]:dup.append(i)
    break
print(len(blocked),len(dup),len(same),len(set(same)|set(blocked)))
c=collections.Counter(a[0] for a in p);k=collections.Counter(p[i][0] for i in blocked)
print(sum(min(c[n]-1,t) for n,t in k.items()),len(k),k.most_common(15))
print([n for n in k if c[n]==k[n]])
json.dump([blocked,same],open('skip.json','w'))
