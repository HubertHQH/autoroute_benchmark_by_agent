from pathlib import Path
s=Path('v6.cpp').read_text()
s=s.replace('void improve(','#include "smoothing.inc"\nvoid improve(')
s=s.replace('  routes[n].push_back(r);mark(r,1);','''  auto &rs=routes[n];
  if(!rs.empty()&&rs.back().pts.back()==r.pts[0]&&z!=-1){
    rs.back().pts.insert(rs.back().pts.end(),r.pts.begin()+1,r.pts.end());
  }else rs.push_back(r);''').replace(' }\n}\nint main(', ' }\n for(auto &rs:routes)for(auto &r:rs)mark(r,1);\n}\nint main(')
s=s.replace('l=="B.Cu"?1:-1','l=="B.Cu"?1:l=="In2.Cu"?2:-1')
s=s.replace('  dump(file);dump(file+', '  if(j==1||j==3)smooth();\n  dump(file);dump(file+')
s=s.replace('if(!todo.size()){','if(!todo.size()){')
s=s.replace('  viaCost=j%2==0?730:565;', '  viaCost=j%2==0?785:570;')
s=s.replace('  powerCost=j%2?220:195;', '  powerCost=j%2?220:205;')
s=s.replace('  if(r.pts.size()>1)', '  if(r.pts.size()>1)')
Path('route.cpp').write_text(s)
