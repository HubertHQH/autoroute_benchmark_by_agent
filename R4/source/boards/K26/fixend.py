from pathlib import Path
p=Path('chain10.cpp').read_text().replace('int j=-1;', '''int j=-1;
 bool viaEnd=false;
 auto finish=[&](){
 if(j>=0&&viaEnd){
 auto &p=jobs[j].p;
 int lastLayer=(pads[jobs[j].b].l==2?1:0);
 if(p.back()/N!=lastLayer)p.push_back(p.back()%N+lastLayer*N);
 }
 viaEnd=false;};''').replace('++j;char h;', 'finish();++j;char h;').replace('if(l<=0){','viaEnd=l<=0;if(l<=0){').replace('if(j+1!=jobs.size())','finish();if(j+1!=jobs.size())').replace('chain10.log','chain11.log')
Path('chain11.cpp').write_text(p)
