from pathlib import Path
s=Path('refine1.cpp').read_text().replace('if(s.d.sq()<.45*.45)','if(s.d.sq()<.52*.52)').replace('45*pow(max(0.,.71-cosine),2)','130*pow(max(0.,.706-cosine),2)')
s=s.replace(' for(double h:{1.,.5,.25,.10,.04,.02,.01,.005}){',''' auto aim=[&](Route t){
 for(int side:{0,1}){
 string key=side?t.b:t.a;
 if(!pads.count(key))continue;
 auto&p=pads[key];
 int i=side?(int)t.v.size()-1:0;
 V u=(t.v[i+(side?-1:1)]-p.drill).unit();V normal{u.y,-u.x};
 for(double d:{0.,.05,-.05,.10,-.10,.15,-.15,.18,-.18}){
 t.v[i]=p.drill+normal*d;
 check(t);
 }
 t.v[i]=r.v[side?r.v.size()-1:0];
 }
 };
 if(pass==0||r.v.size()>2){
 aim(r);
 for(int j=1;j+1<r.v.size();j++){
 Route t=r;t.v.erase(t.v.begin()+j);aim(t);
 }
 }
 if(r.v.size()==2)return;
 if(pass==0&&r.v.size()>3){
 for(int j=1;j+2<r.v.size();j++){
 V a=r.v[j],b=r.v[j+1];
 Route t=r;t.v.erase(t.v.begin()+j);
 auto dir=(b-a).unit();V normal{dir.y,-dir.x};
 for(double h:{0.,.12,-.12,.3,-.3,.55,-.55,1.,-1.})for(int k=-3;k<=13;k++){
 Route v=t;v.v[j]=a+(b-a)*(.1*k)+normal*h;check(v);
 }
 }
 }
 for(double h:{1.,.5,.25,.10,.04,.02,.01,.005}){
 if(h==.25||h==.04)aim(r);''')
s=s.replace('if(r.v.size()==2&&best<length(copper(r))+.0001)return;', 'if(r.v.size()==2&&best<length(copper(r))+.0001&&r.k!=26&&r.k!=44&&r.k!=57&&r.k!=33&&r.k!=76&&r.k!=17&&r.k!=24)return;')
s=s.replace(' if(r.k>=84){',''' if(r.k==72)r.v={r.v.front(),{108.28,98.15},r.v.back()};
 if(r.k>=84){''')
s=s.replace(' if(r.k>=85)return;', ' if(r.k>=85)return;')
Path('refine.cpp').write_text(s)
