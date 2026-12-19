from pathlib import Path
s=Path('global.cpp').read_text()
s=s.replace('if(locked(n))add(e);else occupy(e,1);','occupy(e,1);').replace('if(!route(e,1300000)){','mode=locked(pads[e.a].n)?1:2;\n if(!route(e,1300000)){')
s=s.replace('it<4||','it<11||').replace('it<5?13:15','it<7?13:14').replace('55+min(15*it,510)','60+min(9*it,500)').replace('min(90,25+it*4)','min(85,18+it*3)')
s=s.replace('wrongWay=23;diagonal=18;viaCost=490;bendCost=27','wrongWay=20;diagonal=17;viaCost=550;bendCost=30')
Path('g2.cpp').write_text(s)

