from evolve import *
from trim import trim
subprocess.run(['cmd.exe','/c','compile28.cmd'],check=True)
score,r=alt(28,'wide62',.16,62,90,'wide')
trim(r.parent,r.name)
