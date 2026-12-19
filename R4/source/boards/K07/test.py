import sys,time,subprocess,shutil,run,json,collections
tag=sys.argv[1]
def solve(tag,args):
 with open(tag+'.search','w') as f:
  t=time.time()
  subprocess.run(['.\\router.exe']+args,stdout=f,check=True)
  print(time.time()-t,file=f)
 shutil.copyfile('routes.txt',tag+'.txt')
 print(open(tag+'.search').read()[-210:])
 print(open('route.log').read()[:500])
def validate(tag,src):
 run.gen(open(src))
 a=run.check(tag)
 print('\n'.join(str([(j['description'],j['pos']) for j in i['items']]) for i in a['unconnected_items'][:5]))
if __name__=='__main__':
 solve(tag,sys.argv[2:])
 validate(tag,tag+'.txt')
