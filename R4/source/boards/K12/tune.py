from pathlib import Path
s=Path('power.cpp').read_text()
s=s[:s.index(' stable_sort(tracks')].replace('  else tracks.push_back(w);','''  else{
   double r;if(sscanf(line.c_str(),"%*d%*d%*f%*f%*f%*f%lf",&r)==1)w.w=r;
   tracks.push_back(w);
  }''')
s+='''
 auto len=[](int n){double d=0;for(auto &w:tracks)if(w.n==n)d+=w.l.len();return d;};
 auto usb1=[&](){return len(98)+len(139)-len(99)-len(138);};
 auto usb2=[&](){
  double pos=len(128)+len(148)-(.4*sqrt(2)+.933333*sqrt(2)+1.333333);
  double neg=len(147)+len(149)-(.4*sqrt(2)+.666667*sqrt(2)+.533333+.266667*sqrt(2)+2.666667+.133333*sqrt(2));
  return neg-pos;
 };
 auto gpdi=[&](int i){return len(232+i)+len(233+i)-len(240+i)-len(241+i);};
 auto tune=[&](int n,int alt,double target){
  double best=1e12;int index=-1;
  vector<Wire> result;
  for(int k=0;k<tracks.size();k++){
   Wire w=tracks[k];
   if((w.n!=n&&w.n!=alt)||w.l.len()<1.38||w.z==1||w.z==2)continue;
   if(n==128&&w.z!=0)continue;
   double m=w.l.len();
   auto t=(w.l.b-w.l.a)*(1./m);
   for(double ratio:{1.,.7,.5,.4,.3,.2}){
    double r=target/(4*(sqrt(2.)-1))*ratio;
    double h=target*.5+(4-2*sqrt(2.))*r;
    if(r<.175)continue;
    for(double f:{.9,.7,.55,.44}){
     if(h>1.6&&(f+2*r)<.85)continue;
     for(double j=.35; j+4*r+f+.35<m; j+=.1)for(int side:{1,-1}){
      P d{-t.y*side,t.x*side};
      auto u=w.l.a+t*j;
      vector<P> pts{w.l.a,u,u+t*r+d*r,u+t*r+d*(h-r),u+t*(2*r)+d*h,u+t*(2*r+f)+d*h,u+t*(3*r+f)+d*(h-r),u+t*(3*r+f)+d*r,u+t*(4*r+f),w.l.b};
      double score=abs(m*.5-(j+2*r+f*.5))*.05+(ratio==1?0:1)+h*.4+.24/f;
      if(score>best)continue;
      vector<Wire> temp;
      for(int i=1;i<pts.size();i++){
       L l{pts[i-1],pts[i]};
       if(l.len()<.00001)continue;
       if(i>1&&i<pts.size()-1){
        double gap=clearance(l,w.n,w.z);
        if(gap<.133){score=1e12;break;}
        score+=max(0.,.22-gap)*.75;
        for(int a=0;a<tracks.size();a++){
         auto &q=tracks[a];if(a!=k&&q.n==w.n&&q.z==w.z&&q.l.d(l)<.319){score=1e12;break;}
        }
       }
       temp.push_back({w.n,w.z,l,w.w});
      }
      if(score<best){best=score;index=k;result=temp;}
     }
    }
   }
  }
  cerr<<"match "<<n<<" target "<<target<<" seg "<<index<<" score "<<best<<endl;
  if(index>=0){
   tracks.erase(tracks.begin()+index);tracks.insert(tracks.end(),result.begin(),result.end());
   for(auto w:result)cerr<<w.n<<" "<<w.z<<" "<<w.l.a.x<<" "<<w.l.a.y<<" -> "<<w.l.b.x<<" "<<w.l.b.y<<endl;
  }
 };
 tune(99,99,usb1());
 tune(128,128,usb2());
 for(int i:{2,4,6})tune(241+i,240+i,gpdi(i));
 cerr<<"skew "<<usb1()<<" "<<usb2()<<" gpdi "<<gpdi(0)<<" "<<gpdi(2)<<" "<<gpdi(4)<<" "<<gpdi(6)<<endl;
 for(auto&w:tracks)
  out<<w.n<<" "<<w.z<<" "<<w.l.a.x<<" "<<w.l.a.y<<" "<<w.l.b.x<<" "<<w.l.b.y<<" "<<w.w<<"\\n";
}
'''
Path('tune.cpp').write_text(s)
