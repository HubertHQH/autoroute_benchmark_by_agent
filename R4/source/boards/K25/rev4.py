s=open('second.cpp').read().replace('S=W*H,L=4','S=W*H,L=5').replace('bool route','int maxl=4;bool route').replace('k<L;k++){\n int q=p%S','k<maxl;k++){\n int q=p%S')
s=s.replace('for(auto [d,n,a,b]:jobs)','vector<tuple<int,int,int,int>> fails;for(auto [d,n,a,b]:jobs)').replace('else cout<<n<<" "<<a<<" "<<b<<endl;', '''else fails.emplace_back(d,n,a,b);
}
maxl=5;
for(auto [d,n,a,b]:fails){
 if(b>=0&&(route(n,b,a,85000)||route(n,a,b,85000)))count++;
 else cout<<n<<" "<<a<<" "<<b<<endl;''').replace('dist(p,b)*17/10','dist(p,b)*(maxl==4?17:23)/10')
open('fourth.cpp','w').write(s)
