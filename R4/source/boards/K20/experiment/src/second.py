s=open('early.cpp').read().replace('g=.08;','g=.08125;').replace('89','89.05').replace('y-10','y-10.075').replace('y-h-b-10','y-h-b-10.075').replace('y+h+b-10','y+h+b-10.075').replace('return 10+','return 10.075+').replace('ofstream out("res");','ofstream out("res2");').replace('int main(){','int main(){out.precision(10);')
# 143-89.05=53.95=83*.65; 60.775-10.075=78*.65
s=s.replace('a<.14?-1:n','a<.14&&!(circ&&r<.251&&a+r<.06)?-1:n').replace('(r<25||(r==25&&x*y))','r<25').replace('r<48','r<46')
s=s.replace('max(x,y)*13+min(x,y)*5','max(x,y)*18+min(x,y)*7').replace('0:270','0:335').replace('ground?0:320','ground?0:325').replace('22000','58000')
s=s.replace('vector<int> search','bool done[N];vector<int> search').replace('ground?l==1','ground?l==1||done[u]').replace('int u=v[i],p=u%S;','int u=v[i],p=u%S;if(n==2)done[u]=true;')
s=s.replace('auto v=search','if(j>=0&&A[j].x>=135&&A[j].x<=151&&A[j].y>53&&A[j].y<69)swap(i,j);auto v=search')
s=s.replace('if(v.size()){save','if(v.empty()&&j>=0)v=search(A[j],A[i],40000);if(v.size()){save')
open('second.cpp','w').write(s)
