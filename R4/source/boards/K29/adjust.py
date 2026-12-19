from pathlib import Path
s=Path('neg.cpp').read_text().replace('rewire(k,180000','rewire(k,(bad.size()<6?12000000:220000)').replace('rewire(k,1700000','rewire(k,7700000').replace('negotiate(70,"sol")','output("one");negotiate(45,"full")')
Path('finalize.cpp').write_text(s)
