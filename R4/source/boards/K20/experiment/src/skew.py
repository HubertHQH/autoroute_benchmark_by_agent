from netstats import *
pairs=[(103,104),(105,106),(107,108),(109,110),(129,130),(138,152),(176,177),(191,203),(198,212),(208,221),(238,246),(318,319),(320,321),(322,323),(384,385),(392,393),(394,395),(396,397),(473,474)]
def report(name):
 d,v,l=stats(name);vert=collections.Counter()
 for line in open(name):
  n,x,y,a,u,w,b,*_=line.split()
  if a!=b:vert[int(n)]+=.24*abs(int(a)-int(b))
 for i,j in pairs:
  print(i,j,names[i].split('/')[-1],round(d[i],2),round(d[j],2),round(d[i]-d[j],2),round(d[i]-d[j]+vert[i]-vert[j],2),v[i],v[j])
if __name__=='__main__':report(sys.argv[1])
