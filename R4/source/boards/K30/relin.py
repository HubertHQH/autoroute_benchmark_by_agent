from pathlib import Path
s=Path('relief.cpp').read_text()
s=s.replace('if(who[q]&&who[q]!=k+1)break;', 'if(who[q]>0&&E[who[q]-1].power())break;')
s=s.replace('if(trials>=110)','if(trials>=120)').replace('f.size()>=7','f.size()>=10')
a=s.index(' mark(e,-1);removeOthers')
b=s.index(' if(ok){\n printf("gain',a)
s=s[:a]+""" vector<int> victim;
 for(int p:reserve.P){
 for(int d:st)T[p+d].hist=1;
 for(int d:sv)V[p%S+d].hist=1;
 }
 for(int t=0;t<E.size();t++)if(E[t].n!=n){
 auto&u=E[t];bool hit=false;int old=-1;
 for(int p:u.P){
 if(p>=0&&T[p].hist){hit=true;break;}
 if((p<0||(old>=0&&old/S!=p/S))&&V[old%S].hist){hit=true;break;}
 old=p;
 }
 if(hit)victim.push_back(t);
 }
 for(int p:reserve.P){
 for(int d:st)T[p+d].hist=0;
 for(int d:sv)V[p%S+d].hist=0;
 }
 if(victim.empty()||victim.size()>4)continue;
 vector<vector<int>>backup;bool ok=true;int spent=0,vdelta=0;
 mark(reserve,1);
 for(int j:victim){
 auto&u=E[j];mark(u,-1);removeOthers(j,1);
 backup.push_back(u.P);
 int old=value(u),ov=viasIn(u);room=allowance-spent;soft=0;
 if(u.power())ok=search(u,400,10);
 else ok=smooth(u,180000,0,10);
 spent+=value(u)-old;vdelta+=viasIn(u)-ov;
 if(vdelta>(allowance>850)||int(u.P.size())>int(backup.back().size())+40)ok=false;
 removeOthers(j,-1);mark(u,1);
 if(!ok)break;
 }
 mark(reserve,-1);
 int diff=0;
 if(ok){
 int newarea=calc(n);diff=(newarea-base)/225;
 if(diff<minarea)ok=false;
 }
 if(!ok){
 for(int j=0;j<backup.size();j++){
 auto&u=E[victim[j]];mark(u,-1);u.P.swap(backup[j]);mark(u,1);
 }
 }
""" +s[b:]
Path('relmore.cpp').write_text(s)
