from pathlib import Path
import zipfile
root=Path.cwd()
files=[p for p in root.iterdir() if p.is_file()]
dest=root/'experiment'
for folder in ('src','logs','data'):(dest/folder).mkdir(parents=True,exist_ok=True)
inter=[]
for p in files:
 assert p.resolve().parent==root and not p.is_symlink()
 if p.suffix in {'.bat','.py','.cpp','.h'} or p.name=='part':group='src'
 elif p.suffix in {'.log','.out','.trace','.json','.bad'}:group='logs'
 elif p.name in ['merged.txt','edge','pad','mask','grouplist','fineA.paths','fineAw1.txt','fitA.paths','fitAgfit.txt']:group='data'
 else:
  if p.suffix in {'.exe','.obj','.txt','.paths','.kicad_pcb','.kicad_pro','.kicad_prl'} or p.name in ('res','res1','res2','poss'):inter.append(p)
  else:print('kept',p.name)
  continue
 target=dest/group/p.name
 assert not target.exists()
 p.rename(target)
z=dest/'iterations.zip'
with zipfile.ZipFile(z,'x',compression=zipfile.ZIP_DEFLATED,compresslevel=2) as f:
 for p in inter:f.write(p,p.name)
with zipfile.ZipFile(z) as f:
 assert f.testzip() is None
 for p in inter:
  assert p.resolve().parent==root and f.read(p.name)==p.read_bytes()
  p.unlink()
print('Packed',len(inter),'intermediate files, including own binaries and test board copies')
