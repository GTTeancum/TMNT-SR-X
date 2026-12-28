#!/usr/bin/env python3
"""Extract exact selected source declaration + patched function; isolated callbacks only."""
import pathlib,re,subprocess,sys,tempfile
assert len(sys.argv)==4,'patched bridge.c, exact bridge.h, exact stage01_boot.h'
c,h,b=[pathlib.Path(i).read_text() for i in sys.argv[1:]]
fn=re.search(r'bool marvel_ny_cinematic_scene_ready\([^;]*?\n\{.*?\n\}',c,re.S).group()
ops=re.search(r'typedef struct MarvelNYCutSceneReadyOps \{.*?\} MarvelNYCutSceneReadyOps;',h,re.S).group()
ident=re.search(r'typedef uint64_t MarvelStage01Id;',b).group()
assert 'if(ready) any=true;' in fn and 'if(!ready) continue;' not in fn
fixture=r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
/* Abstract callback tokens, not actual game seats, actors or input. */
typedef struct Row { bool roster, has, lock; } Row;
typedef struct Probe { size_t n; Row rows[4]; char fault; size_t fault_index; char trace[64]; size_t visits; } Probe;
static size_t count(void *v){return ((Probe*)v)->n;}
static bool mark(Probe*p,char kind,size_t i){assert(p->visits+1<sizeof p->trace);p->trace[p->visits++]=kind;p->trace[p->visits]=0;return !(p->fault==kind&&p->fault_index==i);}
static bool at(void *v,size_t i,MarvelStage01Id*out){Probe*p=v;assert(i<p->n);if(!mark(p,'A',i))return false;*out=10+i;return true;}
static bool rr(void*v,MarvelStage01Id token,bool*out){Probe*p=v;size_t i=(size_t)(token-10);assert(i<p->n);if(!mark(p,'R',i))return false;*out=p->rows[i].roster;return true;}
static bool gp(void*v,MarvelStage01Id scene,MarvelStage01Id token,MarvelStage01Id*out){Probe*p=v;size_t i=(size_t)(token-10);assert(scene==99&&i<p->n);if(!mark(p,'G',i))return false;*out=p->rows[i].has?20+i:0;return true;}
static bool pr(void*v,MarvelStage01Id token,bool*out){Probe*p=v;size_t i=(size_t)(token-20);assert(i<p->n&&p->rows[i].has);if(!mark(p,'P',i))return false;*out=p->rows[i].lock;return true;}
static void run(Probe p,bool success,bool want,const char*trace){MarvelNYCutSceneReadyOps o={&p,count,at,rr,gp,pr};bool result=true;assert(marvel_ny_cinematic_scene_ready(&o,99,&result)==success);assert(result==(success?want:true));assert(strcmp(p.trace,trace)==0);}
int main(void){
 run((Probe){.n=0},true,false,"");
 run((Probe){.n=1,.rows={{true,false,false}}},true,true,"ARG");
 run((Probe){.n=1,.rows={{false,false,false}}},true,false,"ARG");
 run((Probe){.n=1,.rows={{true,true,false}}},true,false,"ARGP");
 run((Probe){.n=1,.rows={{true,true,true}}},true,true,"ARGP");
 run((Probe){.n=2,.rows={{true,false,false},{false,true,false}}},true,false,"ARGARGP");
 run((Probe){.n=2,.rows={{false,true,false},{true,false,false}}},true,false,"ARGP");
 run((Probe){.n=2,.rows={{false,true,true},{true,false,false}}},true,true,"ARGPARG");
 run((Probe){.n=2,.rows={{false,true,true},{false,false,false}}},true,false,"ARGPARG");
 run((Probe){.n=3,.rows={{false,false,false},{true,false,false},{false,false,false}}},true,true,"ARGARGARG");
 run((Probe){.n=1,.fault='A'},false,false,"A");
 run((Probe){.n=1,.fault='R'},false,false,"AR");
 run((Probe){.n=1,.fault='G'},false,false,"ARG");
 run((Probe){.n=1,.rows={{false,true,true}},.fault='P'},false,false,"ARGP");
 run((Probe){.n=2,.rows={{true,false,false},{false,false,false}},.fault='G',.fault_index=1},false,false,"ARGARG");
 bool result=true;assert(!marvel_ny_cinematic_scene_ready(NULL,99,&result)&&result);
 puts("PASS 16 exact source callback-order cases; no product actor, roster or input");
 return 0;
}
'''
with tempfile.TemporaryDirectory() as temp:
 p=pathlib.Path(temp); t=p/'probe.c'; t.write_text('#include <stdbool.h>\n#include <stddef.h>\n#include <stdint.h>\n'+ident+'\n'+ops+'\n'+fn+'\n'+fixture)
 subprocess.run(['cc','-std=c11','-O1','-g','-Wall','-Wextra','-Werror','-fsanitize=undefined','-fno-sanitize-recover=all',str(t),'-o',str(p/'probe')],check=True)
 subprocess.run([str(p/'probe')],check=True)
