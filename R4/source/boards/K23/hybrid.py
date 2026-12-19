from pathlib import Path
s=Path("bucket.cpp").read_text()
s=s.replace("int main(int argc,char**argv){","int oldmain(int argc,char**argv){")
s=s.replace("e.j<0?19000:105000","e.j<0?20000:310000")
s=s.replace("lost?capsoft:(rng()%4==0?60000:12500)","lost?650000:(rng()%5==0?75000:12000)")
s=s.replace('int m=8+rng()%37;', 'int m=7+rng()%28;')
Path('hybrid.h').write_text(s)
