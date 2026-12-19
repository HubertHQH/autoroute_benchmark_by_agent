from test import *
src,key=sys.argv[1:3]
if not Path(src+'.poly').exists():
 subprocess.run([str(Path(cli).with_name("python.exe")),'fill.py',src],check=True)
with open(key+'.bridge','w') as f:subprocess.run(['bridge.exe',src,key]+sys.argv[3:],stderr=f,check=True)
drc(key+'.tr',key)
