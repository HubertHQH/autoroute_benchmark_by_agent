from pathlib import Path
s=Path('engine.h').read_text().replace('if(j!=i&&(!a.lt||Z(j)!=2))push(j,ng);','if(j!=i&&(!a.lt||Z(j)!=2)&&legal(block[j],n)&&(!hard||!dyn[j]))push(j,ng);')
Path('engine.h').write_text(s)
lines=Path('routesD.txt').read_text().splitlines()
for i,t in enumerate(lines):
 if t.startswith('166 0 107.55 95.2 ') or t.startswith('166 0 108.2 95.85 '):lines[i]=t[:-3]+'0.4'
Path('routes.txt').write_text('\n'.join(lines)+'\n')
Path('routes013.txt').write_text(Path('routes.txt').read_text())
