s=open('route.cpp').read()
s=s.replace('epoch<170','epoch<135').replace('min(480,8+(epoch*epoch/10)+epoch*2)','min(360,13+epoch*5)').replace('  shuffle(ids.begin(),ids.end(),rng);\n  int count','  if(epoch>=60)penalty=min(1250,360+int(epoch-60)*24);\n  shuffle(ids.begin(),ids.end(),rng);\n  int count')
s=s.replace('   if(p.empty()){', '''   if(epoch>5){
    Mask rip;
    int k=kind(e.n);
    for(int l=0;l<p.size();l++){
     int i=p[l];Mask o=occ[i][k]&avoid;
     if(l&&p[l]/L!=p[l-1]/L)o|=occ[i%L][2]&avoid;
     if(o.any()){
      int a=min(22,epoch+1);
      hist[i]+=a;
      for(int t=0;t<8;t++)hist[i+d[t]]+=a/4;
      rip|=o;
     }
    }
    if(rip.any())for(int u=0;u<m;u++)if(rip.test(u)){
     paint(u,false);paths[u].clear();
    }
   }
   if(p.empty()){''')
s=s.replace('   auto& p=paths[r];\n   avoid','   auto& p=paths[r];if(p.empty()){conflicts.set(r);overlap++;continue;}\n   avoid')
s=s.replace('min(15,2+epoch/4)','min(15,2+epoch/3)')
s=s.replace('if(epoch>=4&&!conflicts[r])continue;','if(epoch>=4&&!conflicts[r]&&!paths[r].empty())continue;')
s=s.replace('  if(!overlap)','  if(epoch>20 && epoch%10==0){for(int r:ids)if(conflicts[r])cerr<<" "<<edges[r].n;cerr<<endl;}\n  if(!overlap)')
open('rip.cpp','w').write(s)
