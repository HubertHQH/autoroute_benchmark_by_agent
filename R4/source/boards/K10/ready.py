from pathlib import Path
s=Path('touch.py').read_text().replace('a=flat(a)','''branch(13,36.6,54.5,35.1,54.5,(35.85,53.75))
branch(11,44.8,44.3,45.4,44.9,(44.8,44.9))
a=flat(a)
a=[(*j[:5],1.05,j[6]) if j[:5]==(11,44.8,44.3,44.8,44.9) else j for j in a]''').replace("'best'","'release'")
Path('release.py').write_text(s)
