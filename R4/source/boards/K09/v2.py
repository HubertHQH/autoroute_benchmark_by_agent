from pathlib import Path
s=Path('r5.cpp').read_text()
s=s[:s.index(' tw=.16;init();')]+''' tw=.16;init();
 for(int n:{28,30,31,32,35,37,38,39})pads[n].erase(pads[n].begin()+3);
 '''+s[s.index('for(int n:{28,30,31,32,35,37,38,39,51'):]
s=s[:s.index(' for(auto p:pads[1])')]+''' for(auto p:pads[1])if(p.ref[0]=='C'&&stoi(p.ref.substr(1))<=22||p.ref[0]=='D'){
   int u=points(p)[0]; vector<int> ends;
   for(int i=-17;i<=17;i++)for(int j=-17;j<=17;j++){
    int a=u+i+W*j;
    if(!via[a%S]&&ok(a,1))ends.push_back(a);
   }
   auto s=solve(1,{u},ends,800);
   if(s.empty()){cerr<<"no via "<<p.ref<<endl;continue;}
   vector<int> tree;commit(1,s,tree);
   int a=s[0];add({1,4,.6858,x(a),y(a),x(a),y(a)});
 }
 '''+s[s.index('for(auto t:T){\n if(t.l==4&&'):]
s=s.replace('if((!via[u%S]','if(n>1&&(!via[u%S]').replace('t.w,t.w,.153,false','t.w,t.w,t.n>2&&t.n<27?.38:.153,false')
s=s.replace('int main(){','int main(){')
s=s.replace('if(l==2 &&','if(l==2 &&')
s=s.replace('g+350','g+650').replace('?0:330','?0:625').replace('h*15/10','h*13/10')
Path('route.cpp').write_text(s)
s=Path('r4.py').read_text()
Path('opt.py').write_text('from fan import *\nfrom run import load\ndef run(name,sub=False):\n T=base()\n'+s[s.index(" with open(name+'.in'"):])
