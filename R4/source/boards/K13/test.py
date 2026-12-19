import subprocess,sys,shutil,time
i=sys.argv[1]
with open(i+'.log','w') as f:
 print(open('feedback/clock.json').read(),file=f,flush=True)
 subprocess.run(sys.argv[2:],stdout=f,stderr=f,check=True)
for ext in ('','.bin'):shutil.copyfile('routes.txt'+ext,'routes'+i+'.txt'+ext)
subprocess.run([sys.executable,'build.py',i],check=True)
