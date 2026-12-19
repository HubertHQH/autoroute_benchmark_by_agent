#define LIB
#include "local.cpp"
int main(){
setup();masks();
for(double y=57.45;y<59.65;y+=.081){
 cout<<Y(idx(139,y))<<" ";
 for(double x=137.05;x<141.2;x+=.081){
 int p=idx(x,y);
 string c="#";
 if(!block[p])c=" ";
 else if(block[p]==219||block[p]==220)c="X";
 else if(block[p]==242)c="a";
 else if(block[p]==248)c="b";
 if(!via[p])c=".";
 else if(via[p]==242)c="A";
 else if(via[p]==248)c="B";
 else if(via[p]==2)c="G";
 else if(via[p]==219||via[p]==220)c="?";
 cout<<c;
 }
 cout<<endl;
}
}
