from pathlib import Path
s=Path("r2.cpp").read_text()
s=s.replace('data[2500000]','data[6200000]').replace('output("third");return',r'''output("third");
 weight=25;
 for(auto &e:E)if(e.path.empty()){
 if(route(e,2100000))add(e);
 else fprintf(stderr,"failed %d %d %d %d\n",pads[e.a].n,e.a,e.b,e.d);
 }
 output("fourth");return''')
s=s.replace('45000,4500+e.d*13','160000,5500+e.d*30').replace('weight=16','weight=17').replace('10:21):18','10:25):19').replace('cost=195','cost=245')
Path('r3.cpp').write_text(s)

