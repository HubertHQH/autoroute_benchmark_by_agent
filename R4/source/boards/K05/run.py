import subprocess,sys,time,shutil
from base import prep
t=time.time()
tag=sys.argv[1]
prep()
with open(tag+'.route.log','w') as f:subprocess.run(['./'+sys.argv[2]+'.exe']+sys.argv[3:],stderr=f,check=True)
print('time',time.time()-t)
shutil.copy('out','out'+tag)
subprocess.run(['python','base.py',tag])
subprocess.run(['python','report.py',tag])
