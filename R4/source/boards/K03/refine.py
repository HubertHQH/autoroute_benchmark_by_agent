from tune import *
r.clear()
skip=set(take([33,(44,45),(53,56),(61,62),(67,69),(77,79),(85,90),(82,84),(94,98),(108,111),(118,120),(138,141),(152,153),(158,159)]))
for i,row in enumerate(read('route003.txt'),1):
 if i in skip:continue
 n,l,x,y,u,v,w=row
 if n==92:l=1
 if i==2:y=v=125.285
 if i==3:y=v=118.17
 if i==17:y=v=114.605
 if i in (126,127): 
  if i==126:u=208.915
  else:x=208.915;u=210.185
 if i==128:x=210.185
 r.append((n,l,x,y,u,v,w))
path(3,0,.8,78.3,89.7,84.582,89.7,84.582,83.058,96.52,71.12)
path(1,1,.8,145,97.79,145,93.565,139.065,87.63)
path(88,0,.32,130.81,111.76,132.3,113.25,138.845,113.25,140.335,111.76)
path(100,0,.32,143.51,96.52,140.55,96.52,134.835,102.235)
path(100,0,.32,139.065,83.82,140.55,85.305,140.55,96.52)
path(101,1,.32,152.4,68.58,152.4,70.7,145.63,77.47,139.065,77.47)
path(104,0,.32,147.32,68.58,147.32,71.12,147.955,71.755,147.955,89.789,149.225,91.059)
# socket rails, short pin-row necks
path(13,0,.55,215.265,71.12,213.995,72.39,210.1,72.39)
path(13,0,.34,210.1,72.39,205.19,72.39)
path(13,0,.55,205.19,72.39,203.92,71.12,198.755,71.12)
path(13,0,.55,215.519,118.11,214.249,116.84,210.35,116.84)
path(13,0,.34,210.35,116.84,205.45,116.84)
path(13,0,.55,205.45,116.84,201.295,116.84,196.85,112.395)
path(39,1,.32,186.69,116.84,185.42,115.57,139.065,115.57,135.255,111.76)
path(39,1,.32,190.5,50.8,184.56,56.74,184.56,115.57)
path(1,0,.8,110.49,78.867,112.4,80.777,112.4,111.887)
path(86,1,.32,107.95,108.585,109.82,108.585,119.38,118.145,119.38,120.65,120.65,121.92,123.19,121.92,125.73,119.38)
path(85,1,.32,120.65,119.38,127,113.03,127,103.124,139.065,91.059)
def split():
 old=r[:];r.clear()
 for n,l,x,y,u,v,w in old:
  pts={(x,y),(u,v)}
  for m,k,a,b,c,d,_ in old:
   if m==n and k==l:
    for h,j in [(a,b),(c,d)]:
     if abs((j-y)*(u-x)-(h-x)*(v-y))<1e-5 and (h-x)*(h-u)+(j-y)*(j-v)<-1e-5:pts.add((h,j))
  p=sorted(pts,key=lambda a: math.dist(a,(x,y)))
  for (a,b),(c,d) in zip(p,p[1:]):path(n,l,w,a,b,c,d)
def check(tag,clear=.30,gap=.30,bridge=.42):
 split()
 print('Length',sum(math.hypot(u-x,v-y) for n,l,x,y,u,v,w in r),'segments',len(r))
 with open('out.txt','w') as o:
  for row in r:print(*[round(a,6) for a in row],file=o)
 emit(extra=''.join(zone(l,'',gap,bridge).replace('clearance 0.32','clearance '+str(clear)) for l in 'FB'))
 drc(tag)
 j=json.load(open(tag+'.json',encoding='utf8'))
 for v in j['violations']+j['unconnected_items']:
  if v['type']!='lib_footprint_issues':print(v['description'],[(o['description'],o['pos']) for o in v['items']])
if __name__=='__main__':check('check4')
