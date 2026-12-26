#!/usr/bin/env python3
"""Run the exact patched ContextManager and native FadeFX code with existing
host control-flow callbacks only; this is NOT a native guest or worker proof.

Usage: python3 verify_source_context_loading_gate_host.py <native-stage> <patched-manager.c> <patched-fixture.c>
The source files can come from the isolated no-fuzz test copy or from an
actual patched native stage. The real shared context/identity path is not
invoked by the existing legacy host fixture; traps ensure that no mocked
shared context callback is used as a successful source operation.
"""
from pathlib import Path
import re, subprocess, sys, tempfile
stage, manager, fixture = map(lambda s: Path(s).resolve(), sys.argv[1:])
header = (stage/'source/scene.h').read_text()
scene = (stage/'source/scene.c').read_text()
source = manager.read_text()
enum = re.search(r'enum\s*\{\s*FADER_FADED_IN[^}]+\};', header).group()
fade = re.search(r'typedef struct ContextFade\s*\{[^}]+\} ContextFade;', header).group()
protos = header[header.index('extern ContextFade gContextFade;'):header.index('// ColorOverlayGameObject.StartFlash')]
fade_functions = scene[scene.index('ContextFade gContextFade;'):scene.index('void sceneUpdateAnimVisibility(',scene.index('ContextFade gContextFade;'))]
source_header = '\n'.join([
    '#include <stdint.h>', '#include <stdbool.h>', enum, fade, protos])
mock_header = '''#include "marvel_stage01_source_boot_context_manager.h"
#include <assert.h>
typedef struct MarvelProductContextState {
    bool context_initialized;
    unsigned loading_state;
} MarvelProductContextState;
static inline bool marvel_product_context_state_request(MarvelProductContextState*s,uint64_t t,uint64_t p,MarvelSourceBootKind k)
{(void)s;(void)t;(void)p;(void)k;assert(!"shared source state must not be reached");return false;}
static inline bool marvel_product_context_state_done(MarvelProductContextState*s,uint64_t w,uint64_t t,uint64_t i)
{(void)s;(void)w;(void)t;(void)i;assert(!"shared source state must not be reached");return false;}
static inline bool marvel_product_context_state_clear_done(MarvelProductContextState*s)
{(void)s;assert(!"shared source state must not be reached");return false;}
static inline bool marvel_product_context_state_faded(MarvelProductContextState*s)
{(void)s;assert(!"shared source state must not be reached");return false;}
'''
# Exact independent identity fallback from actual shared-identity header.
shared = (stage/'experiments/marvel/marvel_product_boot_shared_identity.h').read_text()
fallback = shared[shared.index(' if(!serial||'):shared.index('\n if(!state->globals')]
identity_header = '''#include "marvel_product_context_state.h"
static inline bool marvel_product_boot_next_identity(const MarvelProductContextState *state,
    uint64_t *serial,uint64_t *out)
{
''' + fallback + '''
 assert(!"shared production identity must not be reached by host fixture");return false;
}
'''
with tempfile.TemporaryDirectory() as tmp:
    d=Path(tmp)
    (d/'scene.h').write_text(source_header)
    (d/'marvel_product_context_state.h').write_text('#ifndef HOST_CONTEXT_STATE_H\n#define HOST_CONTEXT_STATE_H\n'+mock_header+'#endif\n')
    (d/'marvel_product_boot_shared_identity.h').write_text(identity_header)
    (d/'manager.c').write_text(source)
    (d/'fixture.c').write_text(fixture.read_text())
    (d/'native_fade.c').write_text('#include "scene.h"\n#include <string.h>\n'+fade_functions)
    exe=d/'verify'
    subprocess.run(['cc','-std=c11','-g','-Wall','-Wextra','-Werror','-Wno-misleading-indentation','-fsanitize=undefined','-fno-sanitize-recover=all','-I'+str(d),'-I'+str(stage/'experiments/marvel'),str(d/'manager.c'),str(d/'fixture.c'),str(d/'native_fade.c'),'-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
