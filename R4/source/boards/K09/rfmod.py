from pathlib import Path
p=Path('fixed.py')
s=p.read_text().replace('path(n,(x,y),(X-d*(abs(y-Y)+.55),y),(X-d*.55,Y),w=.381)\n  path(n,(X-d*.55,Y),(X,Y),w=.254)','''sign=1 if Y>y else -1
  path(n,(x,y),(X-d*(abs(y-Y)-.85),y),(X-d*.85,Y-sign*1.7),(X-d*.85,Y-sign*.85),(X,Y))''')
s=s.replace('(154.0,130.5625)','(153.675,130.5625)').replace('(153.3,131.2625)','(153.3,130.9375)').replace('  path(n,(x,y),(X-d*abs(Y-y),y),(X,Y),w=.1778)','''  if n==32:path(n,(x,y),(84.5,y),(X,y-(X-84.5)),(X,Y),w=.1778)
  elif n==28:path(n,(x,y),(84.55,y),(X,y+(X-84.55)),(X,Y),w=.1778)
  else:path(n,(x,y),(X-d*abs(Y-y),y),(X,Y),w=.1778)''')
p.write_text(s)
