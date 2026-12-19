from pathlib import Path
s=Path('trial3.cpp').read_text()
s=s[:s.index("int main(")]+r'''
int main(int argc,char**argv){
 initgrid();
 ifstream f("se.raw");
 for(int n:order){
  Net&t=nets[n];paint(t,-1);
  for(auto&e:t.edges){
    string l;getline(f,l);stringstream a(l);int q,i,j,p;a>>q>>i>>j;
    if(q!=n)abort();
    e.path.clear();while(a>>p)e.path.push_back(p);
  }
  place(t);
 }
 for(int a:{624,989}){
 int n=766;
 Net&t=nets[n];paint(t,-1);
 vector<int> q{pads[a].p},vv;vis[q.front()].g=1;
 for(int b=0;b<q.size();b++){
   int p=q[b];
   auto [u,num]=occ[0][p+V];if(!u||u==n)vv.push_back(p+V);
   for(int d:dirs)if(!vis[p+d].g&&room(t.k,n,p+d))q.push_back(p+d),vis[p+d].g=1;
 }
 cerr<<a<<" reachable "<<q.size()<<" potential vias "<<vv.size()<<endl;
 vector<vector<int>> enemies(vv.size());vector<int> diff;
 for(int m:order)if(m!=766){
   diff.clear();for(int p:vv)diff.push_back(occ[0][p].used);
   paint(nets[m],-1);
   for(int i=0;i<vv.size();i++)if(diff[i]!=occ[0][vv[i]].used)enemies[i].push_back(m);
   paint(nets[m],1);
 }
 map<vector<int>,vector<int>> sets;
 for(int j=0;j<vv.size();j++)sets[enemies[j]].push_back(vv[j]);
 for(auto&[s,v]:sets)if(s.size()<=4){
   cerr<<xx(v.front())<<","<<yy(v.front())<<" ... "<<xx(v.back())<<","<<yy(v.back())<<" blocked by ";
   for(int m:s)cerr<<m<<" ";
   cerr<<endl;
 }
 for(int p:q)vis[p].g=0;
 paint(t,1);
 }
}
'''
Path('detect.cpp').write_text(s)
