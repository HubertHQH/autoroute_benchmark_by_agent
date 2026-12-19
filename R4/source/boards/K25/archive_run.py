from pathlib import Path
import zipfile,re
# Restrict housekeeping to this run's direct outputs.
root=Path.cwd()
destination=root/'routing_history.zip'
def archive_name(p):
 if p.parent!=root or not p.is_file() or p.is_symlink():return None
 if p.name in {'verification.log','crosscheck.log','refill.log','refill.json','base.json','tun4d.json','tun4.state','tun4w','tun4','tun4c','glasgow.kicad_pro','nets.json','pads.json','poly.json','d2','widths','classes'}:return None
 if p.name in {'glasgow.kicad_prl','glasgow.kicad_pcb','filled.kicad_pcb'}:return 'copies'
 if p.suffix in {'.exe','.obj'} and p.with_suffix('.cpp').is_file():return 'build'
 if p.suffix in {'.bad','.state'}:return 'states'
 if p.suffix in {'.json','.log'}:return 'logs'
 if not p.suffix and re.fullmatch('adj[0-9]+|b[1-9]|chosen[23]?|clean[1-4]|cutb?[0-9]+|data|fail[2-4]|full1|good[1-7]|groups0?|match[123]|r[1-6]|routes|t1|target|tmp|tun[123][wc]?|wide[1-5]',p.name):return 'iterations'
 return None
if __name__=='__main__':
 files=[(p,cat+'/'+p.name)for p in root.iterdir() if (cat:=archive_name(p))]
 with zipfile.ZipFile(destination,'x',zipfile.ZIP_DEFLATED,compresslevel=2)as z:
  for p,name in files:z.write(p,name)
 with zipfile.ZipFile(destination)as z:
  assert z.testzip() is None
  for p,name in files:
   if p.parent==root and archive_name(p) and z.read(name)==p.read_bytes():p.unlink()
 print(len(files),'generated intermediates archived and verified')
