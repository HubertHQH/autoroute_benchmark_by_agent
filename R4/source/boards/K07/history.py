from pathlib import Path
a=Path("004.cpp").read_text()
a=a.replace('int cur,pen;', 'int cur,pen,roundid,viaCost=400,maxnodes=200000,weight=14,turn=22;')
a=a.replace('victims.push_back(j);','''victims.push_back(j);
 if(roundid>0)d.hist+=min(70,6+roundid*2);''')
a=a.replace('max(dx,dy)*15+min(dx,dy)*6+(i/N!=b/N&&q.l!=2?340:0)','max(dx,dy)*weight+min(dx,dy)*(weight*41/100)+(i/N!=b/N&&q.l!=2?viaCost-20:0)').replace('2500:100000','2500:maxnodes').replace('c+360+','c+viaCost+').replace('cost+=22','cost+=turn')
a=a.replace('int main(){','int main(int argc,char**argv){if(argc>1)viaCost=atoi(argv[1]);if(argc>2)weight=atoi(argv[2]);if(argc>3)turn=atoi(argv[3]);if(argc>4)maxnodes=atoi(argv[4]);')
a=a.replace('r<20','r<50').replace('pen=r==0?100000:35+2*r;','roundid=r;pen=r==0?100000:35+r; if(r>=19)maxnodes=600000;')
Path('router.cpp').write_text(a)
