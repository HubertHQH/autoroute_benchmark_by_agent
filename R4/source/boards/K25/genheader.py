s=open('second.cpp').read().split('void block(')[0].replace('S=W*H,L=4','S=W*H,L=5').replace('ifstream f("data")','ifstream f("d2")').replace('if(n<9000','if(n>0&&n<9000').replace('pads[n].push_back(p);','pads[n].push_back(p);\n n=abs(n);').replace('t<.177','t<.171')
s=s.replace('if(n<=2){for(int a:v) jobs.emplace_back(330,n,a,-1);continue;}','''if(n<=2){
 for(int i=0;i<v.size();i++){
 int a=v[i],b=-1,ds=208;
 for(int j=0;j<i;j++)if(v[j]/S==a/S&&dist(a,v[j])<ds)b=v[j],ds=dist(a,b);
 jobs.emplace_back(b==-1?330:ds,n,a,b);
 }continue;}''')
open('base.h','w').write(s)
