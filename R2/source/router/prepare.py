from pathlib import Path
import shutil,hashlib,time,json,sys,datetime
root=Path(__file__).resolve().parent
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def now():return datetime.datetime.now().astimezone().isoformat()
def dump(p,obj):p.write_text(json.dumps(obj,ensure_ascii=False,indent=1),encoding='utf8')
def load(p):return json.loads(p.read_text(encoding='utf8-sig' if False else 'utf-8-sig'))
def board(d):p,=d.glob('*.kicad_pcb');return p
def copy(src,d):
 d.mkdir(parents=True,exist_ok=True)
 files={}
 for p in src.iterdir():
  if p.suffix.lower() in ('.kicad_pcb','.kicad_pro','.kicad_dru','.pro'):
   shutil.copyfile(p,d/p.name)
   files[p.name]=sha(p)
   assert sha(d/p.name)==files[p.name]
 return files
if __name__=='__main__':
 for p in sorted(root.parent.glob('K[0-9][0-9]_*')):
  t=time.perf_counter()
  d=root/p.name[:3]
  if (d/'info.json').exists():continue
  stamp=now()
  files=copy(p/'unrouted',d/'input')
  dump(d/'info.json',dict(project=p.name,start=stamp,files=files,copy_s=time.perf_counter()-t))
