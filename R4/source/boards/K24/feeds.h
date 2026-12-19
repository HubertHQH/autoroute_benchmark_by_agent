bool feedArea(int n,P p){
 double x=p.x,y=p.y;
 if(n==15)return (x>100.85&&x<116.1&&y<74.2)||(x>116.1&&x<119.6&&y>71.1&&y<93);
 if(n==13)return y>=75.5;
 return true;
}
void feed(int i,int target){
 auto g=obs[i];int n=g.n;
 int k=0;vector<P> placed;
 for(int m=np;m<obs.size();m++){
 auto&v=obs[m];if(v.type!=2||v.n!=g.n)continue;
 if(g.dist(v.a,v.a)<sq(.7))k++,placed.push_back(v.a);
 }
 cerr<<refs[i]<<" n"<<n<<" existing "<<k<<endl;
 while(k<target){
 double best=-1e9;P pt,foot;double width=0;
 for(int x=-int(10*(g.h.x+1.5));x<=int(10*(g.h.x+1.5));x++)
 for(int y=-int(10*(g.h.y+1.5));y<=int(10*(g.h.y+1.5));y++){
 P p={round(g.a.x*10)*.1+x*.1,round(g.a.y*10)*.1+y*.1};
 if(!feedArea(n,p))continue;
 double d=sqrt(g.dist(p,p));
 if(d<.28||d>1.35)continue;
 P q=p;
 if(abs(p.x-g.a.x)<g.h.x-.2)q.y=g.a.y+copysign(g.h.y-.25,p.y-g.a.y);
 else if(abs(p.y-g.a.y)<g.h.y-.2)q.x=g.a.x+copysign(g.h.x-.25,p.x-g.a.x);
 else continue;
 if(!ok(n,ALL,p,p,V,D))continue;
 double sep=1.3;
 for(auto a:placed)sep=min(sep,(p-a).len());if(sep<.8)continue;
 for(double w:{.45,.4064,.36,.3,.254,.2032,.17,.1524,.127})if(ok(n,g.l,q,p,w/2)){
 double val=w*2.-d+.32*sep-.04*(q-g.a).len();
 if(val>best)best=val,pt=p,foot=q,width=w;
 break;}
 }
 if(!width)break;
 cerr<<" extra "<<pt<<" w"<<width<<endl;
 track(n,g.l,foot,pt,width/2);via(n,pt);placed.push_back(pt);k++;
 }
}
void feeds(){
 for(int i=0;i<np;i++){
 if(refs[i].size()!=2||refs[i][0]!='L')continue;
 int n=obs[i].n;
 if(n==13||n==15||n==8||n==16||n==23||n==3)feed(i,n==13?3:2);
 }
}
