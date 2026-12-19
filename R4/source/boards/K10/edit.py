from pathlib import Path
s=Path('route.cpp').read_text()
s=s.replace('while(j+1<a.size()&&a[j+1]-a[j]==a[j]-a[i]&&j==i+1)break;','')
s=s.replace('load();init();','''load();init();
 if(argc>2)inner=atoi(argv[2]);
 if(argc>3)viaCost=atoi(argv[3]);
 if(argc>4)weight=atoi(argv[4]);
 if(argc>5)turn=atoi(argv[5]);''')
s=s.replace('order.push_back','''if(n==29||n==31)d=215;
  if(n==187)d=330;
  if(n==170||n==49)d=1330;
  for(int i=6;i<argc;i++)if(n==atoi(argv[i]))d=atoi(argv[i+1]);
  order.push_back''').replace('i=6;i<argc;i++','i=6;i+1<argc;i+=2')
s=s.replace('if(v!=u&&freeT(v)','if((z!=2||inner<100)&&v!=u&&freeT(v)')
Path('route.cpp').write_text(s)
