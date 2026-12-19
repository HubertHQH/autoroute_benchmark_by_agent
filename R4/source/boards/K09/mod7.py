from pathlib import Path
s=Path('a3.cpp').read_text()
s=s.replace('double tw=.16;', 'double tw=.16,rf_gap=.32;int lambda=135,viaCost=500,layerCost=3,bend=26;').replace('27?.38:', '27?rf_gap:').replace('g+650','g+viaCost').replace('?0:625','?0:viaCost').replace('h*13/10','h*lambda/100').replace('cost+=28;','cost+=bend;').replace('l==2?3:0','l==2?layerCost:0')
s=s.replace('int main(){','int main(){')
s=s.replace('tw=.16;init();','''cin>>lambda>>viaCost>>rf_gap>>layerCost>>bend;
 tw=.16;init();''')
a=s.index(' for(auto p:pads[1])')
b=s.index(' tw=.16;\n vector<int> order;',a)
c=s.index(' for(auto t:T){',b)
s=s[:a]+''' int z;while(cin>>z){
  if(z>=27){route(z);continue;}
  tw=.2032;init();
 '''+s[a:b].replace('if(p.ref[0]', 'if(z==0?(p.ref=="C19.2"):(p.ref!="C19.2"&&(p.ref[0]').replace("=='D'){","=='D'))){").replace('tw=.2286;','')+''' tw=.16;init();}
'''+s[c:]
Path('route.cpp').write_text(s)
p=Path('test.py')
s=p.read_text().replace('std=[28','std=[0,28').replace('33,27,34]','33,27,34,1]').replace('order=std,extra=[],','order=std,extra=[135,520,.32,3,26],').replace('print(*order,*extra','print(*extra,*order')
p.write_text(s)
