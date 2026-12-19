from board import *
lines=[]
def path(n,layer,width,*pts):
 for (x,y),(u,v) in zip(pts,pts[1:]):
  lines.append(f'{n} {layer} {x} {y} {u} {v} {width}')
def via(n,x,y):
 lines.append(f'{n} v {x} {y} {x} {y} 0.5')
for x,u in [(84,83.95),(85,85.05)]:
 path(83,'F',.2,(x,60.95),(x,61.65),(u,61.7),(u,62))
 via(83,u,62)
path(83,'B',.22,(83.95,62),(85.05,62))
path(84,'F',.2,(84.5,60.95),(84.5,62.45),(84.77,62.72))
path(84,'F',.2,(85.5,60.95),(85.5,61.65),(85.65,61.8),(85.65,62.27),(85.2,62.72),(84.77,62.72))
path(83,'F',.23,(83.95,62),(84.05,62.1),(84.05,62.7),(84.36,63.01),(84.36,103.5),(83.44,104.42),(83.44,109.34),(83.5,109.4))
path(84,'F',.23,(84.77,62.72),(84.77,103.6698),(83.85,104.5898),(83.85,109.08),(83.9,109.13),(83.9,109.4))
for n,x in [(83,83.5),(84,83.9)]:
 path(n,'F',.16,(x,109.4),(x,110.55))
Path('usb.txt').write_text('\n'.join(lines)+'\n')
for i,(n,name,ref,num,x,y,w,h,s,l,c,d,*_) in enumerate(P):
 if ref=='U6' and n not in [0,83,84] and w+h<1.5:
  dx,dy=(((1 if x>82 else -1),0) if w>h else (0,(1 if y>114 else -1)))
  path(n,'F',.16,(x,y),(x+dx*.65,y+dy*.65))
Path('test.txt').write_text('\n'.join(lines)+'\n')
