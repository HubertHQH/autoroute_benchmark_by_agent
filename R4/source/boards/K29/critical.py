from pathlib import Path
s=Path('windows.cpp').read_text().split('void trans(int iters')[0]
s=s.replace('if(a.vias<b.vias||b.value()>=a.value()','if(a.vias<=b.vias||b.len>a.len*1.12+80')
s=s.replace('if(bad.size()>5)','if(bad.size()>9)')
s=s.replace('if(deltaV<=0&&deltaL<=65-180*deltaV&&deltaV*520+deltaB*21+deltaL<0)', '''if(deltaV<=0&&deltaL<=220-130*deltaV&&deltaV*520+deltaB*20+deltaL<(clockNet(k)?420:160)*(a.vias-b.vias))''')
s=s.replace(' hits++;return true;',r''' fprintf(stderr,"net %d: %d to %d, total delta %d, %.2f mm\n",k,a.vias,b.vias,deltaV,deltaL*H/10);hits++;return true;''')
s+=r'''
int main(int argc,char**argv){
 init();load(argv[1]);setup();prepare();
 for(int k:active)identify(k,k);
 for(int it=0;it<9;it++){
 tunecost=vector<int>{43,100,170,39,78,155,205,320,61}[it];
 mt=vector<int>{610,870,1500,450,640,960,1360,1880,1200}[it];
 for(int k:{406,397,679,586,466,742,743,722,400,50,49,15,458,452,457,242}){
 setgraph(k);if(!graphok(k))continue;
 Paths arcs=paths();
 occNet(k,-1);
 for(auto &p:arcs){
 vector<int> v;
 for(int i=1;i<p.size();i++)if(abs(p[i]-p[i-1])==S)v.push_back(i);
 if(v.empty())continue;
 if(attempt(k,p,it))break;
 if(v.size()<2)continue;
 bool done=false;
 for(int i=0;i+1<v.size();i++){
 int start=max(i>0?v[i-1]:0,v[i]-12-it*2);
 int end=min(i+2<v.size()?v[i+2]-1:int(p.size()-1),v[i+1]+12+it*2);
 vector<int> q(p.begin()+start,p.begin()+end+1);
 if(q.size()==p.size())continue;
 if(attempt(k,q,it)){done=true;break;}
 }
 if(done)break;
 }
 occNet(k,1);
 }
 report(it,hits);
 }
 for(int k:active){occNet(k,-1);assert(!checkhard(k));occNet(k,1);}
 save("crit.dat");output("crit");return 0;
}
'''
Path('critical.cpp').write_text(s)

