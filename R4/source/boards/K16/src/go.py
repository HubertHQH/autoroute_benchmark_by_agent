import subprocess,sys
with open(sys.argv[2]+'.run','w') as f:
 subprocess.run(sys.argv[3:]+[sys.argv[1],sys.argv[2]],stdout=f,stderr=f,check=True)
