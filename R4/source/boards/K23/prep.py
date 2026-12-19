from clean import *
def fix310(f):
 for l in f:
  if l.startswith('310 8 74.916667 109.250000'):
   yield "310 8 74.95 109.26 0 0 .45"
  else:yield l
if __name__=='__main__':
 pcb.write(fix310(lines(read(sys.argv[1]))))
