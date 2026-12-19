import sys,subprocess
from supply import write,planes
from check import check
name=sys.argv[1]
o='r'+sys.argv[2]
subprocess.run(['finish.exe',name,o],check=True)
write(o+'.txt',planes())
check(o)
subprocess.run(['python','validate.py',o]+sys.argv[3:],check=True)
