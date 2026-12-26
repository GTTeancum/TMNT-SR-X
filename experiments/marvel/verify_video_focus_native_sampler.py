#!/usr/bin/env python3
"""Exact extracted native sampler helper fixture; no native GPU proof."""
from pathlib import Path
import subprocess,sys,tempfile
p,q=map(Path,sys.argv[1:]);s=p.read_text();start=s.index('+bool tmnxRenderOriginalSetForcedSampler(uint64_t id');end=s.index('+#endif',start);base='\n'.join(l[1:] for l in s[start:end].splitlines() if l.startswith('+'))
s=q.read_text();start=s.index('+bool tmnxRenderOriginalReapplyForcedSampler(uint64_t id');end=s.index('\n bool tmnxRenderOriginalOwnsForcedSampler',start);new='\n'.join(l[1:] for l in s[start:end].splitlines() if l.startswith('+'))
fixture=r'''#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
static bool active=true,present=true,frameOpen,queued,sourceSamplerFault,sourceForcedSampler;static uint64_t sourceSamplerContext;
'''+base+'\n'+new+r'''
int main(void){
 assert(!tmnxRenderOriginalReapplyForcedSampler(9));
 assert(tmnxRenderOriginalSetForcedSampler(9,true));
 assert(!tmnxRenderOriginalSetForcedSampler(9,true)); /* unchanged generic gate */
 assert(!tmnxRenderOriginalReapplyForcedSampler(8));
 frameOpen=true;assert(!tmnxRenderOriginalReapplyForcedSampler(9));frameOpen=false;
 queued=true;assert(!tmnxRenderOriginalReapplyForcedSampler(9));queued=false;
 sourceSamplerFault=true;assert(!tmnxRenderOriginalReapplyForcedSampler(9));sourceSamplerFault=false;
 assert(tmnxRenderOriginalReapplyForcedSampler(9)&&tmnxRenderOriginalOwnsForcedSampler(9,true));
 assert(tmnxRenderOriginalSetForcedSampler(9,false));
 assert(!tmnxRenderOriginalReapplyForcedSampler(9));
}
'''
with tempfile.TemporaryDirectory() as temp:
 c=Path(temp)/'test.c';exe=Path(temp)/'test';c.write_text(fixture)
 subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(c),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
print('PASS exact native helper reapply with same original context, frame/queue/fault guards; host fixture only')
