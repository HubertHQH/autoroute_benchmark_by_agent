#include <unordered_map>
#include <cstdio>
short area3[M],area4[M];
int planes[1000];
bool planeHere(int n,int c){
 return n==5||n==459||area3[c]==n||area4[c]==n;
}
void loadplanes(){
 planes[5]=1;planes[459]=6;
 ifstream in("planes.txt");
 string line;
 while(getline(in,line)){
  if(line.empty()||line[0]=='#')continue;
  istringstream s(line);
  int l,n;s>>l>>n;planes[n]=l;
  double x,y;
  vector<pair<double,double>> poly;
  while(s>>x>>y)poly.push_back({x,y});
  auto *area=l==3?area3:area4;
  for(int j=0;j<H;j++){
   double y0=fy(j*W);vector<double> cross;
   auto [r,t]=poly.back();
   for(auto [a,b]:poly){
    if((b>y0)!=(t>y0))cross.push_back(a+(y0-b)*(r-a)/(t-b));
    r=a;t=b;
   }
   sort(cross.begin(),cross.end());
   for(int k=0;k<cross.size();k+=2){
    int left=cell(cross[k],y0),right=cell(cross[k+1],y0);
    for(int i=left;i<=right;i++){
     if(area[i]){cout<<"overlap "<<fx(i)<<" "<<fy(i)<<endl;exit(20);}
     area[i]=n;
    }
   }
  }
 }
 for(auto *area:{area3,area4}){
  vi rim;
  for(int i=3*W;i<M-3*W;i++)if(area[i]){
   for(int d:dirs)if(!area[i+3*d]){rim.push_back(i);break;}
  }
  for(int c:rim)area[c]=0;
 }
 for(auto &kv:pads)if(planes[kv.first])for(auto &p:kv.second)if(p.drill&&!planeHere(p.n,p.c))cout<<"PTH outside "<<p.n<<" "<<p.r<<endl;
}
