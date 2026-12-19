from pathlib import Path
p=Path('grid.h')
s=p.read_text()
s=s.replace('if(!ok){printf', '''if(!ok&&a.kind==1){
 double best=1e9;int opt=-1;
 for(int i=-15;i<=15;i++)for(int j=-15;j<=15;j++){
 int r=a.p+i+j*W;if(!pass(T[r],a.n))continue;
 double dx=abs(X(r)*g-a.x),dy=abs(Y(r)*g-a.y);
 if(dx>a.w/2-.05||dy>a.h/2-.05)continue;
 double q=hypot(dx,dy);if(q<best)best=q,opt=r;
 }
 if(opt>=0){a.p=opt;a.gx=X(opt);a.gy=Y(opt);ok=true;}
 }
 if(!ok){printf''')
p.write_text(s)
