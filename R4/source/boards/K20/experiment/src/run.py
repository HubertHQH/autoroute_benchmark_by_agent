import subprocess,sys
with open(sys.argv[2]+'.log','w') as f:subprocess.run(sys.argv[1:],stdout=f,stderr=f,check=True)
