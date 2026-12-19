from pathlib import Path
s=Path('neg.cpp').read_text()
s=s[:s.index('int main(')]
s=s.replace('int tx=xx(b.i),ty=yy(b.i);',r'''int tx=xx(b.i),ty=yy(b.i),xmin=tx,xmax=tx,ymin=ty,ymax=ty;
 for(int i:tree[B]){xmin=min(xmin,xx(i));ymin=min(ymin,yy(i));xmax=max(xmax,xx(i));ymax=max(ymax,yy(i));}
 auto estimate=[=](int v){int x=xx(v),y=yy(v);return oct(max(0,max(x-xmax,xmin-x)),max(0,max(y-ymax,ymin-y)));};''').replace('dist(i,b.i)*weight','estimate(i)*weight').replace('oct(abs(xx(v)-tx),abs(yy(v)-ty))','estimate(v)')
s=s.replace('bool locked(int k){return nets[k].size()>=15;}','bool locked(int k){return false;}')
s=s.replace('<=!p.smd','<2-p.smd')
s+=Path('quality.inc').read_text()
Path('opt.cpp').write_text(s)

