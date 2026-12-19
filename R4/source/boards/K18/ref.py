from pathlib import Path
s=Path('improve.cpp').read_text().replace('planes[n]?450','planes[n]?550').replace('pc+=150','pc+=150')
s=s.replace('planeCost=k%2?340:390','planeCost=k%2?385:440').replace('Wire &w=wires[n];\n   w.block','if(critical(n))continue;\n   Wire &w=wires[n];\n   w.block')
s=s.replace('if(!v.fails&&quality(v,n)<quality(w,n))','if(!v.fails&&v.vias.size()<=w.vias.size()&&quality(v,n)<quality(w,n))')
s=s.replace('k<6','k<5')
Path('ref.cpp').write_text(s)
