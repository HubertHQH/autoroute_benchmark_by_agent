from plane import *
def nognd(src,dst):
 with open(dst,'w') as out:
  for row in open(src):
   n,z,a,b,c,d,w=map(float,row.split())
   if n!=100 or d>134:
    if n==100:row=f'100 1 {a} 132.1 {c} 135.4 .5\n'
    out.write(row)
if __name__=='__main__':
 nognd(sys.argv[1],'testno')
 writeboard('testno',ground(gap=.254,minimum=.2))
 drc('no')
 for u in json.load(open('no.json',encoding='utf8'))['unconnected_items']:print([v['description'] for v in u['items']])
