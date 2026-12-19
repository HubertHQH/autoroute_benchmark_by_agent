from pathlib import Path
s=Path('power.cpp').read_text()
imp=Path('improve.cpp').read_text()
s=s[:s.index('int main')]+imp[imp.index('void importFile'):imp.index('int main')]+'''
set<int> locked;
void addfixed(){
 importFile("fixed.txt");
 for(auto &[n,w]:wires){
  locked.insert(n);
  for(int a:w.pts){
   int c=a%M;
   for(int i=-5;i<=5;i++)for(int j=-5;j<=5;j++){
    int q=i+j*W,d=i*i+j*j;
    if(d<=7)obs[a+q]=-1;
    if(d<20)vo[c+q]=-1;
   }
  }
  for(int c:w.vias){
   for(int i:offV)for(int l=0;l<L;l++)obs[c+i+l*M]=-1;
   for(int i:offVV)vo[c+i]=-1;
  }
 }
}
void polish(){
 hard=true;limit=140000;
 for(int k=0;k<6;k++){
  shuffle(nets.begin(),nets.end(),rng);
  hs=k<2?11:10;hh=4;bend=k<3?28:38;
  viaCost=k<3?850:510;planeCost=k%2?365:420;
  for(int n:nets){
   Wire &w=wires[n];
   w.block(-1);
   Wire v=route(n,k<2||pads[n].size()==2?k%2:2);
   if(!v.fails&&quality(v,n)<quality(w,n))w=move(v);
   w.block(1);
  }
  stats(to_string(k));save("opt"+to_string(k));
 }
}
'''+s[s.index('int main'):]
s=s.replace('diary.open(prefix+".log");init();','diary.open(prefix+".log");init();addfixed();').replace('if(it.second.size()>=2)','if(it.second.size()>=2&&!locked.count(it.first))').replace('save("full");break;','save("full");polish();break;')
s=s.replace('planes[n]?450','planes[n]?550')
s=s.replace('if(end<0){w.fails++;return;}', 'if(end<0){w.fails++;if(iter<2)cout<<"failed "<<n<<" "<<t.r<<" "<<t.num<<endl;return;}')
s=s.replace('iter<130','iter<90')
s=s.replace('add(a,b,e.g+cost);','''if(od&&dir!=od&&((xx(a)-xx(old))*(xx(b)-xx(a))+(yy(a)-yy(old))*(yy(b)-yy(a))<=0))cost+=45;
   add(a,b,e.g+cost);''')
Path('pairroute.cpp').write_text(s)
