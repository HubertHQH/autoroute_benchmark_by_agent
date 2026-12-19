from pathlib import Path
s=Path('bi7.h').read_text().replace('vip[at]*790+450','vip[at]*2300+1070').replace('vip[at]*810+300','vip[at]*2100+930').replace('>180)break','>1400)break').replace('0:19','0:28').replace('min(90,(x+y)*3)','min(360,(x+y)*5)')
Path('bitune.h').write_text(s)
s=Path('v7.cpp').read_text().replace('bi7.h','bitune.h').replace('pathsf','pathst')
Path('vtune.cpp').write_text(s)
s=Path('chain11.cpp').read_text().replace('v7.cpp','vtune.cpp')
Path('ctune.cpp').write_text(s)
lines=Path('restore.txt').read_text().splitlines()
fixed=Path('fixed4.txt').read_text().splitlines()
s=Path('mid9.txt').read_text().splitlines()[:len(fixed)]
Path('fpow.txt').write_text('\n'.join(s)+'\n')
patch=Path('eleventh.txt').read_text().splitlines()[len(Path('prepared.txt').read_text().splitlines()):]
Path('locks.txt').write_text('\n'.join(patch)+'\n')
print(len(patch))
