s=open('uni.cpp').read().split('int main(')[0]
s=s.replace('int k=0;\n if(q[k].empty())break;', 'int k=0;\n if(q[k].empty())break;')
s=s.replace('int k=0;\n if(q[k].empty())break;', 'int k=ground?0:(turn++%2);\n if(q[k].empty())break;')
s=s.replace('&&z!=1){','&&(z!=1||layerfee[1]<50)){')
s=s.replace('if(!ground&&((iter<2)?(abs(b.x-143)+abs(b.y-60)<abs(a.x-143)+abs(a.y-60)):(rng()%2!=0)))swap(a,b);','')
s=s.replace('struct Cell{','struct Cell{').replace('int penalty=', 'int mode;int penalty=').replace('int k=ground?0:(turn++%2);','int k=ground?0:mode==0?(turn++%2):mode==1?0:1;')
open('core.h','w').write(s)
