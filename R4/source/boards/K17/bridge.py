import subprocess
from pathlib import Path
p=Path('fix12')
assert not p.exists()
with open('bridge.log','w') as f:
 for a,b in [(2,1),(3,2)]:
  subprocess.run(['plane.exe','pm','2','5',str(a),str(b),str(p)],stdout=f,check=True)
