from width import *
def prune(src,dst):
 lines=open(src).readlines()
 data=[];pads=collections.defaultdict(list);tracks=collections.defaultdict(list)
 for g in geo:
  if g[0] and g[3]>.3:pads[g[0]].append(g)
 for line in lines:
  n,l,x,y,u,v,w=map(float,line.split())
  if l>=0:tracks[n,l].append(len(data))
  data.append((n,int(l),x,y,u,v,w))
 def covered(j):
  n,l,x,y,u,v,w=data[j]
  if l<0:return False
  for N,a,b,W,H,s,d,mask,B,C,t,*rest in pads[n]:
   if not int(mask)>>l&1 or (not d and l!=0):continue
   if l==1:W,H,s=B,C,t
   if s:
    if max(abs(x-a),abs(u-a))+w/2<W/2-.00001 and max(abs(y-b),abs(v-b))+w/2<H/2-.00001:return True
   elif max(hypot(x-a,y-b),hypot(u-a,v-b))+w/2<W/2-.00001:return True
  for i in tracks[n,l]:
   if j==i:continue
   N,L,a,b,c,d,W=data[i]
   if W>w and max(pseg(x,y,a,b,c,d),pseg(u,v,a,b,c,d))<(W-w)/2-.00001:return True
  return False
 cnt=0;total=0
 with open(dst,'w')as f:
  for j,line in enumerate(lines):
   if not covered(j):f.write(line);continue
   cnt+=1;n,l,x,y,u,v,w=data[j];total+=hypot(x-u,y-v)
 print('fully enclosed segments',cnt,'total length',round(total,4))
if __name__=='__main__':prune(sys.argv[1],sys.argv[2])
