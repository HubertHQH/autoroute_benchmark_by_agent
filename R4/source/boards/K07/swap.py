from copper import *
def variant(i):
 v=read('p5.txt')
 changes=set()
 if i&1:changes.update([77,100])
 if i&2:changes.update([76,93,96,149,196,198,201,203])
 if i&4:changes.update([151,154,146,150,152,153])
 for o in v:
  if o.k in (2,3) and o.n in changes:o.k=5-o.k
 return v
if __name__=='__main__':
 widen_plane()
 for i in range(1,8):
  v=variant(i)
  gen([t.text() for t in v],zones)
  print(i)
  fill('plane'+str(i))
