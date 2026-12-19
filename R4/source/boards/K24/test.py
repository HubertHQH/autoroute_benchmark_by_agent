import sys,subprocess
from write import write
from check import check
name=sys.argv[1]
o='r'+sys.argv[2]
subprocess.run(['finish.exe',name,o],check=True)
write(o+'.txt')
check(o)
subprocess.run(['python','validate.py',o]+sys.argv[3:],check=True)
