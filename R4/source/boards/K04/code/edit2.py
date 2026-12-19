from finish import *
def encode(x,y,z=0):
 assert (x-76327)%254==0 and (y-30480)%254==0
 return (x-76327)//254+(y-30480)//254*480+z*201600
def routepoints(points):
 seq=[]
 for p,q in zip(points,points[1:]):
  i,j=encode(*p),encode(*q)
  count=max(abs(q[0]-p[0]),abs(q[1]-p[1]))//254 or 1
  assert (j-i)%count==0
  seq.extend(range(i,j,(j-i)//count))
 seq.append(j)
 return seq
def replace(src,dst,changes):
 with open(dst+'.paths','w') as out:
  for row in open(src+'.paths'):
   i,n,a,b,l,*p=map(int,row.split())
   if i in changes:p=routepoints(changes[i])
   print(i,n,a,b,len(p),*p,file=out)
if __name__=='__main__':
 replace('m1','finger',{162:[(153035,95250),(154305,96520),(154305,98044),(152019,100330),(149987,100330),(145415,104902),(145415,105664),(143129,107950),(142367,107950),(137795,112522),(137795,118110),(131445,124460)]})
 subprocess.run(['.\\alt.exe','finger','got','1140','1091','1170'],check=True)

