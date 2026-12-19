import sys,subprocess
from plane import *
name=sys.argv[1]
tag=name+'g'
def run(*args):
 subprocess.run(args,check=True)
run('earth.exe',name,name+'c')
Path('test.kicad_pcb').write_text(build(name+'c.txt'),encoding='utf8')
run(str(Path(cli).with_name('python.exe')),'ground.py')
run('earth.exe',name,tag,'g')
s=build(tag+'.txt')
v=check(s,tag)
if len(sys.argv)>2 and len(v)==43:submit(s,int(sys.argv[2]))
