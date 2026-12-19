import collections,sys,math,json,itertools
nm=json.load(open('nets.json'))
def evalfile(f):
 graph=collections.defaultdict(list);vias=set();tuples=[];sizes=collections.Counter()
 for row in open(f):
  n,l,x,y,u,v,*w=map(float,row.split());w=w[0] if w else .2
  if l<0:vias.add((n,x,y));continue
  for a,b,c,d in ((x,y,u,v),(u,v,x,y)):
   graph[n,l,a,b].append((c,d,w))
  if abs((abs(x-u)-abs(y-v)))>.00001 and x!=u and y!=v:tuples.append((n,l,x,y,u,v))
  sizes[round(w,3)]+=math.hypot(u-x,v-y)
 print('offangle',len(tuples),'widths',[(k,round(v,2)) for k,v in sizes.items()])
 cc=collections.Counter();sharp=[]
 for (n,l,x,y),es in graph.items():
  if (n,x,y) in vias:continue
  for (u,v,w),(a,b,c) in itertools.combinations(es,2):
   d=round(math.degrees(math.acos(min(1,max(-1,((u-x)*(a-x)+(v-y)*(b-y))/math.hypot(u-x,v-y)/math.hypot(a-x,b-y))))))
   cc[len(es),d]+=1
   if d<90:sharp.append([nm[int(n)],int(l),x,y,d])
 print('corners',cc.most_common(12),'sharp',len(sharp),sharp[:6])
if __name__=='__main__':evalfile(sys.argv[1])
