s=open('emit.py').read().replace('from parse import *','from parse import *\nfrom planes import zones').replace('zone(426,4),zone(425,3)]','*[zone(n,l,p) for n,(l,p) in zones.items()]]')
open('write.py','w').write(s)
s=open('fourth.cpp').read().split('void paint')[0]
s=s.replace('if(dd<a.c+.064+.014','if(dd<sqrt(sq(a.r+a.c+.0636)+.005)-a.r').replace('if(dd<.225+a.c+.001','if(dd<.2249+a.c').replace('dx<=a.w-.032&&dy<=a.h-.032','dx<=a.w-.045&&dy<=a.h-.045')
s+=open('quick.cpp').read().split('int dist')[0][-0:0]
s+='int dist'+open('quick.cpp').read().split('int dist')[1].split('int cost')[0]
s+='struct State'+open('quick.cpp').read().split('struct State')[1].split('ofstream out')[0]
open('base.h','w').write(s)
