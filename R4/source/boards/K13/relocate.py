from pathlib import Path
p=Path('swap.cpp')
s=p.read_text().replace('#define main improveMain','').replace('mt19937 rng(419);','mt19937 rng(812);').replace('int vc=pass%3==0?3750:pass%3==1?5200:2200;','int vc=pass%3==0?2950:pass%3==1?6200:4300;').replace('int pen=pass%3==0?55:pass%3==1?100:28;','int pen=pass%3==0?80:pass%3==1?58:143;').replace('pass%3==0?117:pass%3==1?138:115','pass%3==0?110:pass%3==1?132:120').replace('int k=pass%3?0:e.k;','int k=0;').replace('viaLocal(j,it);improve(j,it,lim/2);','viaLocal(j,it);improve(j,it+1,lim/2);')
Path('swap2.cpp').write_text(s)
