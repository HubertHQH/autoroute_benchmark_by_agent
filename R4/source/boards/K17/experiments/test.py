import subprocess,sys
path=sys.argv[1]
with open(path+'.log','w') as f:
 subprocess.run(['cmd','/c','make.cmd',sys.argv[2],path]+sys.argv[3:],stdout=f,stderr=subprocess.STDOUT,check=True)
