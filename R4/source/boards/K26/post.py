from pathlib import Path
import prep,trim,subprocess,sys
def run(*args):subprocess.run(args,check=True)
p=Path('fpow.txt').read_text()
base=Path('fixed4.txt').read_text()
t=Path('tuned.txt').read_text()
assert t.startswith(base)
Path('tmix.txt').write_text(p+t[len(base):]+Path('locks.txt').read_text())
prep.prepare('tmix.txt','tprep.txt')
run('.\\through.exe','tprep.txt','tthru.txt')
trim.trim('tthru.txt','tclean.txt')
run('.\\polish.exe','tclean.txt','submit14.txt')
run('.\\audit.exe','submit14.txt')
