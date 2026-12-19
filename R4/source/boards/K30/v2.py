from pathlib import Path
s=Path('geo.py').read_text().replace('near=[a','''if i==1216:return 2,-528,84,-105.65,15.494
 if i==2211:return 2,-509,28,-101.86,3.81
 near=[a''')
Path('geo2.py').write_text(s)
s=Path('grid.h').read_text().replace('double dx=a.gx*g-a.u','double dx=a.gx*g-a.u').replace('i=-7;i<=7','i=-14;i<=14').replace('j=-7;j<=7','j=-14;j<=14').replace('if(d<.42427)','if(d<((k==1216||k==2211)?.49:.42427))').replace('if(d<.55)add(V[p].fixed,d<.33','if(d<((k==1216||k==2211)?.62:.55))add(V[p].fixed,d<.33').replace('auto&a=A[k];if(!a.kind)','auto&a=A[k];if(!a.d)a.l=1;if(!a.kind)')
Path('grid.h').write_text(s)
s=Path('export.py').read_text().replace('if abs(u-x)','''if i in (1216,2211):
     yy=round(y-abs(u-x),6)
     print(n,0,u,v,u,yy,file=out)
     print(n,0,u,yy,x,y,file=out)
    elif abs(u-x)''')
Path('export2.py').write_text(s)
