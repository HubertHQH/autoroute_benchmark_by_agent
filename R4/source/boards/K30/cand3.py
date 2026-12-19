import subprocess,sys,json,time
def run(*args):
 subprocess.run(args,check=True)
def stage(name,board=None):
 n=name+'p'
 print('start',name,json.load(open('feedback/clock.json')),flush=True)
 run('.\\pair.exe',name,n)
 run(sys.executable,'tree2.py',n)
 run(sys.executable,'finish2.py',n+'.tree',n+'.f')
 run(sys.executable,'corners.py',n+'.f')
 run(sys.executable,'width.py',n+'.f',n+'.w')
 run(sys.executable,'rail.py',n+'.w',n+'.r')
 run(sys.executable,'profile_routes.py',n+'.r')
 run('.\\area.exe',n)
 if board:run(sys.executable,'mk.py',n+'.r',board)
 print('finish',json.load(open('feedback/clock.json')),flush=True)
if __name__=='__main__':stage(*sys.argv[1:])
