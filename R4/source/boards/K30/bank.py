from pathlib import Path
s=Path('pair.cpp').read_text()
body=""" if(n==2){
 vector<pair<double,int>> row;
 for(int i:bynet[n]){
 auto&a=A[E[i].a];
 if(refkind[E[i].a]==1&&a.x>116)row.emplace_back(a.y,i);
 }
 sort(row.begin(),row.end());
 for(int i=0;i<row.size();i++){
 for(int k=4;k>=3;k--){
 if(i+k>row.size()||row[i+k-1].first-row[i].first>2.56*(k-1))continue;
 vector<map<int,Site>>v(k);
 for(int j=0;j<k;j++)reservevia(E[row[i+j].second],-1);
 for(int j=0;j<k;j++)v[j]=sites(E[row[i+j].second],235);
 int best=999999,r=0;
 for(auto&[p,u]:v[0]){
 int cost=0,mx=0;bool ok=true;
 for(auto&z:v){
 if(!z.count(p)){ok=false;break;}
 cost+=z[p].cost;mx=max(mx,z[p].cost);
 }
 cost+=mx*2;
 if(ok&&cost<best)r=p,best=cost;
 }
 for(int j=0;j<k;j++){
 int idx=row[i+j].second;
 if(r){E[idx].P=v[j][r].path;keep[idx]=1;}
 reservevia(E[idx],1);
 }
 if(r){i+=k-1;break;}
 }
 }
 }
"""
s=s.replace(' sort(dist.begin()',body+' sort(dist.begin()')
s=s.replace(' for(int i:order)if(keep[i]){for(int r:vv){(void)r;}}','')
Path('bank.cpp').write_text(s)
s=Path('cand3.py').read_text().replace('pair.exe','bank.exe')
Path('cand4.py').write_text(s)
