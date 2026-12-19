import sys,subprocess
name=sys.argv[1]
with open(name+'.fails','w') as file:subprocess.run(['r.exe']+sys.argv[2:],stdout=file,check=True)
from test import *
shutil.copy('tr',name+'.tr')
drc('tr',name)
