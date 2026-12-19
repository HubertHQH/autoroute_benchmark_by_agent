s=open("secondb.cpp").read()
s=s.replace('if(r<=8)','if(r<8)').replace('a<.14&&!(circ&&r<.251&&a+r<.06)?-1:n','(mask==3&&a<.35)?-1:n')
s=s[:s.index(' vector<tuple')] + '''
 for(int i=0;i<A.size();i++){
  Pad a=A[i]; if(a.m==3||nets[a.n].size()<=1)continue;
  auto v=search(a,Pad{},2500);
  vector<int> q{a.p+(a.m==2?5*S:0)};
  if(block[q[0]]&&block[q[0]]!=a.n)cerr<<"start "<<i<<" "<<a.n<<" "<<a.x<<" "<<a.y<<endl;
  d[q[0]]=1;int count=0;
  for(int j=0;j<q.size()&&j<2000;j++){
    int u=q[j]; if(!via[u%S]||via[u%S]==a.n)count++;
    for(int k:mv)if(!d[u+k]&&(!block[u+k]||block[u+k]==a.n)){q.push_back(u+k);d[u+k]=1;}
  }
  for(int p:q)d[p]=0;
  if(!count)cerr<<"stuck "<<i<<" "<<a.n<<" "<<a.x<<" "<<a.y<<" "<<q.size()<<endl;
 }
}
'''
open('possible.cpp','w').write(s.replace('"res2"','"poss"'))
