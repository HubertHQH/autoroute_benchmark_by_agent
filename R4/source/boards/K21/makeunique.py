s=open('write.py').read().replace('zone(n,l,p)','zone(n,l,p,n-360)')
open('unique.py','w').write(s)
