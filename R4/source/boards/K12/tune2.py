from pathlib import Path
s=Path('tune.cpp').read_text()
s=s.replace('for(int i:{2,4,6})tune(241+i,240+i,gpdi(i));','''tune(242,242,1.20);
 tune(243,243,gpdi(2));
 tune(245,245,gpdi(4));
 tune(247,246,gpdi(6));''')
s=s.replace('j=.35; j+4*r+f+.35<m; j+=.1','j=.23; j+4*r+f+.22<m; j+=.045').replace('q.l.d(l)<.319','q.l.d(l)<.237').replace('r<.175','r<.145').replace('1.,.7,.5,.4,.3,.2','1.,.7,.5,.4,.3,.25,.215,.20,.18').replace('.9,.7,.55,.44','.9,.7,.55,.44,.38,.32')
Path('tune2.cpp').write_text(s)
