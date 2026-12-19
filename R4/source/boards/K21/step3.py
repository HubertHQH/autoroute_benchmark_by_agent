s=open('second.cpp').read().replace('struct Task',open('bidi.inc').read()+'\nstruct Task')
s=s.replace('if(route(a,b,b<0?25000:40000)||b>=0&&route(b,a,50000))','if(b<0?route(a,b,25000):bidi(a,b,150000))').replace('r2.txt','r3.txt').replace('f2.txt','f3.txt')
s=s.replace('weight=19,vcost=365','weight=16,vcost=420')
open('third.cpp','w').write(s)
