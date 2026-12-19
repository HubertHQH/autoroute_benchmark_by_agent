import sys
a,b,u,v=map(float,sys.argv[1:5])
for line in open('pads.txt'):
 t=line.split()
 if a<=float(t[3])<=u and b<=float(t[4])<=v and (t[11]=='0' or float(t[9]) or len(sys.argv)>5):
  print(f"{t[0]} {t[1]}-{t[2]} {float(t[3]):.3f} {float(t[4]):.3f} {t[5]} {t[6]} {t[11]}")
