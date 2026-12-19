from verify import *
from pathlib import Path
import re, math
from board import base
def norm(r):
 return collections.Counter((v['type'],tuple(sorted((i['uuid'] for i in v['items'])))) for v in r['violations'] if v['severity']=='error')
local=json.loads(Path('wide4.json').read_text(encoding='utf8'))
assert norm(local)==norm(base_data:=json.loads(Path('baseline.json').read_text(encoding='utf8')))
assert not local['unconnected_items']
assert base.read_bytes()==f.read_bytes()
assert base.with_suffix('.kicad_pro').read_bytes()==next(Path('input').glob('*.kicad_pro')).read_bytes()
assert [z['type'] for z in local['violations'] if z['severity']=='warning'].count('track_dangling')==0
ext=json.loads(Path('feedback/008.drc.json').read_text(encoding='utf8'))
print('local baseline vs local final errors including involved object IDs match')
print('external final errors same object IDs:',norm(ext)==norm(local))
print('external unconnected',len(ext['unconnected_items']))
print('local board and project match the submitted board and the input project')
print('warnings match by type',collections.Counter(v['type'] for v in local['violations'] if v['severity']=='warning')==collections.Counter(v['type'] for v in base_data['violations'] if v['severity']=='warning'))
