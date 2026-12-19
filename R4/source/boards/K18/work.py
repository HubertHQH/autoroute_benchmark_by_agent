from pathlib import Path
s=Path('pdn.cpp').read_text()
s=s[:s.index('void polish()')]
s=s.replace('bool hard=false;', 'bool hard=false;bool stay=false;short rock[N+M];').replace('if(obs[b]&&obs[b]!=n||dista[b]', 'if(rock[b]||obs[b]&&obs[b]!=n||dista[b]').replace('if((!vo[c]', 'if(!stay&&!rock[V+c]&&(!vo[c]')
s=s.replace('void block(int delta){', '''void pin(int k){
  for(int a:pts){
   for(int i:offT)rock[a+i]+=k;
   for(int i:offV)rock[V+a%M+i]+=k;
  }
  for(int c:vias){
   for(int i:offVV)rock[V+c+i]+=k;
   for(int i:offV)for(int l=0;l<L;l++)rock[c+i+M*l]+=k;
  }
 }
 void block(int delta){''')
Path('work.h').write_text(s)
