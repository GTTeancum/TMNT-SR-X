"""Compare actual original #16059 arrays with existing #16038 source visit."""
import argparse,ctypes,hashlib,json
from collections import Counter
from pathlib import Path
import dnfile
from dncil.cil.body.reader import read_method_body_from_bytes
p=argparse.ArgumentParser()
for k in ('engine','content','library'):p.add_argument(k,type=Path)
a=p.parse_args()
pe=dnfile.dnPE(str(a.engine))
m=pe.net.mdtables.MethodDef[16059-1]
assert str(m.Name)=='.cctor'
stack=[];fields={}
for i in read_method_body_from_bytes(pe.get_data(m.Rva,16384)).instructions:
    if i.offset>=0x1311:break
    op=str(i.opcode)
    if op=='ldc.i4.s' or op=='ldc.i4':stack.append(i.operand)
    elif op.startswith('ldc.i4.'):stack.append(int(op.rsplit('.',1)[1]))
    elif op=='newarr':stack.append([None]*stack.pop())
    elif op=='dup':stack.append(stack[-1])
    elif op=='ldstr':stack.append(pe.net.user_strings.get(i.operand.value&0xffffff).value)
    elif op=='stelem.ref':
        val,index,array=stack.pop(),stack.pop(),stack.pop();assert array[index] is None;array[index]=val
    elif op=='stsfld':
        token=i.operand.value;assert token>>24==4 and len(stack)==1
        fields[token&0xffffff]=stack.pop()
    else:raise ValueError(op)
assert set(fields)==set(range(9433,9440)) and not stack
base,flash,icons,bg,bgf,mouse,mousef=(fields[i] for i in range(9433,9440))
assert len(base)==len(flash)==28 and all(len(r)==9 for r in base+flash)
assert len(icons)==8 and len(bg)==len(bgf)==len(mouse)==len(mousef)==3
expected=[(key,n) for b,f in zip(base,flash) for k,kf in zip(b,f) for key,n in ((k,True),(kf,False)) if key]
expected += [(k,False) for k in icons]
expected += [(k,False) for pair in zip(bg,bgf) for k in pair]
expected += [('Global\\Controller\\Windows\\KeyEnter',False),('Global\\Controller\\Windows\\KeyEnterFlash',False)]
expected += [(k,False) for pair in zip(mouse,mousef) for k in pair]
lib=ctypes.CDLL(str(a.library.resolve()));callback=ctypes.CFUNCTYPE(ctypes.c_bool,ctypes.c_void_p,ctypes.c_char_p,ctypes.c_bool)
actual=[]
@callback
def visit(ctx,key,normal):
    actual.append((key.decode(),normal));return True
lib.marvel_controller_source_init_visit.argtypes=[callback,ctypes.c_void_p]
lib.marvel_controller_source_init_visit.restype=ctypes.c_bool
assert lib.marvel_controller_source_init_visit(visit,None) and actual==expected
lib.marvel_controller_source_key.argtypes=[ctypes.c_int,ctypes.c_int,ctypes.c_bool]
lib.marvel_controller_source_key.restype=ctypes.c_char_p
for i in range(28):
    for j in range(9):
        for flashing,table in ((False,base),(True,flash)):
            assert lib.marvel_controller_source_key(i,j,flashing).decode()==table[i][j]
counts=Counter(k for k,n in expected);unique=list(counts)
manifest=(a.content/'manifest.json').read_bytes()
assert hashlib.sha256(manifest).hexdigest()=='9673a7b827a1ea8ef41be62af268ad97c3183e6ee93b684ccc88da4719c31c00'
keys=set(json.loads(manifest)['$values'])
for k in unique:
    k=k.replace('\\','/'); assert (a.content/(k+'.zxnb')).is_file()
    # Manifest source path exact backslash case.
    src=k.replace('/','\\')
    assert src+'.zxnb' in keys and src+'.zpbn' not in keys and src+'.zjson' not in keys
assert len(actual)==480 and len(unique)==260
print('Actual original IL array and native source visit exact order PASS',len(actual),len(unique),'cache alias re-visits',len(actual)-len(unique),'normal width visits',sum(n for k,n in actual))
print('ordered key/normal SHA256',hashlib.sha256(b''.join(k.encode()+b'\0'+bytes([n]) for k,n in actual)).hexdigest())
print('raw extant source keys/manifest all',len(unique),'family',dict(Counter(k.split('\\')[2] for k in unique)))
print('zero authored normal/flash slots',sum(not k for r in base for k in r),sum(not k for r in flash for k in r))
