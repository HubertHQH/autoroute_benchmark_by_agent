import subprocess,sys,time
start=time.time()
with open(sys.argv[1]+'.txt','w') as o:
 subprocess.run(['route.exe']+sys.argv[2:],check=True,stderr=o)
 print('elapsed',time.time()-start,file=o)
