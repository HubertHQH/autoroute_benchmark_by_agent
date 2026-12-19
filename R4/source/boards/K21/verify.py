"""Recreate the submitted PCB text in memory and check the submitted bytes against our route files."""
from pathlib import Path
from collections import Counter
import hashlib,json,datetime,io,contextlib
import emit,write
artifacts=['r1','r2','r40','a35','e11','i2','k','wide1','clean2','clean3']
table=[]
for i,name in enumerate(artifacts,1):
 number=f'{i:03}'
 board=Path(f'submit/{number}.kicad_pcb')
 verdict=Path(f'feedback/{number}.json')
 if not board.exists():continue
 with contextlib.redirect_stdout(io.StringIO()):
  s=(emit if i<4 else write).board(name+'.txt')
 assert board.read_text(encoding='utf8')==s
 digest=hashlib.sha256(board.read_bytes()).hexdigest()
 row={'id':number,'routes':name,'file_sha256':digest}
 if verdict.exists():
  v=json.loads(verdict.read_bytes())
  assert board.read_bytes()==s.replace('\n','\r\n').encode('utf8')
  row['external_sha']=v.get('sha')
  for key in ['eligible','elapsed','missing','done','critical_done','loose','rank','errors','new_errors','warnings','reasons','drc_s','seconds']:
   if key in v:row[key]=v[key]
 print(number,name,row.get('elapsed'),row.get('rank'),row.get('reasons'))
 table.append(row)
print('best verified candidates')
for t in [300,900,1800,3600]:
 best=min((r for r in table if r.get('eligible') and r['elapsed']<=t),key=lambda r:r['rank'])
 print(t,best['id'],best['rank'])
Path('verification.json').write_text(json.dumps(table,indent=2,ensure_ascii=False),encoding='utf8')
