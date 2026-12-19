from pathlib import Path
s=Path('windows.cpp').read_text().replace('a.vias<b.vias||b.value()>=a.value()','a.vias<=b.vias||b.value()>=a.value()').replace('case 406:', 'case 1:case 5:case 6:case 8:case 15:case 16:case 17:case 49:case 50:case 406:')
s=s.replace('tunecost=it%3==0?114:it%3==1?65:210;mt=it%3==0?900:it%3==1?640:1200;','tunecost=vector<int>{155,73,295,215,56,124}[it];mt=vector<int>{1210,755,1400,1040,810,910}[it];')
s=s.replace('int pad=it%3==0?32:it%3==1?17:66;','int pad=vector<int>{57,20,28,80,14,36}[it];').replace('bends*27','bends*22').replace('viaCost=840','viaCost=990')
s=s.replace('deltaV<=0&&deltaL<=65-180*deltaV','deltaV<0&&deltaL<=50-145*deltaV')
s=s.replace('if(iter','if(iter')
Path('refine.cpp').write_text(s)

