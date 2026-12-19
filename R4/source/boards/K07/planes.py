from run import *
def change(src,dst,nets):
 with open(dst,'w') as f:
  for l in open(src):
   z=l.split()
   if int(z[0]) in nets and z[1]=='2':z[1]='3'
   print(*z,file=f)
def valid(a):
 return collections.Counter(x['type'] for x in a['violations'] if x['severity']=='error')=={'copper_edge_clearance':2} and len(a['unconnected_items'])==0
if __name__=='__main__':
 tag='005'
 change('h1.txt',tag+'.txt',[150,152,153,146,157])
 gen(open(tag+'.txt'))
 a=check(tag)
 if valid(a):submit(tag)
 else:print(a['unconnected_items'][:4])
