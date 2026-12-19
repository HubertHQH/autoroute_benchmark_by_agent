from pathlib import Path
p=Path('route.cpp');s=Path('r2.cpp').read_text().replace('51,52,54,53,55,56,57,58,59,60,61,62,63,48,49,50,46,47,41,42,43,44,45','51,52,49,50,48,54,53,55,56,57,59,58,60,61,62,63,46,47,44,42,41,43,45')
s=s.replace('vector<int> tree=points(A.back());','''if(n==29||n==33||n==36||n==40)for(auto &p:A)if(p.x<66||p.x>174){p.x=p.x<66?65.2:174.8;p.l=3;}
 vector<int> tree=points(A.back());''')
p.write_text(s)
p=Path('run.py')
p.write_text(Path('r2.py').read_text().replace(' for x,X in', ''' for n in (29,33,36,40):
  for x,y,*a in P[n][:4]:
   X=65.2 if x<66 else 174.8
   T.extend([(n,0,.16,x,y,X,y),(n,4,.6858,X,y,X,y)])
 for x,X in'''))
