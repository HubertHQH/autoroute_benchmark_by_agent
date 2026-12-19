import sys,struct,collections
names={int(x.split()[0]):x.strip().split(' ',1)[-1] for x in open('nets')}
def load(f):
 s=open(f+'.bin','rb').read(); i=0
 nets={}
 for _ in range(623):
  n,miss,c=struct.unpack_from('iii',s,i);i+=12
  paths=[]
  for z in range(c):
   m,=struct.unpack_from('i',s,i);i+=4
   paths.append(struct.unpack_from(str(m)+'i',s,i));i+=m*4
  nets[n]=(miss,paths)
 return nets
def point(k):
 return (round(29+.1*(k%1024),1),round(29+.1*((k>>10)%1024),1),k>>20)
if __name__=='__main__':
 for fn in sys.argv[1:]:
  data=load(fn); print(fn)
  m=[(n,v[0]) for n,v in data.items() if v[0]]
  print(len(m),sum(i for n,i in m),m[:32],collections.Counter(names[n].split('/')[2] if '/' in names[n] else names[n][:5] for n,i in m))
  print(collections.Counter(k>>20 for n,(miss,p) in data.items() for path in p for k in path))
