from pathlib import Path
p=Path('polish.h');p.write_text(p.read_text().rstrip()[:-1]+'return 0;\n}\n')
