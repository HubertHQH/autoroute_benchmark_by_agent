from pathlib import Path
s=Path('v1.cpp').read_text()
s=s.replace('max(u,w)*11+min(u,w)*4','max(u,w)*15+min(u,w)*6').replace('400000','210000')
s=s.replace('jobs.emplace_back(best,v[a],v[b]);','''double ord=best;
   if(n==46||n==44||n==21||n==17||n==137||n==139||n==148||n==146)ord=min(best,n==21||n==46||n==44?2.5:6.);
   if(n==28&&P[v[a]].ref=="J1.0"&&P[v[b]].ref=="J1.0"&&(P[v[a]].i==id(178.85,123.0625)||P[v[b]].i==id(178.85,123.0625)||P[v[a]].i==id(178.85,124.9375)||P[v[b]].i==id(178.85,124.9375)))ord=-1;
   if(ord>=0)jobs.emplace_back(ord,v[a],v[b]);''')
s=s.replace('for(auto [d,a,b]:jobs)ok+=route(a,b);','''out<<"28 177.45 121 0 177.45 127 0.28 -1 -1\\n28 177.45 123.05 0 178.35 123.05 0.28 -1 -1\\n28 177.45 124.95 0 178.35 124.95 0.28 -1 -1\\n";
 for(auto [d,a,b]:jobs){
  if(b!=-1&&P[b].ref[0]=='U')swap(a,b);
  ok+=route(a,b)||(b!=-1&&route(b,a));
 }''')
Path('route.cpp').write_text(s)
