from quality import *
import build
def robustness(T,name,size):
 old=build.zone
 def probe(n,l,c):
  return old(n,l,c).replace('min_thickness 0.16',f'min_thickness {size}' if l>=2 else 'min_thickness 0.16')
 build.zone=probe
 v=check(T,name)
 build.zone=old
 return v
if __name__=='__main__':robustness(load('op3'),'probe',.35)
