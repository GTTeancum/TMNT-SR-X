#!/usr/bin/env python3
"""Host-only exact expression extraction; not a native postboot transition."""
from pathlib import Path
import re, subprocess, sys, tempfile
p=Path(sys.argv[1])
source=p.read_text()
gate=re.search(r' bool tick=!result\.suppress_current.*?;',source,re.S).group()
with tempfile.TemporaryDirectory() as tmp:
    d=Path(tmp); c=d/'gate.c'; exe=d/'gate'
    c.write_text('''#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
typedef struct { bool suppress_current; } Result;
typedef struct { uint64_t worker; unsigned loading_state; } State;
typedef struct { bool popup_visible,popup_tick_base,cheat_visible,debug_level_visible,debug_save_visible,debug_multiplayer_paused,freeze_context; } Gates;
static bool check(Result result, State state, Gates g){
''' + gate + '''
 return tick;
}
int main(void){
 for(unsigned i=0;i<=5;++i)assert(check((Result){0},(State){.loading_state=i},(Gates){0})==(i!=0));
 for(unsigned i=1;i<=5;++i){
   State s={.loading_state=i};
   assert(!check((Result){.suppress_current=true},s,(Gates){0}));
   assert(!check((Result){0},(State){.worker=7,.loading_state=i},(Gates){0}));
   assert(!check((Result){0},s,(Gates){.popup_visible=true}));
   assert(check((Result){0},s,(Gates){.popup_visible=true,.popup_tick_base=true}));
   assert(!check((Result){0},s,(Gates){.cheat_visible=true}));
   assert(!check((Result){0},s,(Gates){.debug_level_visible=true}));
   assert(!check((Result){0},s,(Gates){.debug_save_visible=true}));
   assert(!check((Result){0},s,(Gates){.debug_multiplayer_paused=true}));
   assert(!check((Result){0},s,(Gates){.freeze_context=true}));
 }
}
''')
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined','-fno-sanitize-recover=all',str(c),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS exact postboot state gate 0 refused, 1..5 allowed only with other actual guards; host expression fixture')
