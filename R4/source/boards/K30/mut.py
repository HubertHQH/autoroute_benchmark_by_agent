from pathlib import Path
s=Path('smooth.cpp').read_text().split('void optPass')[0]
s=s.replace('int rad=20;', 'int soft=0,room=0;')
s=s.replace('int old=value(e);','int old=value(e)+room;')
s=s.replace('&&v.own>=0&&!v.occ','&&v.own>=0&&(soft||!v.occ)').replace('int vc=v.own?1:viaCost;', 'int vc=(v.own?1:viaCost)+(v.occ?soft*4:0);')
s=s.replace('||T[q].occ)continue;\n push(q,c+coststep(p,q,par),p);','||(!soft&&T[q].occ))continue;\n push(q,c+coststep(p,q,par)+(T[q].occ?soft:0),p);')
Path('local.h').write_text(s)
