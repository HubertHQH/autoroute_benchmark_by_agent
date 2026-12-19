from pathlib import Path
from collections import Counter
before=Counter(Path('fixed4.txt').read_text().splitlines())
previous=Counter(Path('mid9.txt').read_text().splitlines()[:sum(before.values())])
assert len(before-previous)==len(previous-before)==3
lines=Path('submit11.txt').read_text().splitlines()
for l in (before-previous).elements():lines.remove(l)
lines.extend((previous-before).elements())
Path('restore.txt').write_text('\n'.join(lines)+'\n')
