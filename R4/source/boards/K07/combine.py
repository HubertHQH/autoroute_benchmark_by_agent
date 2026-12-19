from pathlib import Path
a=Path('h1.cpp').read_text()
a=a.replace('L=3','L=4').replace('for(int n=1;n<500;n++){','''
 ifstream fix("fixed.txt");string record,pre;
 bool skip[500]={};
 while(getline(fix,record)){
 istringstream in(record);
 int n,k;double x,y,u,v,w;if(!(in>>n>>k>>x>>y>>u>>v>>w))continue;
 skip[n]=true;pre+=record+"\\n";
 if(k==-1)stamp(Pad{n,x,y,.45,.45,.225,.3,0,.2},2);
 else{
 int steps=1+int(hypot(x-u,y-v)*18);
 for(int i=0;i<=steps;i++)stamp(Pad{n,x+(u-x)*i/steps,y+(v-y)*i/steps,w,w,w/2,0,k,.2},1);
 }
 }
 for(int n=1;n<500;n++){if(skip[n])continue;''')
a=a.replace('ofstream("routes.txt")<<out.str()', 'ofstream("routes.txt")<<pre<<out.str()')
a=a.replace('if(prevp[i]!=-1&&i-prevp[i]!=d)cost+=turn;', '''if(prevp[i]!=-1&&i-prevp[i]!=d)cost+=turn;
 if(i/N==3)cost+=2;
 if(i/N==2)cost+=1;''')
Path('router.cpp').write_text(a)
