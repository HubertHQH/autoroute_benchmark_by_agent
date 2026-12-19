from pathlib import Path
s=Path('p3.cpp').read_text().replace('int L=6','int L=5').replace('n==7||n==176','n==7||n==176||n==6').replace('x>138.5&&x<164&&y>92&&y<119','x>138.55&&x<160.85&&y>94.4&&y<116.7').replace('x>116&&x<138&&y>93&&y<114','x>117.4&&x<138&&y>94.4&&y<113.6&&(x>124.5||y<96.75||y>99.35)').replace(' if(n==7)return',' if(n==6)return x<116.6||x>161.45||y<93.6||y>117.35||x<123.85&&y>97.35&&y<98.7||x<137.8&&y>114.4;\n if(n==7)return')
s=s.replace('layer==4?4:6','layer==4?7:9')
s=s.replace('if(!bad)break;', 'if(!bad||iter>225&&best<3)break;')
Path('router.cpp').write_text(s)
Path('p4.cpp').write_text(s)
