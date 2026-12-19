from pathlib import Path
import json,subprocess,shutil,hashlib,collections,time
p=Path('local_check');p.mkdir(exist_ok=True)
for x in Path('input').glob('*'):
 if x.suffix=='.kicad_pcb':board=p/x.name
 else:shutil.copyfile(x,p/x.name)
submitted=Path('submit/019.kicad_pcb')
shutil.copyfile(submitted,board)
assert submitted.read_bytes()==board.read_bytes()
t=time.perf_counter()
with (p/'cli.log').open('w') as log:
 r=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--all-track-errors','--format','json','--output',str(p/'019.json'),str(board)],stdout=log,stderr=log)
assert board.read_bytes()==submitted.read_bytes()
rep=json.loads((p/'019.json').read_text(encoding='utf8'))
res=dict(time=time.perf_counter()-t,exit_code=r.returncode,sha256=hashlib.sha256(board.read_bytes()).hexdigest(),violations=collections.Counter(v['type'] for v in rep['violations']),unconnected=len(rep['unconnected_items']))
print(res)
(p/'check.log').write_text(str(res))
assert r.returncode==0 and not rep['unconnected_items'] and all(v['severity']=='warning' and v['type']=='lib_footprint_issues' for v in rep['violations'])
