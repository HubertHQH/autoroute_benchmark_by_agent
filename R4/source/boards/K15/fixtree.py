s=open("tree.cpp").read()
a=s.index("   int u=leader(edges")
b=s.index("   for(int i:res[j].path)v.push_back",a)
s=s[:a]+"""   if(res[j].path.empty())continue;
   int u=leader(res[j].path[0]);
   auto join=[&](int i){int root=leader(i);if(root!=u)par[root]=u;};
   for(int i:res[j].path)join(i);
   for(int i:res[j].vias)for(int k=0;k<L;k++)join(i+k*S);
   members.push_back(j);
 }
 for(auto p:by[n])if(p.h){
   int u=leader(p.id());
   for(int l=0;l<L;l++){int root=leader(p.id()%S+l*S);if(u!=root)par[root]=u;}
 }
 int l1=leader(e.a.id()),l2=leader(e.b.id());
 if(l1==l2)return false;
 for(auto p:by[n])if(leader(p.id())!=l1&&leader(p.id())!=l2)return false;
 for(int j:members){
   int root=leader(res[j].path[0]);
   if(root!=l1&&root!=l2)return false;
   auto&v=root==l1?st:end;
"""+s[b:]
s=s.replace('   addpad(edges[j-1].a,v);addpad(edges[j-1].b,v);','')
s=s.replace('    double gain=objective(r)-objective(alt);','    double gain=objective(r)-objective(alt);')
s=s.replace('||fixed.count(t)','||fixed.count(t)||n==40')
open("tree2.cpp","w").write(s)
s=open("join.cpp").read().replace('>6.)continue','>11.)continue').replace('route(t,50000','route(t,210000')
open("join3.cpp","w").write(s)

