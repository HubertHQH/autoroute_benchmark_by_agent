s=open('force.cpp').read()
s=s.replace('139.274,58.102','139.193,58.021')
s=s.replace('force(1264,lead(1264,138.788,59.074));\n force(1276,lead(1276,139.436,59.074));','''
 int m=1264;Path p;
 auto line=[&](int n,int dx,int dy){for(int j=0;j<n;j++)p.push_back(p.back()+dx+W*dy);};
 auto finish=[&](){int n=T[m].n;for(int u:p)if(!valid(u,n))cerr<<" invalid "<<m<<" "<<X(u)<<" "<<Y(u)<<" "<<block[u]<<endl;
 if(via[p.back()]&&via[p.back()]!=n)cerr<<"via invalid"<<endl;p.push_back(p.back()+S);freeze(p,n);show(p);force(m,p);p.clear();};
 p={A[T[m].i].p};line(2,1,1);line(17,1,0);line(1,1,1);finish();
 m=1182;p={A[T[m].i].p};line(6,1,1);line(16,1,0);line(5,1,1);line(1,1,0);finish();
 m=1276;p={A[T[m].i].p};line(3,1,1);line(3,1,0);line(1,1,1);line(15,1,0);line(7,1,-1);line(7,1,0);finish();
 ''').replace('&&i!=1182','').replace('if(cur<=1)','if(cur==0)').replace('iter%5==3?2:1','iter%6==4?2:1')
open('fit.cpp','w').write(s)
