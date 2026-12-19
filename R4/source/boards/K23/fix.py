from pathlib import Path
s=Path('new.cpp').read_text().split('int main(')[0]
Path('fix.cpp').write_text(s+r'''
int main(){
 initgrid();
 for(int n:{299,639})paint(nets[n],-1);
 man(299,2639,{pads[2639].p,P(62.25,102.917,3),P(62,103.167,3),P(60.75,103.167,3),P(60.5,103.417,3),pads[2590].p});
 place(nets[299]);
 bool ok=single(639,2638,false);cerr<<"success "<<ok<<endl;
 if(!ok)man(639,2638,{pads[2638].p,P(62.333,103.333,3),P(62.25,103.417,3),P(61.667,103.417,3),P(61.25,103.833,3),P(61.25,103.833,2),P(61,103.583,2),P(60.25,103.583,2),P(59.75,104.083,2),P(59.75,104.083,3),pads[2110].p});
 place(nets[639]);
 for(int n:order){
   auto&t=nets[n];paint(t,-1);
   for(auto&e:t.edges)for(int p:e.path){
    auto [u,num]=occ[t.k][p];
    if((u&&u!=n)||num)cerr<<"collision "<<n<<" "<<u<<" "<<num<<" "<<xx(p)<<" "<<yy(p)<<" "<<z(p)<<endl;
   }
   paint(t,1);
 }
 output("fixed");
}
''')
