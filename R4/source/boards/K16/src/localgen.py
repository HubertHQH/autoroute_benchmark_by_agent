from pathlib import Path
s=Path('shorten.cpp').read_text().split('int optimize')[0]
s=s.replace('vector<int> hard(','''int rigid[N+S],toll;
vector<int> hard(''').replace('if(occ[v]||','if(rigid[v]||(occ[v]&&!toll)||').replace('int cost=increment(pa[p],p,v,i);','int cost=increment(pa[p],p,v,i)+(occ[v]?toll:0);').replace('&&!occ[N+u]', '&&!rigid[N+u]&&(!occ[N+u]||toll)').replace('d+(sharedVia[u]?2:viaCost)','d+(sharedVia[u]?2:viaCost)+(occ[N+u]?toll*6:0)')
s=s.replace('if((!via[u]', 'if((!via[u]')
s+=Path('shorten.cpp').read_text().split('return best<old;\n}')[1].split('void bridge')[0]
s+='\n'+Path('v5.cpp').read_text().split('int occ[N+S],hist[N+S],ban[S];')[1].split('int conflict')[0].replace('apply(', 'lockpath(').replace('occ[','rigid[').replace('bool hole=true','bool hole=false')
Path('local.h').write_text(s)
