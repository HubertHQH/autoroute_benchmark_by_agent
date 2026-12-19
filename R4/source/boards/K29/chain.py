from pathlib import Path
s=Path('opt.cpp').read_text().split('int main(')[0]
s=s.replace('for(auto &e:E){f>>e.a>>e.b>>len;assert(f);','E.clear(); int a,b; while(f>>a>>b>>len){E.push_back({a,b,0});auto &e=E.back();')
s=s.replace('int tx=xx(b.i),ty=yy(b.i)','int tx=xx(tree[B][0]),ty=yy(tree[B][0])')
Path('chain.cpp').write_text(s+Path('chain.inc').read_text())

