from pathlib import Path
import sys
s=Path('tune.cpp').read_text()
s=s.replace('score(tag,false);estimate();dump(tag);','score(tag,false);for(auto &t:T)t.drop=false;estimate();dump(tag);')
s=s.replace('strongly=iter%2?14:9;', 'strongly=iter%2?20:13;')
s=s.replace('if(strongly&&otherlen>0)','if(strongly&&otherlen>0)').replace('abs(metric(p)-otherlen)*185','abs(metric(p)-otherlen)*270')
s=s.replace('abs(metric(b)-otherlen)<=abs(metric(p)-otherlen)+0.5','abs(metric(b)-otherlen)<=abs(metric(p)-otherlen)+0.03')
s=s.replace('if(iter%2==0){','if(iter%2==0||strongly){')
Path('tune2.cpp').write_text(s)
s=Path("earth.py").read_text().replace("from plane import *","from exact import *")
s=s.replace("Path('test.kicad_pcb').write_text", """def refine(fname):
 a=Path(fname+'.txt')
 a.write_text(fit(a.read_text()))
refine(name+'c')
Path('test.kicad_pcb').write_text""").replace("s=build(tag+'.txt')","refine(tag)\ns=build(tag+'.txt')").replace("len(v)==43","len(v)==43 and not json.load(open(tag+'.json',encoding='utf8'))['unconnected_items']")
Path('refine.py').write_text(s)
