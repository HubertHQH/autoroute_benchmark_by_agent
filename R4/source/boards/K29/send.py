from pathlib import Path
import sys,os
s=Path('input/amiga2000.kicad_pcb').read_text(encoding='utf8').rstrip()[:-1]
f=Path(sys.argv[1]).read_text()
assert f.endswith('\n') and '(segment' in f
dest=Path('submit')/(sys.argv[2]+'.kicad_pcb')
assert not dest.exists() and len(sys.argv[2])==3
Path('assembled.tmp').write_text(s+f+')\n',encoding='utf8')
os.rename('assembled.tmp',dest)
print(dest,len(f))

