#define main oldmain
#include "pj2.cpp"
#undef main
int main(int argc,char**argv){
 init();masks();loadAll(argv[1]);Join J;
 for(int n=1;n<=2;n++){
 J.plane(n);
 vector<int>sizes(J.dsu.size());
 long long all=0,active=0,freecount=0;
 for(int i=0;i<ZS;i++){
 if(reg[i]==-1)continue;freecount++;
 if(reg[i]<1)continue;
 active++;
 sizes[reg[i]]++;
 }
 sort(sizes.rbegin(),sizes.rend());
 printf("net %d groups %d active %.1f%% all %.1f%% largest %.1f%% ",n,J.count(),active*zg*zg/840.,freecount*zg*zg/840.,100.*sizes[0]/active);
 for(int i=0;i<6;i++)printf("%.0f ",sizes[i]*zg*zg);puts("");
 }
 return 0;
}
