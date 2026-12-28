#!/usr/bin/env python3
"""Exact extracted source delegate/land routing checks; metadata-only fixture, no gameplay body or controller."""
import pathlib
import re
import subprocess
import sys
import tempfile

src=pathlib.Path(sys.argv[1]).read_text()
metadata=pathlib.Path(sys.argv[2]).read_text()
helper=src[src.index("static const MarvelNativeHeroStateSpec *source_state_delegate("):src.index("\n\nstatic bool land_state(")]
i=src.index("    const MarvelNativeHeroStateSpec *source=source_state_delegate(b,10);")
route=src[i:src.index("    Character *c=&b->player.c;",i)]
tail="        return !web || visit(b,MARVEL_PLAYER_WEB_LAND_RESET,0,false,zero,NULL);"
assert src.count(tail)==1
assert "return !b->has_web || visit(b,MARVEL_PLAYER_WEB_LAND_RESET" not in src
rows=re.findall(r"static const MarvelNativeHeroStateSpec states_(\w+)\[\]=\{\n(.*?)\n\};",metadata,re.S)
assert len(rows)==15
parsed=[]
for name,body in rows:
    entries=re.findall(r'{("[^"]+"),("[^"]+"),(true|false)}',body)
    assert entries[10][0]=='"Player.StateLand"' and entries[10][2]=="true"
    parsed.append((name,len(entries),entries[10]))
assert sum(x[2][1]=='"Player.StateLand"' for x in parsed)==13
assert {x[0] for x in parsed if x[2][1]=='"WebUsingPlayer.StateLand"'}=={"Spiderman","Venom"}
assert next(x[2][1] for x in parsed if x[0]=="CosmicGhostRider")=='"Player.StateLand"'
declarations=[]
indices=[]
for i,(name,count,row) in enumerate(parsed):
    declarations.append(f"static const MarvelNativeHeroStateSpec rows_{i}[{count}]={{[10]={{{','.join(row)}}}}};")
    declarations.append(f"static const MarvelNativeHeroClassSpec class_{i}={{rows_{i},{count}}};")
    indices.append(f"&class_{i}")
table="\n".join(declarations)+"\nstatic const MarvelNativeHeroClassSpec *const all[]={"+",".join(indices)+"};\n"
program=r'''#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
enum {MARVEL_NATIVE_HERO_MAX_STATES=46, MARVEL_PLAYER_WEB_LAND_RESET=31};
typedef struct MarvelNativeHeroStateSpec {const char*declared,*resolved;bool virtual_delegate;} MarvelNativeHeroStateSpec;
typedef struct MarvelNativeHeroClassSpec {const MarvelNativeHeroStateSpec*states;unsigned state_count;} MarvelNativeHeroClassSpec;
/* Pointer identity only. These test records are not product Player/Scene objects. */
typedef struct Identity {unsigned marker;} Identity;
typedef struct MarvelNativeHeroStateBinding {const MarvelNativeHeroStateSpec*source;const Identity*actual_owner;unsigned ordinal;} MarvelNativeHeroStateBinding;
typedef struct Input {const MarvelNativeHeroClassSpec*spec;} Input;
typedef struct Lease {const Input*input;} Lease;
typedef struct Plan {const Lease*lease;} Plan;
typedef struct MarvelStage01DetachedBody {
    const Plan*plan;const MarvelNativeHeroClassSpec*source_class;unsigned source_state_count;
    MarvelNativeHeroStateBinding source_states[MARVEL_NATIVE_HERO_MAX_STATES];Identity player;
    unsigned callback_count;bool callback_ok;
} MarvelStage01DetachedBody;
static const MarvelNativeHeroClassSpec *marvel_native_hero_class_spec(const Input*i){return i?i->spec:NULL;}
static const int zero=0;
static bool visit(MarvelStage01DetachedBody*b,int kind,float dt,bool arg,int direction,void*out){
    assert(kind==MARVEL_PLAYER_WEB_LAND_RESET&&dt==0&&!arg&&direction==0&&out==NULL);
    b->callback_count++;return b->callback_ok;
}
''' + helper + "\n" + r'''
static bool route_test(MarvelStage01DetachedBody*b){
''' + route + tail + r'''
}
''' + table + r'''
typedef struct Fixture {
    MarvelStage01DetachedBody b;Input input;Lease lease;Plan plan;
} Fixture;
static void setup(Fixture*f,const MarvelNativeHeroClassSpec*s){
    *f=(Fixture){0};
    f->input.spec=s;f->lease.input=&f->input;f->plan.lease=&f->lease;f->b.plan=&f->plan;
    f->b.source_class=s;f->b.source_state_count=s->state_count;f->b.callback_ok=true;
    f->b.source_states[10]=(MarvelNativeHeroStateBinding){s->states+10,&f->b.player,10};
}
static void local_spec(Fixture*f,MarvelNativeHeroClassSpec*s,MarvelNativeHeroStateSpec*rows,
                       const char*declared,const char*resolved,bool virt){
    memset(rows,0,11*sizeof(*rows));rows[10]=(MarvelNativeHeroStateSpec){declared,resolved,virt};
    *s=(MarvelNativeHeroClassSpec){rows,11};setup(f,s);
}
int main(void){
    Fixture f;unsigned n=0,base=0,web=0;
    for(unsigned i=0;i<sizeof(all)/sizeof(*all);i++){
        const MarvelNativeHeroClassSpec*s=all[i];
        setup(&f,s);
        bool override=!strcmp(s->states[10].resolved,"WebUsingPlayer.StateLand");
        assert(route_test(&f.b)&&f.b.callback_count==(unsigned)override);
        override?web++:base++;n++;
        setup(&f,s);f.b.callback_ok=false;
        assert(route_test(&f.b)==!override&&f.b.callback_count==(unsigned)override);n++;
    }
    assert(base==13&&web==2);
    const MarvelNativeHeroClassSpec*s=all[0];
    setup(&f,s);f.b.plan=NULL;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.plan.lease=NULL;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.lease.input=NULL;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.b.source_class=all[1];assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.b.source_state_count--;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.b.source_states[10].source=all[1]->states+10;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.b.source_states[10].actual_owner=NULL;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);f.b.source_states[10].ordinal=9;assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    setup(&f,s);assert(!source_state_delegate(&f.b,s->state_count));n++;
    assert(!source_state_delegate(NULL,10));n++;
    MarvelNativeHeroClassSpec local;MarvelNativeHeroStateSpec rows[11];
    local_spec(&f,&local,rows,"Player.StateLand","Unknown.StateLand",true);assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    local_spec(&f,&local,rows,"Unknown.StateLand","Player.StateLand",true);assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    local_spec(&f,&local,rows,"Player.StateLand","Player.StateLand",false);assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    local_spec(&f,&local,rows,NULL,"Player.StateLand",true);assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    local_spec(&f,&local,rows,"Player.StateLand",NULL,true);assert(!route_test(&f.b)&&!f.b.callback_count);n++;
    printf("PASS: %u shared-land delegate fixture checks; original 13 base/2 web class metadata rows; no product actor or input\n",n);
}
'''
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)
    (p/"test.c").write_text(program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",
                    "-o",str(p/"test"),str(p/"test.c")],check=True)
    subprocess.run([str(p/"test")],check=True)
