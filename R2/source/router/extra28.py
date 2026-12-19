from evolve import *
from trim import trim
subprocess.run(['cmd.exe','/c','extra28.cmd'],check=True)
score,r=alt(28,'extra62',.16,62,90,'extra28')
if score==0:trim(r.parent,r.name)

