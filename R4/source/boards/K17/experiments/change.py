from pathlib import Path
p=Path('route.cpp')
s=p.read_text().replace('g<.294','g<(l==2?.36:.294)').replace('g<.185||l==2','g<.205||l==2||!n').replace(' for(int i=0;i<S;i++){',''' ifstream fg("gfx");string layer;
 while(fg>>ref>>layer>>x>>y>>w>>h){
 for(int i=0;i<S;i++){
 double g=hypot(max(0.,abs(X(i)-x-w/2)-w/2),max(0.,abs(Y(i)-y-h/2)-h/2));
 if(g<.3)v[i]=-1;
 if(g<.15)t[i+(layer=="B.Cu")*S]=-1;
 }}
 for(int i=0;i<S;i++){''')
p.write_text(s)
