bool area(int n,int k){
 P p=pos(k);double x=p.x,y=p.y;
 if(n==6)return y>=97.4||(x>=120.9)||(y<69.7&&x>=117.5)||(y>94.9&&x>116.3);
 if(n==15)return (x<116.2&&y<59.1)||(x<119.5&&y>=71&&y<93.5&&x>=116.05)||(x>100.8&&x<116&&y<74.1)||(x<=115&&y>89.8&&y<95.9);
 if(n==23)return x<69.5||(x<=80.5&&y>x+10.4);
 if(n==51)return x<=101.5&&y<=73.6;
 if(n==3)return x>=102.8||y>=74.9;
 if(n==16)return x>70.8&&(y<x+8.4||x>81.8);
 if(n==13)return x<115&&y>=60.2&&y<88.5&&(x<99.5||y>75.4);
 return true;
}
