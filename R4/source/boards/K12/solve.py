import subprocess,sys
with open(sys.argv[3]+'.run','w') as file:subprocess.run(sys.argv[1:],stdout=file,stderr=file,check=True)
