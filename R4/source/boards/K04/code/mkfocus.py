s=open('relax.cpp').read()
s=s.replace('turn=step?22:26;heur=step?11:10;','''turn=step?14+rg()%13:12+rg()%20;heur=step?11:10;
  if(r==root)viaPrice=100000;''')
s=s.replace('int viaValue=1550','int viaValue=1840')
s=s.replace('min(680,65+int(rg()%145)+step*15)','min(350,25+int(rg()%62)+step*3)')
s=s.replace('if(r==root&&step)penalty+=150;', 'if(r==root&&step)penalty=min(penalty,100);')
s=s.replace('cutoff=step==0?startcost[r]+4:min(startcost[r]+1200+max(0,slack),lower(r)+4400);','cutoff=step==0?startcost[r]+4:min(startcost[r]+990+max(0,slack),lower(r)+1860);')
s=s.replace('hist[i]+=55','hist[i]+=21').replace('hist[i+d[t]]+=18','hist[i+d[t]]+=6').replace('slack<-400||todo.size()>5','slack<-550||todo.size()>6')
s=s.replace('if(prune){','if(prune){').replace('(prune==1||','''((prune==4&&(r==126||r==127||r==131||r==109||r==121||r==145||r==68||r==67||r==69||r==115||r==71||r==87))||
       (prune==5&&(r==126||r==131||r==109||r==121||r==145||r==71))||
       (prune==6&&(r==126||r==131||r==109||r==121||r==145))||
       prune==1||''')
s=s.replace('if(paths[r].empty()||merit(r,paths[r])-lower(r)<(it?110:30))continue;', '''if(paths[r].empty())continue;
   if(!nvia(paths[r])||pads[edges[r].a].z!=2||pads[edges[r].b].z!=2)continue;
   if(argc>7&&atoi(argv[7])&&edges[r].n!=atoi(argv[7]))continue;''')
s=s.replace("  save(file+to_string(it));","  if(it==passes-1)save(file);")
s=s.replace("if(ok&&gain>0&&v>=0)", "if(ok&&gain>0&&v>0)")
open('focus.cpp','w').write(s)
