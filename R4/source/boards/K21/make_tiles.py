s=open('stripes.py').read().replace('coord=[44,73,78,83,88,93,103,118,144]','coord=[44,70,75,80,144]').replace('ret+=zone(n,l,p,prio)','ret+=zone(n,l,p,1+coord.index(a)%2)').replace("name+'stripes'","name+'tiles'")
open('tiles.py','w').write(s)
