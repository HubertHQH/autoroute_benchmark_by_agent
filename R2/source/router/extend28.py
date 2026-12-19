from evolve import *
from trim import trim
subprocess.run(['cmd.exe','/c','finish28.cmd'],check=True)
score,r=alt(28,'extend62',.16,62,90,'finish28')
trim(r.parent,r.name)

