from plane import *
def read(file):
 return [(int(n),int(l),*map(float,(x,y,u,v,w))) for n,l,x,y,u,v,w in map(str.split,open(file))]
r1=read('route001.txt')
r2=read('route2.txt')
r=[]
def path(n,l,w,*a):
 assert len(a)%2==0
 for i in range(0,len(a)-2,2):
  x,y,u,v=a[i:i+4]
  if abs(x-u)*abs(y-v)>0.00001 and abs(abs(x-u)-abs(y-v))>.00001:print('slope',n,x,y,u,v)
  r.append((n,l,x,y,u,v,w))
for i,row in enumerate(r1,1):
 n,l,x,y,u,v,w=row
 if n in (13,38,39,4):continue
 if i in (2,4,29,53,87):continue
 if i==3:x=100.33
 if i==5:x=100.33
 if i==30:x=115.57
 if i==54:x=84.582
 if i==88:y=116.078;u-=.254
 if i==89:x-=.254
 r.append((n,l,x,y,u,v,w))
for i,row in enumerate(r2,1):
 n,l,x,y,u,v,w=row
 if n not in (13,38,39,4):continue
 if n==13:
  if i in (105,127):w=.34
  elif i in (104,106,126):w=.34
  else:w=.55
  if i in (31,32,91,92,93):continue
 if i in (211,212,171,102,103):continue
 if i==101:v=115.951
 r.append((n,l,x,y,u,v,w))
path(13,0,.55,179.07,120.65,181.61,118.11,181.61,114.3,186.69,109.22)
path(13,1,.55,142.24,97.79,143.637,99.187,148.971,99.187)
path(38,0,.32,188.341,115.951,186.69,114.3)
path(38,0,.32,188.341,124.079,188.722,124.46,208.788,124.46)
path(39,1,.32,190.5,50.8,182.88,58.42,182.88,115.57)
def write(tag):
 print(len(r),sum(math.hypot(u-x,v-y) for n,l,x,y,u,v,w in r))
 with open('out.txt','w') as o:
  for row in r:print(*[round(a,6) for a in row],file=o)
 emit(extra=zone('F')+zone('B'));drc(tag)
 j=json.load(open(tag+'.json',encoding='utf8'))
 for v in j['violations']+j['unconnected_items']:
  if v['type']!='lib_footprint_issues':print(v['description'],[(o['description'],o['pos']) for o in v['items']])
if __name__=='__main__':write('check')
