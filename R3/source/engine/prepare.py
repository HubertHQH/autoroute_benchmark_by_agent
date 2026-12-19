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
