from pathlib import Path
s=Path('widen.cpp').read_text()
s=s.replace('map<double,double> lengths;', '''map<double,double> lengths;
 map<int,double> drill;
 for(int i=first;i<obs2.size();i++){
  Shape &a=obs2[i];
  if(a.l>=0)continue;
  drill[i]=.2;
  if(a.n!=459&&a.n!=465&&a.n!=460&&a.n!=461&&a.n!=463&&a.n!=224&&a.n!=602&&a.n!=273&&a.n!=641&&a.n!=66&&a.n!=5)continue;
  if((a.x>147&&a.x<185&&a.y>84&&a.y<109)||(a.x>135&&a.x<186&&a.y>66&&a.y<81))continue;
  bool trunk=a.n==224||a.n==463||a.n!=5&&a.x<133||a.n==602&&a.y>109;
  double cap=trunk?.35:.25;
  double room=2,padgap=2;
  for(int j=0;j<obs2.size();j++){
    if(i==j)continue;
    auto &b=obs2[j];
    if(a.n!=b.n){room=min(room,a.dist(b)-.126);}
    else if(j<first){
     auto dummy=b;dummy.n=-1;
     padgap=min(padgap,a.dist(dummy));
    }else if(b.l<0)room=min(room,hypot(a.x-b.x,a.y-b.y)-b.rad-.025);
  }
  for(double hole:{.35,.3,.25}){
    double r=hole*.5+.15;
    if(hole<=cap&&room>=r&&padgap>=.075+hole/2){
     a.rad=r;drill[i]=hole;break;
    }
  }
 }''').replace('if(a.l>=0){\n   out','if(a.l<0)out<<" "<<a.rad*2<<" "<<drill[i];\n  if(a.l>=0){\n   out')
Path('size.cpp').write_text(s)
s=Path('finalize.py').read_text().replace('(size 0.45)(drill 0.2)','(size {t[4]})(drill {t[5]})')
Path('sized.py').write_text(s)
Path('release.py').write_text(Path('stage.py').read_text().replace('from finalize','from sized').replace('widen.exe','size.exe'))
