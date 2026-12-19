from pathlib import Path
s=Path("engineA.h").read_text()
s=s.replace('if(!hard)ng+=hist[j]+(dyn[j]?penalty:0);','if(!hard)ng+=hist[j]+(dyn[j]?penalty/3+(dyn[i]?0:penalty*6):0);')
s=s.replace('hist[i]+=12;', 'hist[i]+=22;')
s=s.replace('int d=sign*(isdiff(e.n)?950:240);','int d=sign*(isdiff(e.n)?355:200);')
s=s.replace('int pen=30+(it%6)*20;', 'int pen=45+(it%7)*17;')
s=s.replace('if(victims.size()>14)','if(victims.size()>12)')
s=s.replace('void retry(int rounds){', '''
bool subsection(Edge&e,int l,int rr,int k,int limit,int vc,int bend=65){
 auto&r=e.r;int a=r[l],b=r[rr];
 Edge tmp=e;tmp.r.clear();tmp.a=P.size();tmp.b=tmp.a+1;
 Pad p=P[e.a];p.l=1<<Z(a);p.i=a;P.push_back(p);
 p.l=1<<Z(b);p.i=b;P.push_back(p);
 bool ok=bidir(tmp,k,limit,-1,vc,bend);
 P.pop_back();P.pop_back();
 if(!ok)return false;
 path.insert(path.begin(),r.begin(),r.begin()+l);
 path.insert(path.end(),r.begin()+rr+1,r.end());
 return goodvia(path);
}
bool localfix(int j){
 auto&e=edges[j];
 if(e.r.empty())return false;
 mynet(e.n,-1,j);
 auto&r=e.r;int k=e.k;
 int l=r.size(),rr=-1,prev=-1;
 for(int a=0;a<r.size();a++){
  int i=r[a];
  if(hit[k][i]||(a>0&&Z(prev)!=Z(i)&&vhit[i%S])){l=min(l,a);rr=max(rr,a);}
  prev=i;
 }
 bool ok=false;
 if(rr<0)ok=true;
 else if(isdiff(e.n)||power(e.n)||e.d>5){
  for(int d:{16,75,250}){
   int a=max(0,l-d),b=min(int(r.size())-1,rr+d);
   if(subsection(e,a,b,k,d==16?22000:85000,1300)){
    e.r=path;ok=true;break;
   }
   if(!a&&b==r.size()-1)break;
  }
 }
 mynet(e.n,1,j);
 if(ok){stamp<0>(e,1);priorities(e,1);}
 else e.r.clear();
 return ok;
}
void retry(int rounds){''')
s=s.replace('bool ok=bidir(e,0,180000,-1,via);','''vector<int>doFix;
   bool ok=bidir(e,0,200000,-1,via);''')
s=s.replace('stamp<0>(u,-1);u.r.clear();','stamp<0>(u,-1);doFix.push_back(m);')
s=s.replace('mynet(e.n,1,j);\n  }\n }\n}\nint oldmain','''mynet(e.n,1,j);
   for(int m:doFix)if(!localfix(m))edges[m].r.clear();
  }
 }
}
int oldmain''')
# temporary victims need to be marked as removed for multiple limbs of a net
s=s.replace('vector<int> family[500];','vector<int> family[500];bool inactive[1000];').replace('if(b!=skip&&!edges[b].r.empty())','if(!inactive[b]&&b!=skip&&!edges[b].r.empty())')
s=s.replace('doFix.push_back(m);','inactive[m]=true;doFix.push_back(m);').replace('for(int m:doFix)if(!localfix(m))edges[m].r.clear();','for(int m:doFix){inactive[m]=false;if(!localfix(m))edges[m].r.clear();}')
Path('engine.h').write_text(s)
