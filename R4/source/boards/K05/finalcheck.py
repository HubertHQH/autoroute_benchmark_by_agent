from local import *
import hashlib
b=Path('submit/009.kicad_pcb')
shutil.copyfile(b,'work.kicad_pcb')
shutil.copyfile(src.with_suffix('.kicad_pro'),'work.kicad_pro')
assert b.read_bytes()==Path('work.kicad_pcb').read_bytes()
with open('recheck.log','w') as f:
 q=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--format','json','--refill-zones','--all-track-errors','-o','recheck.json','work.kicad_pcb'],stdout=f,stderr=f,check=True)
def result(fn):
 j=json.loads(Path(fn).read_text(encoding='utf8'))
 return collections.Counter((v['type'],tuple(sorted(i['uuid'] for i in v['items'])))for v in j['violations'] if v['severity']=='error'),len(j['unconnected_items']),collections.Counter(v['type'] for v in j['violations'] if v['severity']=='warning')
i,ni,wi=result('initial.json')
d,nd,wd=result('recheck.json')
ext,ne,we=result('feedback/009.drc.json')
msg=f'009 SHA256 {hashlib.sha256(b.read_bytes()).hexdigest()}\nexit {q.returncode}, unconnected {ni} -> {nd}, errors {sum(i.values())} -> {sum(d.values())}, new {d-i}, warnings {wd}\n'
print(msg)
assert nd==ne==0 and i==ext==d and wi==wd==we
with open('audit.log','a')as f:f.write(msg)

