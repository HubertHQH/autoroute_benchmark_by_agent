s=open('base.cpp').read()
s=s[:s.index(' for(auto& e:edges)if(e.n==101)')] +s[s.index(' sort(edges.begin()'):]
s=s.replace('int penalty,','int cutoff=900000;int penalty,').replace('  if(g[i].cost!=c)continue;', '  if(f>=cutoff)break;\n  if(g[i].cost!=c)continue;')
s=s.replace(' if(q.z!=2)swap(p,q);',' if(p.z!=2)swap(p,q);')
s=s.replace(' int fin=0;',' int fin=0;')
s=s.replace(' if(epoch>=60)penalty=min(1250,360+int(epoch-60)*24);',''' if(epoch>=35)penalty=min(1250,180+int(epoch-35)*15);
  int curr=penalty;''')
s=s.replace("   auto p=route(e);",'''   if(pads[e.b].z==0 && e.n>=63 && e.n<=68)viaPrice=price*2;
   if((e.n==101||e.n==100) && (pads[e.b].z==1||pads[e.a].z==1))viaPrice=price*2;
   if(e.n==81||e.n==78||e.n==79)viaPrice=price*2;
   penalty=curr*(85+rng()%34)/100;
   if(epoch>5&&pads[e.a].z==2&&pads[e.b].z==2&&(rng()&1))swap(e.a,e.b);
   cutoff=int(48*e.len+max(950,epoch*24));
   auto p=route(e);
   if(p.empty()){cutoff=100000;penalty=curr/3+1;p=route(e);}''')
s=s.replace("   auto p=route(edges[r]);","   cutoff=100000;auto p=route(edges[r]);")
s=s.replace("int a=min(22,epoch+1);","int a=min(45,epoch*2+2);")
s=s.replace("if(epoch>45&&epoch%10==0)for(int &v:hist)v=v*92/100;","if(epoch>10&&epoch%6==0)for(int &v:hist)v=v*83/100;")
open('guided.cpp','w').write(s)
t=open('local.cpp').read()
t=t[:t.index(' for(auto& e:edges)if(e.n==101)')] +t[t.index(' sort(edges.begin()'):]
open('improve.cpp','w').write(t)
