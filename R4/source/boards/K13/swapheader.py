from pathlib import Path
p=Path('swap.cpp')
s=p.read_text().replace('#define main improveMain','').replace('int main(int argc','int swapMain(int argc')
Path('swap.h').write_text(s)
