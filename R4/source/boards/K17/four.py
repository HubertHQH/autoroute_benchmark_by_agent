import build
build.layers[4]='In3.Cu'
def polygon(n,pts):
 return build.zone(n,4).split('(polygon')[0].replace('(hatch edge 0.5)','(hatch edge 0.5) (priority 2)')+'(polygon (pts '+' '.join(f'(xy {x} {y})' for x,y in pts)+')))\n'
build.z=build.zone(1,1)+build.zone(1,6)+build.zone(2,3)+build.zone(6,4)+polygon(176,[(117,94),(138.2,94),(138.2,114),(117,114),(117,99.05),(124.2,99.05),(124.2,97.05),(117,97.05)])+polygon(7,[(138.35,94),(161.15,94),(161.15,117),(138.35,117)])
if __name__=='__main__':
 import sys
 build.output(*sys.argv[1:])
