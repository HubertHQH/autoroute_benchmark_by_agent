import subprocess,sys,time
from pathlib import Path
exe,tag,*args=sys.argv[1:]
with open(tag+'.log','w') as log:
 log.write(str(sys.argv)+'\n'+Path('feedback/clock.json').read_text()+'\n');log.flush()
 rt=subprocess.run([exe+'.exe',tag]+args,stdout=log,stderr=log)
 log.write(str(rt.returncode)+'\n'+Path('feedback/clock.json').read_text())
 print(rt.returncode)
