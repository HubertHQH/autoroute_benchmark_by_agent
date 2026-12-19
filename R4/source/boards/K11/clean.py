from stats import *
skip={25,31,108,110,112,114,403,535,536,537,538,540,541,542,543,544,582,584,587,594,863,867,871,961,969,1015,1017,1023,920,943,938,306,314,321,245,191,944,159,163}
def clean(f,t,keep=()):
 with open(t,'w') as out:
  for l in open(f):
   n,x,y,z,u,v,w,a,b=l.split()
   if int(n)==32 and int(a) in skip and int(a) not in keep:continue
   print(l.strip(),file=out)
if __name__=='__main__':clean('pair.txt','clean.txt',set(map(int,sys.argv[1:])))
