from pathlib import Path
s=Path('fast.cpp').read_text()
s=s.replace('void route(Edge&e', '''int price(const vector<int>&p,int n,bool plane){
 if(p.empty())return 100000000;
 int last=-1,dir=0,d=0;
 for(int i:p){
  if(last>=0&&i/S!=last/S){
   int r=i%S;auto o=b[N+r];d+=(ownVia[r]?1:plane?int(.97*10/G):viaPrice)+o.occ*pressure*viaOver+o.hist;
   dir=0;
  }else if(last>=0){
   int h=i-last;
   int cost=10+(x(i)!=x(last)&&y(i)!=y(last)?4:0)+layercost[i/S];
   if(ownTrack[i])cost=4;
   if(dir&&dir!=h)cost+=bend;
   d+=cost; dir=h;
  }
  d+=b[i].occ*pressure+b[i].hist;
  last=i;
 }
 return d;
}
void route(Edge&e''')
s=s.replace(' own(e,-1);',''' if(!p.empty()&&price(p,e.n,e.v<0)>price(e.path,e.n,e.v<0))p=e.path;
 own(e,-1);''')
s=s.replace('pressure=28+min(220,iteration*6);','pressure=150+min(600,iteration*8);').replace('weight=iteration<5?131:119;', 'weight=iteration%3==0?107:119;').replace('if(!e.bad&&iteration>0&&iteration!=4)','if(!e.bad)').replace('int maxexpand=145000','int maxexpand=450000')
s=s.replace('if(rev&&u.name.substr(0,3)!="U1."&&!plane)','if(rev&&!plane)')
Path('finish.cpp').write_text(s)
