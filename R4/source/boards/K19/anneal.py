from pathlib import Path
s=Path('reduce.cpp').read_text()
s=s.replace('if(!conflicts)return true;', 'if(!conflicts||!depth)return true;')
s=s.replace('if(conflicts>35)','if(conflicts>18||!depth&&nv>=0)')
s=s.replace('pen=iter%4==0?105:iter%4==1?45:iter%4==2?150:68;', 'pen=argc>5?atoi(argv[5]):90;')
s=s.replace('viaCost=iter%3==0?1450:1100;', 'viaCost=1450;').replace('if(!a.via&&a.bend<4)','if(!a.via)')
s=s.replace('measure(0);','measure(4);')
s=s.split(' repair(.2,false);return 0;')[0]
s+=r'''
 for(iter=0;iter<220;iter++){
 pen=68+iter%63*6;viaCost=max(520,1160-iter*8);innerCost=20;turnCost=29;dirCost=1;
 if(iter%63==0&&iter){for(int i=0;i<4*L;i++)cell[i].hist/=3;}
 if(iter%12==0)cleanup();
 if(iter%16==15)repair(.25,true);
 int cnt=measure(5);
 if(!cnt){
 cleanup();if(!repair(.2,false)){save(argv[2],true);pci_output(argv[2]);return 0;}repair(.25,true);measure(5);
 }
 for(int i:same[203])if(iter==0)order.push_back(i);
 for(int i:same[119])if(iter==0)order.push_back(i);
 shuffle(order.begin(),order.end(),rng);
 for(int i:order){
 auto &e=edges[i];if(!e.bad||trunk(i))continue;
 partial(i,false,40+rng()%120,240000,11+rng()%3);
 }
 if(iter%20==0){save(argv[2],true);pci_output(argv[2]);}
 }
 save(argv[2],true);pci_output(argv[2]);return 0;
}
'''
Path('anneal.cpp').write_text(s)

