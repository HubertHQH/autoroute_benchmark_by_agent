from wtest import *
name=sys.argv[1]
runlog=open(name+'.out','w')
subprocess.run([sys.executable,'refine.py',name],stdout=runlog,stderr=runlog,check=True)
subprocess.run(['widths.exe',name+'g.txt',name+'w.txt'],stdout=runlog,stderr=runlog,check=True)
def test(tag):
 v=check(build(tag+'.txt'),tag)
 j=json.load(open(tag+'.json',encoding='utf8'))
 return len(v)==43 and not j['unconnected_items']
def main():
 for k,r in enumerate((0,4.5,7,11,16)):
  tag=name+'w'
  if r:
   tag+=str(k)
   limitarea(name+'w',tag,[(146.078,69.685)],r)
  if test(tag):
   print('success',tag)
   if len(sys.argv)>2:submit(build(tag+'.txt'),int(sys.argv[2]))
   break
main()
