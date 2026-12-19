Path locks;
bool trunk(int i){
 auto &e=edges[i];return e.net()==2&&pads[e.i].y==1585;
}
void pci_setup(){
 for(int z=0;z<=2;z++)for(int y=1555;y<1630;y++)for(int x=940;x<1740;x++){
 cell[x+y*W+z*L].obs=-1;
 }
 for(P p:pads)if(p.y==1585&&p.x>940&&p.x<1740&&p.n>0){
 int z=p.l-1;
 for(int y=1555;y<=1585;y++)for(int x=p.x-1;x<=p.x+1;x++)
 cell[x+y*W+z*L].obs=p.n;
 if(p.n!=2)continue;
 int k=p.x+1543*W;
 locks.push_back(k+V);
 for(int d:st10)mark(cell[k+V+d].obs,-1);
 for(int d:st7)for(int j=0;j<3;j++)mark(cell[k+j*L+d].obs,2);
 for(int y=1543;y<=1585;y++){
 k=p.x+y*W;
 for(int t=-4;t<=4;t++)mark(cell[k+z*L+t].obs,2);
 }
 }
 for(int x=1207;x<=1626;x++){
 for(int y=1538;y<1549;y++)mark(cell[x+y*W+2*L].obs,2);
 for(int y=1534;y<1554;y++)mark(cell[x+y*W+V].obs,-1);
 }
 for(int i:same[2])if(trunk(i)){
 auto &e=edges[i];occupy(e.path,-1);
 int k=pads[e.i].pos()+(pads[e.i].l-1)*L;
 e.path={k};occupy(e.path,1);
 }
}
void pci_output(const string& name){
 FILE *f=fopen(name.c_str(),"a");
 fprintf(f,"2 3 1207 1543 1626 1543\n");
 for(P p:pads)if(p.y==1585&&p.n==2){
 fprintf(f,"2 2 %d 1543 0 0\n2 %d %d 1543 %d 1585\n",p.x,p.l-1,p.x,p.x);
 }
 fclose(f);
}
void invalidate(){
 for(int i=0;i<edges.size();i++){
 auto &e=edges[i];
 if(trunk(i))continue;
 for(int k:e.path)if(cell[k].obs&&cell[k].obs!=e.net()){
 printf("reassign %d net %d\n",i,e.net());
 occupy(e.path,-1);e.path.clear();break;
 }
 }
}

