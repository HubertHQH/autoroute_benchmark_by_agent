from plane import *
def fit(data):
 p=data.splitlines()
 def lines(n,pts):
  return [f"{n} {x} {y} 0 {a} {b} 0" for (x,y),(a,b) in zip(pts,pts[1:])]
 def sub(n,start,end,pts):
  i=next(j for j,s in enumerate(p) if s.startswith(f'{n} {start} 0 '))
  k=next(j for j,s in enumerate(p) if j>=i and s.endswith(f' 0 {end} 0'))
  p[i:k+1]=lines(n,pts)
 sub(219,'137.654 58.669','139.436 59.074',[(137.654,58.669),(138.840857,58.669),(139.05,58.7422),(139.3818,59.074),(139.436,59.074)])
 sub(242,'138.464 58.183','140.246 58.507',[(138.464,58.183),(138.707,58.426),(138.826571,58.426),(139.058,58.507),(140.246,58.507)])
 return '\n'.join(p)+'\n'
def validate(tag,number=None):
 s=build(tag+'.txt')
 v=check(s,tag)
 j=json.load(open(tag+'.json',encoding='utf8'))
 if number and len(v)==43 and not j['unconnected_items']:submit(s,int(number))
if __name__=='__main__':
 tag=sys.argv[1]
 Path(tag+'fit.txt').write_text(fit(Path(tag+'.txt').read_text()))
 validate(tag+'fit',sys.argv[2] if len(sys.argv)>2 else None)

