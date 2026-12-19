s=open("simple.cpp").read().replace('if(search(p,q,false).empty())','if(search(p,q,false).empty() && search(q,p,false).empty())').replace('10000:100000','10000:165000').replace('used[b]=1;edges.push_back({best,n,a,b});','''used[b]=1;
   if(n==43||n>=519&&n<=527||n==498)best*=.14;
   if(n==8||n==9||n==14||n==19||n==208||n==210||n==213||n==21)best*=.3;
   edges.push_back({best,n,a,b});''')
open('early.cpp','w').write(s)
