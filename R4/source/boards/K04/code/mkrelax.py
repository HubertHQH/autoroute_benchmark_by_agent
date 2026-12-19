s=open('improve.cpp').read()
s=s.replace(' if(count!=m)return 2;', ''' if(count!=m)return 2;
 int prune=argc>6?atoi(argv[6]):0;
 if(prune){
  for(int r:ids){
   auto e=edges[r];
   if(e.n==100&&pads[e.a].z==2&&pads[e.b].z==2&&
      (prune==1||(prune==2&&e.len>13)||(prune==3&&e.len<14))){
    paint(r,false);paths[r].clear();
   }
  }
 }
''')
s=s.replace('if(merit(r,paths[r])-lower(r)<','if(paths[r].empty()||merit(r,paths[r])-lower(r)<').replace('if(count!=m)return 2;', 'if(count<159)return 2;')
s=s.replace('total+=merit(r,paths[r])','if(!paths[r].empty())total+=merit(r,paths[r])')
s=s.replace('1450;','1550;').replace('if(slack<-600','if(slack<-400')
s=s.replace('int factor=it?((it%3==0)?21:((it%3==1)?74:40)):0;', 'int factor=it?(14+rg()%105):0;')
s=s.replace('penalty=step==0?factor:(step+1==depth?0:min(680,100+step*20));','penalty=step==0?factor:(step+1==depth?0:min(680,65+int(rg()%145)+step*15));')
s=s.replace('if(r==root&&step)penalty+=120;', 'if(r==root&&step)penalty+=150;')
open('relax.cpp','w').write(s)
