from pathlib import Path
import re,collections,shutil
f=next(Path('input').glob('*pcb'))
s=f.read_text(encoding='utf8')
print(collections.Counter(re.findall(r'\(keepout .*',s)),collections.Counter(re.findall(r'^  \((\w+)',s,re.M)))
print(collections.Counter(re.findall(r'\(clearance ([\d.]+)',s)))
print(collections.Counter(re.findall(r'\(pad [^ ]+ (\w+ \w+)',s)))
for z in s.split('\n  (zone ')[1:]:
 if '(vias not_allowed' in z or '(tracks not_allowed' in z:print(z[:420])
shutil.copyfile(f,'test.kicad_pcb')
shutil.copyfile(f.with_suffix('.kicad_pro'),'test.kicad_pro')
