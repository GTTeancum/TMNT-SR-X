#!/usr/bin/env python3
"""Apply archived documented exact two final V17 source rebases and verify all manifest bytes.
Run after R51 and the nine exact R52 patch groups and exact v15 root selection.
"""
from pathlib import Path
import hashlib,sys
assert len(sys.argv)==3, 'actual V17 staged root and pinned source repository root required'
r=Path(sys.argv[1]); p=Path(sys.argv[2])/'experiments/marvel'; s=r/'egr-stage/experiments/marvel'
def sha(x):return hashlib.sha256(x).hexdigest()
def write_exact(f,v,h):
    b=v.encode()
    assert sha(b)==h, f
    f.write_bytes(b)
f=s/'cooked_boot_settings.c'
diff=(p/'original-engine-game-cursor-source.opt-in.patch').read_text().split('+++ b/experiments/marvel/cooked_boot_settings.c\n')[1].split('\n--- ')[0]
add='\n'.join(l[1:] for l in diff.splitlines() if l.startswith('+'))+'\n'
h='6fa0216f922cb05a9e96b02684457bbb6e7593d9a4f022132e30abf389eba922'
if sha(f.read_bytes())!=h:write_exact(f,f.read_text().rstrip('\n')+'\n'*3+add.lstrip('\n'),h)
g=s/'marvel_stage01_source_players.c';h='d9d2fa7871321c14da09035e8127d06d1fb9e571281b2da27abd8637ee58a1b7'
if sha(g.read_bytes())!=h:
    a=g.read_text()
    ctor='    *m=(MarvelSourcePlayerManager){.id=manager,.serial=serial,.ops=ops,.class_delay_request_save=3.f};\n'
    count='    ++m->count;m->last_join=visit;\n'
    assert a.count(ctor)==1 and a.count(count)==1
    a=a.replace(ctor,ctor+'    if(!(m->source_player_lock=SDL_CreateMutex()))return false;\n')
    a=a.replace(count,'    if(initial_owns&&(!m->source_player_lock||SDL_LockMutex(m->source_player_lock)))return false;\n'+count+'    if(initial_owns&&SDL_UnlockMutex(m->source_player_lock))return false;\n')
    write_exact(g,a,h)
m=p/'V17-STAGED-SOURCE-SHA256SUMS'
assert sha(m.read_bytes())=='d78a0761e628730b481ca6eaf287dab53e44c6db51be2b6d1770313e03d862c5'
n=0
for l in m.read_text().splitlines():
    h,q=l.split('  ',1); assert sha((r/q).read_bytes())==h,q;n+=1
assert n==2235
print('Verified exact V17 archived staged SHA: 2235/2235')
