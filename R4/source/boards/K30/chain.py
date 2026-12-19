from pathlib import Path
s=Path('re_local.h').read_text().replace('(soft||!v.occ)','(!v.occ||soft&&!v.hist)').replace('(!soft&&T[q].occ)','((!soft||T[q].hist)&&T[q].occ)').replace('if(bynet[n].size()>=2&&hc==0)','if(bynet[n].size()>=2&&hc==0&&radius>=17)').replace('if(T[p].own&&T[q].own)return 0;', 'if(T[p].own&&T[q].own)return 0;')
Path('ch_local.h').write_text(s)
s=Path('reuse.cpp').read_text().replace('re_local.h','ch_local.h')
s=s[:s.index('void pick(')]+Path('ch_part.txt').read_text()+s[s.index('int main('):]
s=s.replace('for(int k:ord)pick','for(int k:ord)pick').replace('int(v.size()));return 1;', 'int(v.size()));return 1;')
Path('chain.cpp').write_text(s)
