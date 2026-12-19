s=open('rip.cpp').read().split('int main')[0]
open('riplib.h','w').write(s)
s=open('path.cpp').read().replace('int heuristic(','''int pairnet;
unsigned char paired[V],hard[V+S];
int heuristic(''').replace('if(!ok(via[h],n)||taboo[h])','if(!ok(via[h],n)||taboo[h]||hard[V+h])').replace('if(!ok(obs[q],n)||(cost[q]', 'if(hard[q]||!ok(obs[q],n)||(cost[q]').replace('int ng=g+inc+s.hist*hscale;', 'int ng=g+inc+s.hist*hscale+(n==pairnet?paired[q]:0);')
open('path.cpp','w').write(s)
