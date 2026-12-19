from pathlib import Path
p=Path('audit.py')
s=p.read_text().replace("'hash_ok'","'file_sha256'").replace("same=sha==r['sha'];","").replace('assert prefix and same','assert prefix').replace('],same,prefix','],sha,prefix')
s=s.replace('   assert prefix\n','''   assert prefix
   lens=0; nv=0
   for line in open('paths'+p.stem):
    n,i,j,z,*w=map(int,line.split());lens+=dist(i,j);nv+=z<0
   assert nv==r['rank'][-3] and abs(lens-r['rank'][-2])<.001,(p,nv,lens)
''')
p.write_text(s)
