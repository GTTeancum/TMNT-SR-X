#!/usr/bin/env python3
# Host-only synthetic diagnostic validation fixtures, never actual guest state.
import importlib.util
import sys
from pathlib import Path
rpath=Path(sys.argv[1])
spec=importlib.util.spec_from_file_location("runner",rpath)
r=importlib.util.module_from_spec(spec);spec.loader.exec_module(r)
class Q:
 def __init__(self,seq):self.seq=seq;self.calls=0
 def words(self,addr,n,virtual=False):self.calls+=1;assert n==1 and virtual;return [self.seq]
a=[0]*708
a[299]=a[633]=123;a[634]=99;a[636]=200;a[639]=50
vals={664:2,665:0x4c494632,666:100,667:25000,668:123,669:99,670:200,671:240,672:1234,673:129600,674:50,675:90,676:40,677:40,678:90,679:0,680:0,681:2,682:1000,683:30,684:2268470,685:0,686:1,687:0,688:0,689:0,690:10000,691:0,692:100000,693:1,694:3000,695:2900,696:2950,697:123456,698:0,699:0,700:4,701:244,702:1,703:16384,704:2278470,705:0,706:10000,707:0}
for k,v in vals.items():a[k]=v
obs=r.passive_lifetime_snapshot(Q(2),4096,a)
assert r.passive_lifetime_complete(a,obs)
assert r.passive_lifetime_snapshot(Q(4),4096,a) is None
for seq in [0,1,3]:
 b=a.copy();b[664]=seq
 q=Q(seq);assert r.passive_lifetime_snapshot(q,4096,b) is None and not q.calls
assert r.passive_lifetime_snapshot(Q(2),4096,a[:664]) is None
k=0
for index,bad in [(666,1),(667,9999),(667,120000),(668,124),(669,100),(670,201),(671,200),(673,129599),(674,51),(675,50),(676,7),(677,7),(677,41),(678,0),(680,1),(681,5),(682,0),(683,0),(684,10000),(686,0),(692,67764),(692,100001),(693,0),(694,2899),(695,0),(695,2951),(696,2800),(698,1),(699,1),(700,3),(701,243),(702,0),(703,2000),(704,10000),(704,2400000)]:
 b=a.copy();b[index]=bad;assert not r.passive_lifetime_complete(b,r.passive_lifetime_snapshot(Q(2),4096,b)),(index,bad);k+=1
print('PASS actual passive receipt host contract 1 positive, 5 bracket/extent negatives,',k,'strict semantic negatives')
