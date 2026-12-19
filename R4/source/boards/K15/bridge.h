int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n;
 loadstate(argv[1]);
 ofstream f("stitch");
 for(int t=1;t<=id;t++)if(net[t]==4)for(int v:res[t].vias){
  for(int d:D)for(int l:{0,2,1,3}){
    for(int j=1;j<=70;j++){
      int i=v+j*d,k=i+l*S;
      if(!ok(tr[k],4)||block(k,4))break;
      if(ok(vi[i],4)&&!block(N+i,4))f<<X(v)<<" "<<Y(v)<<" "<<l<<" "<<X(i)<<" "<<Y(i)<<"\n";
    }
  }
 }
}
