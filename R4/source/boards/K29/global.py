from pathlib import Path
s=Path('opt.cpp').read_text().split('int main(')[0]
s=s.replace('bool locked(int k){return false;}','bool locked(int k){return nets[k].size()>16;}')
Path('global.cpp').write_text(s+Path('global.inc').read_text())

