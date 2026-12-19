import json,subprocess,time,sys,collections,hashlib,shutil,os
from pathlib import Path
from metrics import analyze
cli=r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe'
pcb=next(Path('input').glob('*.kicad_pcb'))
def run(src,tag):
 f=Path(pcb.name)
 assert not f.exists()
 start=time.perf_counter()
 shutil.copyfile(src,f)
 try:
  with open('test_'+tag+'.log','w') as out:
   rc=subprocess.run([cli,'pcb','drc','--format','json','--all-track-errors','--refill-zones','-o','test_'+tag+'.json',str(f)],stdout=out,stderr=subprocess.STDOUT)
  print(tag,'returncode',rc.returncode,round(time.perf_counter()-start,2),'s',flush=True)
  rc.check_returncode()
  d=json.loads(Path('test_'+tag+'.json').read_text(encoding='utf8'))
  counts=collections.Counter((v['severity'],v['type']) for v in d['violations'])
  print(tag,counts,'missing',len(d['unconnected_items']),flush=True)
  return d
 finally:
  f.unlink()
def expected(d):
 return collections.Counter((v['type'],tuple(sorted(it['uuid'] for it in v['items']))) for v in d['violations'] if v['severity']=='error')
def best():
 answers=[json.loads(f.read_text()) for f in Path('feedback').glob('???.json')]
 answers.sort(key=lambda a:a['elapsed'])
 return answers,min((a for a in answers if a['eligible']),key=lambda a:a['rank'])
if __name__=='__main__':
 sys.stdout=open('verify_final.log','w',encoding='utf8')
 answers,r=best()
 print('best',r)
 tag=r['candidate'];dest=Path('submit')/(tag+'.kicad_pcb')
 raw=pcb.read_bytes();data=dest.read_bytes()
 print('input sha256',hashlib.sha256(raw).hexdigest())
 print('final sha256',hashlib.sha256(data).hexdigest())
 print('feedback sha field, unspecified scope',r['sha'])
 i=raw.rindex(b'(embedded_fonts')
 assert data.startswith(raw[:i]) and data.endswith(raw[i:])
 print('Original retained byte for byte. Copper insert',len(data)-len(raw))
 assert pcb.with_suffix('.kicad_pro').read_bytes()==Path(pcb.name).with_suffix('.kicad_pro').read_bytes()
 a=run(pcb,'input')
 b=run(dest,tag)
 print('new error objects',expected(b)-expected(a))
 assert not expected(b)-expected(a)
 assert not b['unconnected_items']
 print('PASS')
