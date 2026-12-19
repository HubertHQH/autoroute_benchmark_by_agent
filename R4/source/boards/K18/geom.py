from pathlib import Path
s=Path('size.cpp').read_text().split(' int first=obs2.size();')[0]
Path('geom.h').write_text(s.replace('int main(int argc,char **argv)','void loadCopper()')+'}\n')
