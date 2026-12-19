import subprocess,sys,shutil,time
i=sys.argv[1]
with open(i+'.log','w') as f:
 print(open('feedback/clock.json').read(),file=f,flush=True)
 subprocess.run(['route.exe']+sys.argv[2:],stdout=f,stderr=f,check=True)
shutil.copyfile('routes.txt','routes'+i+'.txt')
subprocess.run([sys.executable,'build.py',i],check=True)
