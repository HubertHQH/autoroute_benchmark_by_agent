from pathlib import Path
import build,sys,shutil,os
src=sys.argv[1];idx=sys.argv[2]
for ext in ('','.snap','.lost'):
 if Path(src+ext).is_file():shutil.copyfile(src+ext,'paths'+idx+ext)
build.output('paths'+idx)
p=Path('ButterStick.kicad_pcb')
assert p.stat().st_size>1601633 and len(Path('paths'+idx).read_text().splitlines())>4000
dst=Path('submit',idx+'.kicad_pcb')
assert not dst.exists()
shutil.copyfile(p,'staged')
os.rename('staged',dst)
print(idx,Path('feedback/clock.json').read_text())
