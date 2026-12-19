from board import *
t=Path('refine2.txt').read_text().replace('40 0.600000 1 116.557882','40 0.600000 0 116.557882')
Path('trial4.txt').write_text(t)
for gap in (.55,.5):
 report=test(make('trial4.txt',conn='',gap=gap).replace('thermal_bridge_width 0.45','thermal_bridge_width 0.4'),'test4d'+str(gap))
