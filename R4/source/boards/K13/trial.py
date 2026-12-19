import sys,subprocess,shutil,time
key=sys.argv[1]
with open(key+'.log','w') as f:
 print(open('feedback/clock.json').read(),file=f,flush=True)
 subprocess.run(sys.argv[2:],stdout=f,stderr=f,check=True)
for ext in ('','.bin'):shutil.copyfile('routes.txt'+ext,'routes'+key+'.txt'+ext)
