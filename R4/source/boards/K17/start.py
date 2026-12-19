import sys,subprocess
exe,n,name,*extra=sys.argv[1:]
with open(name+'.log','w') as f:
 subprocess.run([exe+'.exe',n,name]+extra,stdout=f,stderr=subprocess.STDOUT,check=True)
