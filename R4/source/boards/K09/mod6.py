from pathlib import Path
p=Path('route.cpp');s=Path('a2.cpp').read_text()
s=s.replace('int main(){','''int main(){''')
a=s.index(' for(int n:{28,30,31,32,35,37,38,39,51')
b=s.index(' for(auto p:pads[1])',a)
c=s.index(' for(auto t:T){',b)
s=s[:a]+s[b:c].replace('int u=points','tw=.2286;int u=points')+''' tw=.16;
 vector<int> order;
 int k;while(cin>>k)order.push_back(k);
 for(int n:order)route(n);
'''+s[c:]
p.write_text(s)
