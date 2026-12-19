import subprocess,sys
with open(sys.argv[1]+'.log','w') as f:subprocess.run(sys.argv[2:],stdout=f,stderr=f,check=True)
