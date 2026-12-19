from plan import *
def run():
 tasks('feedback/003.drc','thirdOKrt')
 routes=json.load(open('early.json'))+json.load(open('base.json'))[len(json.load(open('thirdOKrt.json'))):]
 # VDC feed and J9
 ts=[]
 for row in open('jobs'):
  i,n,x,y,l,u,v,o,w,g=row.split()
  if int(i)>=10000:
   ts.append((int(i),int(n),float(x),float(y),int(l),float(u),float(v),int(o)))
 for i,n,x,y,l,u,v,o in todo('first')+[t for t in todo('second') if t[1]>596 or t[1]==596 and t[2]==121.146]:
  if n==1 and (y>200 or v>200):continue
  if n==38 and hypot(u-x,v-y)>4:continue
  ts.append((i if n<596 or n==596 and x!=121.146 else i+500,n,x,y,l,u,v,o))
 order(ts)
 makegeo(routes)
 json.dump(routes,open('base.json','w'))
if __name__=='__main__':run()
