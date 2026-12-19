from pathlib import Path
s=Path('route003.cpp').read_text().replace('int layers=5','int layers=6').replace('g<.135','(g<.13&&!(n==1&&(ref=="U1"&&id=="25"||(ref=="U16"||ref=="U17")&&id=="7")))').replace('g+320','g+195').replace('0:310','0:160').replace('h*17','h*15').replace(' int cnt=0;', ' int cnt=0;').replace('vector<int> q;','vector<int> q;').replace('if(cost[i]!=g)continue;', 'if(cost[i]!=g)continue; cost[i]=-1;').replace('45000','65000')
Path('route.cpp').write_text(s)
