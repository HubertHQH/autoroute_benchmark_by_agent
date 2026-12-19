from pathlib import Path
import re
for directory in ('src','logs','runs','build'):
 Path(directory).mkdir(exist_ok=True)
for f in list(Path('.').iterdir()):
 if not f.is_file() or f.name in {'audit.py','recheck.py','base.json','audit.log','finalroute','finalroute.plane','finalroute.json','organize.py'}:continue
 if f.suffix in ('.py','.h','.cpp','.bat'):target='src'
 elif f.suffix in ('.log','.run','.json'):target='logs'
 elif f.suffix in ('.obj','.exe'):target='build'
 elif f.name in ['hackrf-one.kicad_prl','hackrf-one.kicad_pro','usb','planes','clusters','pads','blocks.txt','paths.txt','unchanged','rfpatch','merged','pre','tuned0'] or re.fullmatch(r'([nbcdevgxhp][0-9]+|mh1x|mh1|mg|wg|mx3|mp1|mrf|lean|var|tuned|h1x|g0b|cfix|ebr|r0)(\.paths|\.plane)?',f.name):target='runs'
 else:print(f);continue
 goal=Path(target)/f.name
 assert not goal.exists()
 f.rename(goal)
