from pathlib import Path
s=Path("bridge.cpp").read_text()
s=s.replace('skip.push_back(id);continue;', '''if(sizeID[id]<20000)for(int k:ns[n]){
    auto&p=a[k];
    if(root(copper[p.i+S*(p.l==8?3:0)])==id)cerr<<" "<<k<<" "<<p.name<<" "<<p.x<<","<<p.y<<"\\n";
   }
   skip.push_back(id);continue;''')
Path('bridge.cpp').write_text(s)
