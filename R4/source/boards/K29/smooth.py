from pathlib import Path
s=Path("chain.cpp").read_text().split('int main(')[0]
s=s.replace('min(M-1,a.f/3)','min(M-1,a.f)')
Path("smooth.cpp").write_text(s+Path("smooth.inc").read_text())
