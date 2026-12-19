import sys,subprocess
from exact import *
name=sys.argv[1]
tag=name+'g'
def run(*args):
 subprocess.run(args,check=True)
run('earth.exe',name,name+'c')
def refine(fname):
 a=Path(fname+'.txt')
 a.write_text(fit(a.read_text()))
refine(name+'c')
Path('test.kicad_pcb').write_text(build(name+'c.txt'),encoding='utf8')
run(str(Path(cli).with_name('python.exe')),'ground.py')
run('earth.exe',name,tag,'g')
refine(tag)
s=build(tag+'.txt')
v=check(s,tag)
if len(sys.argv)>2 and len(v)==43 and not json.load(open(tag+'.json',encoding='utf8'))['unconnected_items']:submit(s,int(sys.argv[2]))
