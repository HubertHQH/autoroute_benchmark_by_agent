from pathlib import Path
p=Path('bridge.cpp')
s=Path('widen.cpp').read_text().replace(' vector<int>order;', ''' Edge t;t.a=P.size();t.b=t.a+1;t.n=2;
 Pad p{};p.n=2;p.l=3;p.i=pt(105.05,85.15);P.push_back(p);p.i=pt(114.4,82.2);P.push_back(p);
 hfactor=106;
 for(int k:{5,3,1,0})if(bidir(t,k,160000,-1,2700,66)){
  t.r=smooth(path,2,k,false);t.k=k;
  cerr<<"bridge "<<len(t.r)<<" vias "<<vias(t.r)<<" width "<<widths[k]<<endl;
  stamp<0>(t,1);edges.push_back(t);break;
 }
 vector<int>order;''')
p.write_text(s)
