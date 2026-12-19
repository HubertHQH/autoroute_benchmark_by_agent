import sys,os,shutil,json,collections
from pathlib import Path
i=sys.argv[1]
def err(path):
 return collections.Counter(v['type'] for v in json.load(open(path+'.json',encoding='utf8'))['violations'] if v['severity']=='error')
assert not err(sys.argv[2])-err('base')
f=Path('ButterStick.kicad_pcb')
dst=Path('submit',i+'.kicad_pcb')
assert not dst.exists()
shutil.copyfile('paths','paths'+i)
shutil.copyfile(f,'staged')
os.rename('staged',dst)
print(i,Path('feedback/clock.json').read_text())
