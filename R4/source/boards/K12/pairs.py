from pathlib import Path
s=Path('extend.cpp').read_text()
s=s.replace('vector<int> search', '''int pairCost[N],pairBias,paired[500];
bool locked=false;
void prepare(int n){
 int mate=paired[n];
 if(!mate)return;
 fill(pairCost,pairCost+N,pairBias);
 for(int k:bynet[mate])for(int i:edges[k].path){
  for(int a=-13;a<=13;a++)for(int c=-13;c<=13;c++){
   int t=i+a+c*W;if(t>=N||t<0)continue;
   double d=hypot(a,c);
   int value=int(pairBias*min(1.,max(0.,(d-3.25)/9.)));
   if(d<1.95)value+=700;
   else if(d<2.8)value+=2;
   pairCost[t]=min(pairCost[t],value);
  }
 }
}
vector<int> search''')
s=s.replace('d+=o.occ*pressure+o.hist;', 'd+=o.occ*pressure+o.hist+(paired[n]?pairCost[i]:0);')
s=s.replace('d+=b[i].occ*pressure+b[i].hist;', 'd+=b[i].occ*pressure+b[i].hist+(paired[n]?pairCost[i]:0);')
s=s.replace(' change(e,-1);own(e,1);',' prepare(e.n);change(e,-1);own(e,1);')
s=s.replace('int maxexpand=450000','int maxexpand=145000')
s=s.replace(' int best=100000000;',''' auto pairup=[](int u,int v){paired[u]=v;paired[v]=u;};
 pairup(98,99);pairup(128,147);
 for(int i=232;i<240;i++)pairup(i,i+8);
 pairBias=atoi(argv[7]);
 int best=100000000;
 viaPrice=340;bend=22;''')
s=s.replace('pressure=90+min(600,iteration*8);','pressure=atoi(argv[8])+min(600,iteration*17);')
s=s.replace('if(!e.bad)continue;', '''if(!e.bad&&(!paired[e.n]||iteration>=4))continue;
   hard=paired[e.n]&&(iteration>=2||atoi(argv[8])>=10000);''')
s=s.replace('if(!bad)break;', 'if(!bad&&iteration>=3)break;')
Path('pairs.cpp').write_text(s)
