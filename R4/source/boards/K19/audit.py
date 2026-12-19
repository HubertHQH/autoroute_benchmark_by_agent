from pathlib import Path
from collections import Counter
import json,hashlib,shutil,subprocess
source=Path('input/video.kicad_pcb')
board=source.read_text(encoding='utf8').rstrip()[:-1]
shutil.copyfile(source,'video.kicad_pcb')
with open('baseline.log','w') as lf:
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o','baseline.json','video.kicad_pcb'],stdout=lf,stderr=lf,check=True)
def metrics(path):
 d=json.loads(Path(path).read_text('utf8'))
 return len(d['unconnected_items']), Counter((v['type'],v['severity']) for v in d['violations'])
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
print('input SHA-256',sha(source),'project',sha(Path('input/video.kicad_pro')))
print('input',metrics('baseline.json'))
print('ID elapsed_s eligible missing connected critical loose vias mm bends warnings raw_sha_equals_feedback_field input_prefix_matched')
for f in sorted(Path('submit').glob('*.kicad_pcb')):
 d=json.loads(Path(f'feedback/{f.stem}.json').read_text())
 print(f.stem,round(d['elapsed'],2),d['eligible'],d['missing'],d['done'],d['critical_done'],d['loose'],*d['rank'][-3:],d['warnings'],sha(f)==d['sha'],f.read_text('utf8').startswith(board))
print('final',metrics('feedback/010.drc.json'),sha(f))
print('track widths including vias, um',Counter(int(l.split()[6]) for l in open('c10')))


target=Path('submit/010.kicad_pcb')
subprocess.run(['python','board.py','c10'],check=True)
assert Path('video.kicad_pcb').read_bytes()==target.read_bytes()
print('010 byte for byte reconstruction from c10: PASS')
with open('retest.log','w') as lf:
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o','retest.json','video.kicad_pcb'],stdout=lf,stderr=lf,check=True)
print('local retest of exact copy',metrics('retest.json'))
assert metrics('retest.json')==metrics('feedback/010.drc.json')
