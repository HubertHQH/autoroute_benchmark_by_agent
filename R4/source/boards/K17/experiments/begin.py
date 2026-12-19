from pathlib import Path
s=Path("route004.cpp").read_text().split("void mark")[0].replace('ofstream fo("paths");','').replace('if(ref=="C121"', '''if(!n && id=="-"&&l!=2&&ref.substr(0,3)!="FID")continue;
 if(ref=="C121"''').replace('w+=.6;h+=.6;', 'w+=.54;x+=.27;').replace(' P.push_back({n,l,u,j,w,h,ref,id});',''' if(ref=="NT1")u+=id=="1"?-4:4;
 P.push_back({n,l,u,j,w,h,ref,id});''').replace('g<.13','g<.16').replace('ref=="U1"&&id=="25"','ref=="U1"&&id=="25"||ref=="U2"&&id=="49"')
s+=Path("route004.cpp").read_text().split('int prevv[7*S];')[1].split('short anchor')[0]
Path('router.cpp').write_text(s)
