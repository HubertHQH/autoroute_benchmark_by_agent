from pathlib import Path
s=Path('low.cpp').read_text().split('void wire')[0].replace('L=6','L=4').replace('d<.179','d<.183').replace('d<.14','d<.15')
Path('base.h').write_text(s)
