from pathlib import Path
s=Path('shorten.cpp').read_text().replace('loadpath("g0");bridge();','loadpath(argv[3]);test();ground();test();')
s=s.replace('it==0?95000:220000','it==0?145000:260000').replace('it==0?7:6','it==0?11:10')
s=s.replace('viaCost=rf(n)?3000:it==0?750:1000','viaCost=(rf(n)||(n>=11&&n<=32))?3000:it==0?950:1250')
Path('polish.cpp').write_text(s)
