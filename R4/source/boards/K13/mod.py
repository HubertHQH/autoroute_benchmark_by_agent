from pathlib import Path
p=Path("route.cpp")
s=p.read_text().replace("viaCost=900","viaCost=560").replace("oct(i,t)*119/100","oct(i,t)*155/100").replace("0:viaCost","0:viaCost*125/100").replace("ng+=39","ng+=30").replace("ng+=2","ng+=1")
s=s.replace("int l=e.b<0?12000:lim;bool got=search(e,k,l);","int l=e.b<0?20000:lim;bool got=search(e,k,min(l,60000));").replace("if(!got&&k){","if(!got){swap(e.a,e.b);if(e.a<0)swap(e.a,e.b);")
p.write_text(s)
