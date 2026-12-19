from pathlib import Path
p=Path('engine.h')
s=Path('engine008.h').read_text().replace('int hfactor=135;', '''bool locked[1000];
int hfactor=135;
int mode=0;
int hardDir=-1;
void freeze(int j){
 auto&e=edges[j];if(e.r.empty()||locked[j])return;
 locked[j]=true;
 int last=-1;double w=widths[e.k];
 for(int i:e.r){
  box(mmx(i),mmy(i),w,w,w/2,1<<Z(i),e.n,.129,false);
  if(last!=-1&&Z(last)!=Z(i))box(mmx(i),mmy(i),.45,.45,.225,63,e.n,.126,true);
  last=i;
 }
}
''').replace('int h=count&1;', '''int h=hardDir<0?(count&1):hardDir;''')
s=s.replace('if(paired)ng+=nearP[j]?nearP[j]-1:23;', 'if(paired)ng+=nearP[j]?nearP[j]-1:16;')
s=s.replace('if(victims.size()>14)','for(int m:victims)if(locked[m])ok=false;\n     if(victims.size()>14)')
s=s.replace('int via=500+rng()%260;', 'int via=710+rng()%410;')
s=s.replace('hfactor=125+rng()%30;', 'hfactor=123+rng()%40;')
s=s.replace('if(q.size()<best){','if(q.size()<best){')
s=s.replace('int pen=45+(it%5)*25;', 'int pen=30+(it%6)*20;')
s=s.replace('hist[i]+=8;', '''hist[i]+=12;
    hist[i-1]+=5;hist[i+1]+=5;hist[i-W]+=5;hist[i+W]+=5;''')
s=s.replace('vhist[i%S]+=140;','for(int d:hole.offsets[8])vhist[i%S+d]+=45;')
s=s.replace('if(!search(e,k,30000,share))', 'if(!search(e,k,30000,share))')
s=s.replace('545:330','580:410').replace('if(gd[i]<500)','if(gd[i]<570)')
s=s.replace('mt19937 rng(413);','mt19937 rng(413+mode);')
s=s.replace('if(q.empty()||it==rounds)break;', '''if(q.empty()||it==rounds)break;
  if(it>0&&it%12==0){
   for(int i=0;i<T;i++)hist[i]=hist[i]*3/5;
   for(int i=0;i<S;i++)vhist[i]=vhist[i]*3/5;
  }''')
p.write_text(s)
p=Path('base.h')
s=Path('base008.h').read_text().replace('if(gd[i]<500)','if(gd[i]<615)')
p.write_text(s)
p=Path('coupled.cpp')
s=Path('coupled008.cpp').read_text()
s=s.replace('bool first=bidir(p,k,125000,-1,1580,60);','''hfactor=layer<0?121:151;bias=6;
   bool first=bidir(p,k,150000,-1,1690,72);''')
s=s.replace('bool ok=bidir(q,k,175000,-1,1500,52);','''hfactor=152;
   bool ok=bidir(q,k,115000,-1,1650,62);
   if(!ok){
    hardDir=rev?1:0;
    hfactor=172;
    ok=bidir(q,k,140000,-1,1650,62);
    hardDir=-1;
   }''')
s=s.replace('5*abs(d1-d2)+14*abs(vias(p.r)-vias(q.r))+unc*.135;', '6*abs(d1-d2)+19*abs(vias(p.r)-vias(q.r))+unc*.225;')
s=s.replace('&&best<e.d*2.5+30','&&best<e.d*2.5+28')
s=s.replace('int v=1550;', 'int v=1950;')
s=s.replace('bool ok=bidir(e,k,75000,-1,v,57);','''bool ok=bidir(e,k,75000,-1,v,57);
 if(!ok&&power(e.n)&&k>5){k=6;hfactor=115;ok=bidir(e,k,180000,-1,v,57);}''')
s=s.replace('if(e.n>=86&&e.n<=93)return 2.95;', '''if(e.n>=86&&e.n<=93)return 2.93+((e.n%4)<2?0:.01);
  if(e.n>=24&&e.n<=35)return 2.84+e.d*.001;
  if(e.n>=125&&e.n<=141&&e.n!=135)return 2.92+e.d*.001;
  if(e.n==4||e.n==5||e.n==6||e.n==7)return 3.08;''')
s=s.replace('if(e.r.empty()&&!plain(j))miss++;','''if(e.r.empty()&&!plain(j))miss++;
  if(isdiff(e.n)||power(e.n)){
   freeze(j);if(m>=0)freeze(m);
  }''')
s=s.replace('for(auto&e:edges)priorities(e,1);','''if(argc>3)mode=atoi(argv[3]);
 for(int j=0;j<edges.size();j++){
  auto&e=edges[j];
  if(argc>2&&e.b>=0&&(isdiff(e.n)||power(e.n)))freeze(j);
  priorities(e,1);
 }''')
s=s.replace('plane();int cnt','''plane();
 for(auto&p:P)if(p.ref=="J1"&&p.n&&p.n!=219){
  for(int j=0;j<18;j++)for(int k=0;k<K;k++)
   for(int d=-4;d<=4;d++)mark(obs[k][p.i+(17+j)*W+d],p.n);
 }
 int cnt''')
p.write_text(s)
