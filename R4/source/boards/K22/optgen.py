from plan import *
ids={int(row.split()[0]):int(row.split()[1]) for row in open('jobs')}
pairs={}
d=results('bestpower')
for i,n in ids.items():
 if 'diff' in classes[n] and nets[n].endswith(('_P','_N')):
  m=codes.get(nets[n][:-1]+('P' if nets[n][-1]=='N' else 'N'))
  for j,k in ids.items():
   if m==k and (sum(hypot(t[2]-t[4],t[3]-t[5]) for t in d[j])>3)==(sum(hypot(t[2]-t[4],t[3]-t[5]) for t in d[i])>3):
    pairs[i]=j
with open('paired','w') as f:
 for i,j in pairs.items():print(i,j,file=f)
s=open('rework.cpp').read().split('int main(')[0]
s=s.replace('int counts=0;', '''int counts=0;
int bend=25,outer=0,attract=0,fav=0,extra=0,wide=0;
unsigned char pd[N];''')
s=s.replace('+(z<2?1:0)','+(z<2?outer:0)+(attract?attract*pd[b]/8:0)+(wide&& !ok(bl[wide][b],n)?extra:0)')
s=s.replace('cost+=19','cost+=bend').replace('cost+=32','cost+=58')
s=s.replace('min(1200,first/4+60)','min(6500,first/2+120)')
s=s.replace('int h=metric(i,tar)*fac/10','int h=metric(i,tar)*fac/10')
s=s.replace('if(meet<0)return false;','if(meet<0)return false;')
s+=open('optpart.inc').read()
open('opt.cpp','w').write(s)
