import sys
from run import *
for line in open(sys.argv[1]):
 n,a,b=map(int,line.split())
 print(N[n],xy(a),a//S,xy(b) if b>=0 else '',b//S)
