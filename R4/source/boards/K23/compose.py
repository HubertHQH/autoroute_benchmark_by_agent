from prep import *
def compose(src,bridges):
 result=list(fix310(lines(read(src))))
 for f in bridges:result.extend(lines(read(f)))
 return result
if __name__=='__main__':
 routes=compose(sys.argv[2],sys.argv[3:])
 open(sys.argv[1]+'.txt','w').write('\n'.join(routes)+'\n')
 pcb.write(routes)
 if sys.argv[1].isdigit():pcb.submit(sys.argv[1])
