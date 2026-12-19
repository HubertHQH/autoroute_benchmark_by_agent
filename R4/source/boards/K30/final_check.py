from pathlib import Path
import time,sys,subprocess,json
stop=time.monotonic()+69
while not Path('feedback/024.json').is_file() and time.monotonic()<stop:
 try:
  if json.load(open('feedback/clock.json'))['remaining']<22: break
 except (OSError,ValueError):pass
 time.sleep(1)
def run(cmd,log=None):
 if log:
  with open(log,'w') as f:
   subprocess.run([sys.executable,*cmd],stdout=f,stderr=subprocess.STDOUT,check=True)
 else:subprocess.run([sys.executable,*cmd],check=True)
run(['record.py'])
run(['audit.py'],'audit.log')
if Path('feedback/024.json').is_file():
 d=json.load(open('feedback/024.json')); print(d)
 if d['eligible']:run(['confirm.py','024','refined.r'],'check024.log')
 else:run(['verify.py','024'])
print(Path('audit.log').read_text().splitlines()[-1])
print(Path('feedback/clock.json').read_text())
