from pathlib import Path
s=Path('merge.cpp').read_text().replace('max(680,first+165)','max(810,first+165)').replace('max(1900,cost(first,p)+220)','max(2400,cost(first,p)+220)').replace('d*.74+max(0,d-520)*1.6','d*.68+max(0,d-580)*1.4')
s=s.replace('price=price*11/10','price=price*105/100').replace('if(n==224||n==463||n==465)price=min(price,610);', 'if(n!=459&&n!=5)price=min(price,n==224||n==463||n==465?610:1850);')
s=s.replace('if(p.r=="J9"','if(p.r=="D11"||p.r=="IC2")return d+max(0,d-120)*10;\n  if(p.r=="J9"')
s=s.replace('for(auto &u:pads[n])if(!u.drill)p.push_back(&u);','for(auto &u:pads[n])if(!u.drill)p.push_back(&u);')
s=s.replace('if(!improve||round>=4)','if(!improve||round>=4)')
s=s.replace('t.r=="J9"','t.r=="J9"')
Path('shrink.cpp').write_text(s)
