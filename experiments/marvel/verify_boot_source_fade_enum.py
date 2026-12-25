#!/usr/bin/env python3
"""Host source getter fixture, not native context ownership/runtime proof.
Usage: python3 verify_boot_source_fade_enum.py native-stage patched-C
Extracts the exact enum and getter under test; unrelated ownership is mocked.
"""
from pathlib import Path
import re, subprocess, sys, tempfile
stage, patched = map(Path, sys.argv[1:])
header = (stage / 'source/scene.h').read_text()
source = patched.read_text()
en = re.search(r'enum\s*\{\s*FADER_FADED_IN[^}]+\};', header).group(0)
start = source.index('bool marvel_boot_context_manager_read_fade(')
left = source.index('{', start)
level = 0
for j in range(left, len(source)):
    if source[j] == '{': level += 1
    elif source[j] == '}':
        level -= 1
        if not level: break
getter = source[start:j+1]
fixture = f'''#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
{en}
typedef struct {{ uint8_t state; }} ContextFade;
static ContextFade gContextFade;
typedef struct {{ uint64_t id; }} MarvelBootContextManager;
static bool owns_current(MarvelBootContextManager *m,uint64_t id){{return m && m->id==id;}}
{getter}
int main(void){{
 const unsigned source_states[4]={{0,3,1,2}}; /* original TypeDef2752 constants */
 MarvelBootContextManager m={{.id=7}};unsigned out=99;
 for(unsigned i=0;i<4;i++){{
   gContextFade.state=i;out=99;
   assert(marvel_boot_context_manager_read_fade(&m,7,&out));
   assert(out==source_states[i] && gContextFade.state==i);
 }}
 gContextFade.state=255;out=99;
 assert(!marvel_boot_context_manager_read_fade(&m,7,&out)&&out==99);
 assert(!marvel_boot_context_manager_read_fade(&m,8,&out)&&out==99);
 assert(!marvel_boot_context_manager_read_fade(&m,7,0));
}}
'''
with tempfile.TemporaryDirectory() as temp:
    c=Path(temp)/'test.c';exe=Path(temp)/'test';c.write_text(fixture)
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Werror','-fsanitize=undefined',str(c),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('PASS exact extracted source getter maps all four native states, rejects invalid state/owner/output; host fixture only')
