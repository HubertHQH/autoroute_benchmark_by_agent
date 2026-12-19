from pathlib import Path
s=Path('neg2.cpp').read_text()
s=s.replace('if(a>178.08', '''if((abs(b-112.77)<.34&&min(abs(a-146.36),abs(a-159.06))<.97)||(abs(a-84.13)<.34&&abs(b-126.74)<.97))tr[u]=-1;
 if((abs(b-112.77)<.52&&min(abs(a-146.36),abs(a-159.06))<1.16)||(abs(a-84.13)<.52&&abs(b-126.74)<1.16))via[u]=-1;
 if(a>178.08''')
s=s.replace('4000:110000','4000:(iter>4?750000:145000)').replace('14*max(dx,dy)+6*min(dx,dy)','(iter>3?16:14)*max(dx,dy)+6*min(dx,dy)')
s=s.replace('for(int j:bynet[t.n])apply(T[j],-1);','for(int j:bynet[t.n])if(find(removed.begin(),removed.end(),j)==removed.end())apply(T[j],-1);').replace('for(int j:bynet[t.n])apply(T[j],1);','for(int j:bynet[t.n])if(find(removed.begin(),removed.end(),j)==removed.end())apply(T[j],1);')
Path('neg3.cpp').write_text(s)
