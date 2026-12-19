import subprocess,sys
with open(sys.argv[1]+'.log','w') as log:
 print(subprocess.run([sys.argv[2]+'.exe',sys.argv[1]]+sys.argv[3:],stdout=log,stderr=log))
