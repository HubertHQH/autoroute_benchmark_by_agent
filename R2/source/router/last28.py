from evolve import *
from trim import trim
subprocess.run(['cmd.exe','/c','last28.cmd'],check=True)
score,r=alt(28,'last62',.16,62,90,'last28')
if score<2:trim(r.parent,r.name)

