from prepare import *
import configparser,re

def legacy(pro):
 # Normalize .pro keys explicitly when legacy netclasses are missing from KiCad 10's effective defaults.
 cfg=configparser.ConfigParser(strict=False,interpolation=None)
 cfg.read_string('[top]\n'+pro.read_text(encoding='utf-8-sig'))
 pcb=cfg['pcbnew']
 cls=[]
 for section in cfg.sections():
  if section.startswith('pcbnew/Netclasses/'):
   s=cfg[section]
   cls.append(dict(name=s['name'],clearance=s.getfloat('Clearance'),track_width=s.getfloat('TrackWidth'),via_diameter=s.getfloat('ViaDiameter'),via_drill=s.getfloat('ViaDrill'),diff_pair_gap=s.getfloat('dPairGap'),diff_pair_width=s.getfloat('dPairWidth'),diff_pair_via_gap=s.getfloat('dPairViaGap'),microvia_diameter=s.getfloat('uViaDiameter'),microvia_drill=s.getfloat('uViaDrill')))
 rules={'min_track_width':pcb.getfloat('MinTrackWidth'),'min_via_diameter':pcb.getfloat('MinViaDiameter'),'min_through_hole_diameter':pcb.getfloat('MinViaDrill'),'min_hole_to_hole':pcb.getfloat('MinHoleToHole'),'min_clearance':min(x['clearance'] for x in cls)}
 return dict(meta=dict(filename=pro.with_suffix('.kicad_pro').name,version=1),board=dict(design_settings=dict(rules=rules)),net_settings=dict(classes=cls,meta=dict(version=3),netclass_patterns=[]))
