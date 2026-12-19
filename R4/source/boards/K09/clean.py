from run import *
T=[t for t in load('r5') if not(t[0]==1 and (t[1]==1 and t[3]>=130 or t[1]==4 and t[3:5]==(130.1,116.7)))]
T.append((1,0,.25,131.4046,118.61876,132.0546,118.61876))
check(T,'clean',True)
