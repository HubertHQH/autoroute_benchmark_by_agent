from pathlib import Path
p=Path('engine.h')
s=Path('engineTree.h').read_text().replace('bool paired=false;','bool paired=false,reserve=false;').replace('if(!legal(block[j],n)||(hard&&dyn[j]))continue;','if(!legal(block[j],n)||(hard&&dyn[j])||(reserve&&temp[k][j]))continue;').replace('if(vobs[v]==0&&!samehole[v]', 'if((!reserve||!vtemp[v])&&vobs[v]==0&&!samehole[v]').replace('if(!legal(block[i],n)||(hard&&dyn[i]))continue;', 'if(!legal(block[i],n)||(hard&&dyn[i])||(reserve&&temp[k][i]))continue;')
p.write_text(s)
