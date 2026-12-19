from verify import *
def best(fn):
 L=Path(fn+'.run').read_text().strip().splitlines()
 l=min(L,key=lambda l:int(l.split()[-1]))
 print(l)
 return fn+l.split()[0]
if __name__=='__main__':
 f=best(sys.argv[1])
 print(f,Path(f+'.log').read_text()[:500]);Path(f+'.plane').touch()
 verify(f)
