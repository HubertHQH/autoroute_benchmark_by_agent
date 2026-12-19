from pathlib import Path
s=Path('chain.cpp').read_text().split('int main(')[0]
Path('trans.cpp').write_text(s+Path('trans.inc').read_text())

