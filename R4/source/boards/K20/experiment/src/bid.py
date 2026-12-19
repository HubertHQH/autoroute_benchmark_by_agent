s=open('neg.cpp').read()
s=s.replace('int limit=ground?7000','int limit=ground?30000')
s=s.replace('auto add=[&]', '''int nearX[2]={farX[0],farX[1]},nearY[2]={farY[0],farY[1]},nearL[2]={-1,-1};
 int prog[2]={},mdist[2]={999999,999999};
 auto approx=[](int x,int y){return 10*max(x,y)+4*min(x,y);};
 int orig=approx(abs(farX[0]-farX[1]),abs(farY[0]-farY[1]));
 auto add=[&]''')
s=s.replace('int dx=abs(farX[k]-u%W),dy=abs(farY[k]-u%S/W);','int dx=abs(nearX[k]-u%W),dy=abs(nearY[k]-u%S/W);')
s=s.replace('int h=ground?0:(max(dx,dy)*hfactor+min(dx,dy)*(hfactor*4/10)+((fm[k]&(u/S==0?1:u/S==5?2:0))||fm[k]==3?0:viaCost));','''int h=ground?0:((approx(dx,dy)+prog[k]*7/10)*hfactor/10+(nearL[k]<0?((fm[k]&(u/S==0?1:u/S==5?2:0))||fm[k]==3?0:viaCost/2):(nearL[k]==u/S?0:viaCost*3/4)));''')
s=s.replace('int dir=pr','''if(!ground){
 int dd=approx(abs(farX[k]-u%W),abs(farY[k]-p/W));
 if(dd<mdist[k]){
 mdist[k]=dd;int z=k^1;
 nearX[z]=u%W;nearY[z]=p/W;nearL[z]=l;prog[z]=orig-dd;}}
 int dir=pr''')
s=s.replace('penalty=12+iter*5;', '''penalty=min(900,55+iter*12);
 hard=iter==0;cap=iter==0?30000:45000;
 if(iter==0)stable_sort(order.begin(),order.end(),[](int i,int j){return jobs[i].front()<jobs[j].front();});''')
s=s.replace('hfactor=iter==0?13:13+rng()%4;', 'hfactor=iter==0?16:13+rng()%4;')
s=s.replace('int am=iter<10?6:12;', 'int am=iter<10?11:21;')
s=s.replace('for(int i:bad)stamp(T[i],-1);','for(int i:bad)stamp(T[i],-1);')
open('bid.cpp','w').write(s)
