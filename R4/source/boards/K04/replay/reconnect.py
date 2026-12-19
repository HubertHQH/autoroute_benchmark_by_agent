from editroutes import *
def reconnect(src,dst,links):
 with open(dst+'.paths','w') as f:
  for row in open(src+'.paths'):
   i,n,a,b,l,*p=map(int,row.split())
   if i in links:a,b=links[i]
   print(i,n,a,b,l,*p,file=f)
def attempt(src,dst,links,order):
 reconnect(src,'tmpA',links)
 proc=subprocess.run(['.\\alt.exe','tmpA',dst,*map(str,order)],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
 print(dst,proc.stdout.decode().strip().replace('\n',' '))
if __name__=='__main__':
 for j in [214,227,233,252,281,291]:
  attempt('sm0','vv'+str(j),{125:(j,219)},[125])
