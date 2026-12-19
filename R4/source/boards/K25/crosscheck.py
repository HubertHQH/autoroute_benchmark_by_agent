from verify import *
with open('refill.log','w') as f:
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--severity-all','--refill-zones','--format','json','-o','refill.json','glasgow.kicad_pcb'],stdout=f,stderr=f,check=True)
subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\python.exe','fillcopy.py'],check=True)
sha=digest(Path('filled.kicad_pcb').read_bytes())
print('Filled SHA-256',sha)
print('Feedback field',get('feedback/018.json')['sha'])
def issues(d):
 return collections.Counter((v['type'],v['severity'],tuple(sorted(it['uuid'] for it in v['items']))) for v in d['violations'])
for p in ['feedback/018.drc.json','tun4d.json','refill.json']:
 d=get(p)
 print(p,len(d['unconnected_items']),len(d['violations']),issues(d)==issues(get('base.json')))
assert not get('refill.json')['unconnected_items'] and err(get('refill.json'))==err(get('base.json'))
