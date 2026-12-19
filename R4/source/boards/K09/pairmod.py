from pathlib import Path
p=Path('improve.cpp');s=p.read_text()
a=s.index('  double old=score(n);')
b=s.index('  else T.swap(bak);',a)
s=s[:a]+'''  int m=n/100,i=start/10;
  n%=100;start%=10;
  double old=score(n)+score(m);
  auto bak=T;
  T.clear();
  for(auto t:bak)if(t.n!=n&&t.n!=m)T.push_back(t);
  for(auto t:fixedT)if(t.n==n||t.n==m)T.push_back(t);
  init();
  bool good=route(n,start);
  prune(n);
  if(good&&m>0){
    good=route(m,i);
    prune(m);
  }
  double ns=score(n)+score(m);
  if(good&&ns<old-.01)cerr<<"improved "<<n<<","<<m<<" "<<old<<" -> "<<ns<<endl;
'''+s[b:]
p.write_text(s)
