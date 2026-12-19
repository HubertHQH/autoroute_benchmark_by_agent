s=open('second.cpp').read().replace('S=W*H,L=4','S=W*H,L=5').replace('dist(p,b)*17/10','dist(p,b)*15/10').replace('g+430','g+340+(q/S==4?500:0)').replace('int z=g+(k<4?10:14)', '''int l=p/S;
 int z=g+(k<4?10:14)+(l==4?6:l==2?(k<2?0:k<4?5:1):l==3?(k<2?5:k<4?0:1):1)''').replace('t<.177','t<.158')
s=s.replace('int main(','''int main(''').replace('init();int count','''init();
 for(auto &job:jobs){
 auto &[d,n,a,b]=job;
 if(d>1600&&d<8000){
 int x=X(a);int y=Y(a);
 if(x>=880&&x<=1150&&y>=450&&y<=722&&a/S==0)d=d/3+1050;
 }
 }
 sort(jobs.begin(),jobs.end());
 int count''')
open('third.cpp','w').write(s)
