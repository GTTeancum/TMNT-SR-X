"""Pure fabricated receipt predicate cases only; no guest/file evidence."""
import importlib.util,pathlib,struct,sys
spec=importlib.util.spec_from_file_location('runner',sys.argv[1]);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
h='4befb79188b4b67084065057f74abdd69210d79c207bd1cd01401ebca221d5d5';n=1991
r=[0]*658;r[584:597]=[1,16,16,16,16,45,45,1,16,16,1,1,1];r[624:648]=[0x4d525031,4,76,60,1,4,1,4,4,60,76,140,15,11,11,4,4,244,1,1,1,1,1,1];r[648]=n;r[649]=1;r[650:658]=struct.unpack('<8I',bytes.fromhex(h));r[301]=5;r[537]=4
assert m.owned_reopen_record_valid(r,h,n)
cases=0
for i in list(range(584,658))+[301,537,539,542,543]:
    q=r.copy();q[i]^=1;assert not m.owned_reopen_record_valid(q,h,n),i;cases+=1
for q,hh,nn in [(r[:-1],h,n),(r+[0],h,n),(r,'0'*64,n),(r,h,1992),(r,h,0)]:
    assert not m.owned_reopen_record_valid(q,hh,nn);cases+=1
print('1 positive and',cases,'negative host scalar MRP1 predicate cases PASS (not guest)')
