s=open('first.cpp').read().replace('w,h,d,r;','w,h,d,r,ang;').replace('>>d>>r)','>>d>>r>>ang)').replace(' x-=114;y-=79;', ''' x-=114;y-=79;
 double co=cos(ang*.01745329252),si=sin(ang*.01745329252);
 double ww=w*abs(co)+h*abs(si),hh=w*abs(si)+h*abs(co);''').replace('x-w/','x-ww/').replace('x+w/','x+ww/').replace('y-h/','y-hh/').replace('y+h/','y+hh/').replace('abs(i*.05-x)','abs((i*.05-x)*co-(j*.05-y)*si)').replace('abs(j*.05-y)','abs((j*.05-y)*co+(i*.05-x)*si)')
s=s.replace('ok(via[p%S],n)||goal','(ok(via[p%S],n)&&!(n==1&&X(p)>1550&&X(p)<1632&&Y(p)>349&&Y(p)<444))||goal')
s=s.replace('dist(p,b)*13/10','dist(p,b)*17/10').replace('g+410','g+430')
s=s.replace('if(d<=ma&&route(n,a,b,lim))count++;','''if(d<=ma){
 if(route(n,a,b,lim)|| (b>=0 &&route(n,b,a,lim)))count++;
 else cout<<n<<" "<<a<<" "<<b<<endl;
}''')
open('second.cpp','w').write(s)
