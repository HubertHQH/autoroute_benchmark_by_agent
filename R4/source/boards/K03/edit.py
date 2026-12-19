from pathlib import Path
p=Path('route.cpp')
s=Path('route1.cpp').read_text()
s=s.replace('if(n==13||n==103)return .55;', 'if(n==13)return .32; if(n==103)return .55;')
s=s.replace('int root[300];','int crossnet[2*N];\nint root[300];')
s=s.replace('for(int q:p)paint','for(int q:p)crossnet[q]=n;\n for(int q:p)paint')
s=s.replace('push(p+d,g+', '''int opp=(p+d>=N?p+d-N:p+d+N);
   int extra=0;
   if(n==38||n==39||n==4||n==13){
    for(int e:{0,3,-3,3*W,-3*W,6,-6,6*W,-6*W}){
     int z=crossnet[opp+e];if(z&&z!=n)extra=max(extra,e==0?55:20);
    }
   }
   push(p+d,g+extra+''')
s=s.replace('n==13?.82:1.', 'n==13?.75:n==39?.93:1.')
s=s.replace('for(int q:p)crossnet[q]=n;', 'for(int q:p)crossnet[q]=n;')
s=s.replace('1200','1800')
p.write_text(s)
