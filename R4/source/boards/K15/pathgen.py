s=open("nego.cpp").read().split("int main")[0]+open("pathmain.h").read()
s=s.replace('if(!plane&&a==b)','if(!plane&&a%S==b%S&&(a==b||e.a.h||e.b.h))')
s=s.replace("hist[i+y*W+x]+=4","hist[i+y*W+x]+=0.72f").replace("hist[i+k]+=100","hist[i+k]+=38")
s=s.replace('int j=i+D[r];visit(j,(r%2?14:10)','int j=i+D[r];int l=i/S;visit(j,(r%2?14:10)+(l==1&&r%4==2||l==2&&r%4==0||l==4&&r%4==2?2:0)+(l==4)')
s=s.replace('if(penalty)g+=min(240,(int)hist[i]);','if(penalty)g+=min(180,(int)hist[i]);')
open('path.cpp','w').write(s)

