from pathlib import Path
p=Path('r.cpp')
s=Path('r2.cpp').read_text().replace('int main(){','int main(int argc,char**argv){ vv=atoi(argv[1]); pen=atoi(argv[2]);').replace('void mst(){','int vv,pen;void mst(){').replace('depth(e.u)*110','depth(e.u)*pen').replace('600+(e.d-500)*.36','850+(e.d-500)*.32')
s=s.replace('z==1?2:z==2?1:0','z==1?3:z==2?1:0').replace('?2:190','?2:vv+(abs(x(i)-444)<80&&abs(y(i)-264)<80?120:0)').replace('dist(i,T)*14','dist(i,T)*12')
s=s.replace('  bool vv=', '  bool okvia=').replace('plane?vv:', 'plane?okvia:').replace('!plane&&vv','!plane&&okvia')
p.write_text(s)
