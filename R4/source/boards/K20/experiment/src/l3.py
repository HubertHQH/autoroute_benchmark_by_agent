s=open('lead2.cpp').read().replace('139.274,58.102','139.355,57.94')
s=s.replace('lead(1264,138.788,59.074);','''int m=1264;Path p;
 auto line=[&](int n,int dx,int dy){for(int j=0;j<n;j++)p.push_back(p.back()+dx+W*dy);};
 auto finish=[&](){int n=T[m].n;for(int u:p)if(!valid(u,n))cerr<<" invalid "<<m<<" "<<X(u)<<" "<<Y(u)<<" "<<block[u]<<endl;
 if(via[p.back()]&&via[p.back()]!=n)cerr<<"via invalid"<<endl;p.push_back(p.back()+S);freeze(p,n);show(p);p.clear();};
 p={A[T[m].i].p};line(2,1,1);line(17,1,0);line(1,1,1);finish();
 ''').replace('lead(1182,139.436,59.074);','''m=1182;p={A[T[m].i].p};line(6,1,1);line(15,1,0);line(5,1,1);line(2,1,0);finish();''')
open('l3.cpp','w').write(s)
