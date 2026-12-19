import json,sys
P=json.load(open('pads.json'))
x1,y1,x2,y2=map(float,sys.argv[1:5])
for i,p in sorted(enumerate(P),key=lambda a:a[1][5]):
 n,name,ref,num,x,y,w,h,s,l,c,d,*_=p
 if x+w/2>=x1 and x-w/2<=x2 and y+h/2>=y1 and y-h/2<=y2 and (len(sys.argv)<6 or ref!=sys.argv[5]):print(i+1,n,name,ref,num,x,y,w,h,s,l)
