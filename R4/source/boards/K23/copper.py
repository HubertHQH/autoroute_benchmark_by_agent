from pathlib import Path
s=Path('widen.cpp').read_text().replace(' ofstream out(argv[2]);',r'''
 vector<Line> result;
 for(auto&a:lines){
   auto diff=a.b-a.a;
   double d=diff.len();
   int n=a.n;
   bool eligible=mainpower.count(n)||n==99||n==87;
   if(!eligible||a.z==8||a.z==4||a.z==3||d<1.9||a.w>=goal(n,a.z)-.05){
    result.push_back(a);continue;
   }
   int steps=max(2,int(d/.42));
   vector<double> widths(steps,a.w);
   int mask=1<<a.z;
   for(int j=0;j<steps;j++){
    Ob item(n,mask,a.a+diff*(double(j)/steps),a.a+diff*(double(j+1)/steps),a.w/2);
    double radius=min({goal(n,a.z)/2,item.l-29.75-.401,149.75-item.u-.401,item.t-68.75-.401,128.75-item.v-.401});
    for(auto&ob:all){
     if(!(mask&ob.mask)||ob.n==n)continue;
     double buffer=radius+ob.r+.505;
     if(item.u<ob.l-buffer||item.l>ob.u+buffer||item.t>ob.v+buffer||item.v<ob.t-buffer)continue;
     double gap=clearance(n,ob.n,!ob.box&&!ob.via);
     radius=min(radius,ob.near(item.a,item.b)-gap-.002);
     if(radius<a.w*.5+.028)break;
    }
    for(double wid:{.8,.5,.4,.3,.25,.20}){
     if(wid<=2*radius&&wid>=a.w+.045){widths[j]=wid;break;}
    }
   }
   for(int j=0;j<steps;j++){
    widths[j]=min(widths[j],max(j?widths[j-1]:a.w,j+1<steps?widths[j+1]:a.w));
   }
   for(int j=0;j<steps;){
    int u=j+1;
    while(u<steps&&widths[u]==widths[j])u++;
    Pt p=a.a+diff*(double(j)/steps),q=a.a+diff*(double(u)/steps);
    result.push_back({n,a.z,p,q,widths[j],0});
    if(widths[j]>a.w)all.emplace_back(n,mask,p,q,widths[j]*.5);
    j=u;
   }
 }
 lines.swap(result);
 ofstream out(argv[2]);''')
Path('copper.cpp').write_text(s)
