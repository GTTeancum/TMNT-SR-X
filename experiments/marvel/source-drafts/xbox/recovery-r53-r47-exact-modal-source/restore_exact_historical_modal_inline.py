#!/usr/bin/env python3
"""Exact archived R29 and R47 modal source restoration, SHA qualified.
Requires recovered original frozen Mission R64 source and exact documented R65
patch already applied to staged R47; no guess about other files or code paths."""
from pathlib import Path
import hashlib,sys
assert len(sys.argv)==4, 'R64 source file, R47 staged root, archived R47 manifest'
r64=Path(sys.argv[1]); r=Path(sys.argv[2]); m=Path(sys.argv[3])
def sha(b):return hashlib.sha256(b).hexdigest()
def native_inline(a):
    pairs=[
      ('#include "marvel_context_exit_fade_guard.h"\n',''),
      ('if(!s.exiting)return !m->exit_written&&marvel_context_original_should_exit(false,0,out);',
       'if(!s.exiting){*out=false;return !m->exit_written;}'),
      ('bool ok=marvel_context_original_should_exit(true,gContextFade.state,out);',
       '*out=gContextFade.state==FADER_FADED_OUT;'),
      ('return !SDL_UnlockMutex(m->app->boot->fade_mutex)&&ok;',
       'return !SDL_UnlockMutex(m->app->boot->fade_mutex);')]
    for old,new in pairs:
        assert a.count(old)==1,old
        a=a.replace(old,new)
    return a.encode()
assert sha(r64.read_bytes())=='2b2bdd68b0042ab1f56dc716241f00b84e06bce73be851200fbc1cb1915ddac5'
assert sha(native_inline(r64.read_text()))=='c45346e33f62abccac14cfff3d0b58c98ec2aca1b69503187a9ba2927871eb8f'
f=r/'egr-stage/experiments/marvel/marvel_product_context_modal_owner.c'
want='5ccc3cfa1be442477403440f4363485647cb449a0d234388aa729bd01bf55ef6'
if sha(f.read_bytes())!=want:
    assert sha(f.read_bytes())=='49386f95a82e6b31db7b97566f195601979b24ca038af02a0adaedba86de2a98'
    b=native_inline(f.read_text());assert sha(b)==want
    f.write_bytes(b)
assert sha(m.read_bytes())=='e058272b3e5a175a2b52d532d02aa68bddbcb84d0a2f28c78a0238e169bbd931'
n=0
for line in m.read_text().splitlines():
    h,p=line.split('  ',1);assert sha((r/p).read_bytes())==h,p;n+=1
assert n==2282
print('R29 historical inline SHA exact; R47 modal source exact; complete R47 source inventory 2282/2282.')
