from jobs import *
power={9:'G',77:'D',143:'3',147:'1',144:'8',306:'2'}
bad=set(i for n,i,j,c,l in getjobs(10) if not l)
def draw():
 grid=[[' ']*107 for _ in range(110)]
 for i,p in enumerate(pads):
  x,y=round((float(p[1])-170.5)*4),round((float(p[2])-77)*4)
  if 0<=x<107 and 0<=y<110 and p[12]=='U15':grid[y][x]='X' if i in bad else power.get(int(p[0]),'.')
 for s in open('fixed.txt'):
  n,l,x,y,X,Y,w=s.split()
  if l!='0':continue
  x,y=round((float(x)-170.5)*4),round((float(y)-77)*4)
  if 0<=x<107 and 0<=y<110:grid[y][x]='o'
 for y,line in enumerate(grid):
  if any(v!=' ' for v in line):print('%6.2f'%(77+y/4),''.join(line))
draw()
