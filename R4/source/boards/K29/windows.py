from pathlib import Path
s=Path('trans.cpp').read_text()
s=s.replace(' change(p,0);\n ++epoch;collect(p.front(),tree[ia]);collect(p.back(),tree[ib]);',''' bool entireA=branch(p.front()),entireB=branch(p.back());
 change(p,0);
 ++epoch;
 if(entireA)collect(p.front(),tree[ia]);else tree[ia]={p.front()};
 if(entireB)collect(p.back(),tree[ib]);else tree[ib]={p.back()};''')
s=s.replace('int tunecost,mt,shots,hits;',r'''int tunecost,mt,shots,hits;
bool clockNet(int k){
 switch(k){case 406:case 466:case 397:case 679:case 586:case 509:case 518:case 742:case 743:case 722:return true;}return false;
}
''')
s=s.replace('if(!a.vias&&a.bends<5)return false;','if(!a.vias)return false;')
s=s.replace('mode=2;weight=it%3==1?10:11;', 'mode=2;weight=10;').replace('viaCost=570','viaCost=840')
s=s.replace('if(nets[t].size()>32)','if(nets[t].size()>32||clockNet(t))')
s=s.replace('tunecost=it%3==0?105:it%3==1?63:165;mt=it%3==0?680:it%3==1?500:850;', 'tunecost=it%3==0?114:it%3==1?65:210;mt=it%3==0?900:it%3==1?640:1200;')
s=s.replace(' for(auto &p:arcs)if(attempt(k,p,it))break;',r''' bool done=false;
 for(auto &p:arcs){
 vector<int> v;
 for(int i=1;i<p.size();i++)if(abs(p[i]-p[i-1])==S)v.push_back(i);
 if(v.empty())continue;
 int pad=it%3==0?32:it%3==1?17:66;
 int size=int(p.size());
 vector<pair<int,int>> windows;
 for(int i=0;i<=v.size();i++){
 int start=i==0?0:max((i==1?0:v[i-2]),v[i-1]-1-pad);
 int end=i==v.size()?size-1:min((i+1==v.size()?size-1:v[i+1]-1),v[i]+pad);
 if(i==0&&i+1<v.size()&&end==v[i+1]-1)end=(v[i]+v[i+1])/2;
 if(start<end)windows.emplace_back(start,end);
 }
 sort(windows.begin(),windows.end());
 windows.erase(unique(windows.begin(),windows.end()),windows.end());
 shuffle(windows.begin(),windows.end(),rng);
 for(auto [a,b]:windows){
 vector<int> section(p.begin()+a,p.begin()+b+1);
 if(attempt(k,section,it)){done=true;break;}
 }
 if(done)break;
 }''')
s=s.replace('if(deltaV<=0&&deltaL<=100-230*deltaV&&deltaV*540+deltaB*24+deltaL<0)', 'if(deltaV<=0&&deltaL<=65-180*deltaV&&deltaV*520+deltaB*21+deltaL<0)')
Path('windows.cpp').write_text(s)

