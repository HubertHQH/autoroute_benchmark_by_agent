from pathlib import Path
p=Path('run.py')
s=p.read_text().replace(" with open(name+'.in','w')",''' for n in (28,30,31,32,35,37,38,39):
  x,y=P[n][0][:2]
  X=61.7 if x<65 else 178.3
  Y=round((y+P[n][1][1])/2,1)
  T.extend([(n,0,.16,x,Y,X,Y),(n,4,.6858,X,Y,X,Y)])
 for x,X in [(62.463,61.8),(177.537,178.2)]:
  T.extend([(2,0,.2032,x,167.05,X,167.7),(2,4,.6858,X,167.7,X,167.7)])
 with open(name+'.in','w')''')
p.write_text(s)
