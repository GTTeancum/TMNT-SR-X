#!/usr/bin/env python3
"""Extract exact patched local branches; unit checks only, no game actor or input."""
import pathlib
import subprocess
import sys
import tempfile
hero = pathlib.Path(sys.argv[1]).read_text()
first = pathlib.Path(sys.argv[2]).read_text()
marker = "/* #9628 checks the same retained _playerBotDir"
i = hero.index(marker)
st = hero.rfind("    if(out->x||out->y)return true;",0,i)
en = hero.index("\n}\n",i)
assert st >= 0
direction = hero[st:en]
marker = "/* #5398 returns immediately"
i = first.index(marker)
st = first.index("            if (!c->turningAround) {",i)
en = first.index("\n            }",st)+len("\n            }")
turn = first[st:en]
program = r'''#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
typedef struct Vec {float x,y;} Vec;
typedef struct Entry {Vec bot_direction;} Entry;
typedef struct Call {bool value,ok;unsigned count;} Call;
static bool authority(Call*r,void*b,bool*out) {
    (void)b;r->count++;*out=r->value;return r->ok;
}
static bool run_dir(Call*r,Vec*out,const Entry*e){
    void*b=NULL;bool auth;
''' + direction + r'''
}
typedef struct Pos {float x;} Pos;
typedef struct Obj {Pos pos;} Obj;
typedef struct Cls {char turnAnim[5];} Cls;
typedef struct Char {bool turningAround;const Cls*cls;Obj obj;} Char;
static bool flip(Call*b,bool v){b->count++;b->value=v;return b->ok;}
static bool run_turn(Call*b,const Char*c,Vec d) {
''' + turn + r'''
    return true;
}
int main(void){
    unsigned checks=0;
    const Entry zero={{0,0}},bot={{1,1}};
    Call a={false,false,0};Vec v={0,0};
    assert(run_dir(&a,&v,&zero)&&a.count==0&&v.x==0&&v.y==0);++checks;
    v=(Vec){1,0};
    assert(run_dir(&a,&v,&bot)&&a.count==0&&v.x==1&&v.y==0);++checks;
    v=(Vec){0,0};a=(Call){true,true,0};
    assert(run_dir(&a,&v,&bot)&&a.count==1&&v.x==1&&v.y==1);++checks;
    v=(Vec){0,0};a=(Call){false,true,0};
    assert(run_dir(&a,&v,&bot)&&a.count==1&&v.x==0&&v.y==0);++checks;
    v=(Vec){0,0};a=(Call){true,false,0};
    assert(!run_dir(&a,&v,&bot)&&a.count==1);++checks;
    const Cls empty={""},unavailable={"Turn"};
    Char c={true,&unavailable,{{5}}};a=(Call){false,true,0};
    assert(run_turn(&a,&c,(Vec){-1,0})&&a.count==0);++checks;
    c.turningAround=false;
    assert(!run_turn(&a,&c,(Vec){-1,0})&&a.count==0);++checks;
    c.cls=&empty;
    assert(run_turn(&a,&c,(Vec){-1,0})&&a.count==1&&a.value);++checks;
    a=(Call){true,true,0};
    assert(run_turn(&a,&c,(Vec){1,0})&&a.count==1&&!a.value);++checks;
    c.obj.pos.x=65536.f;a=(Call){true,true,0};
    assert(c.obj.pos.x + -.0001f == c.obj.pos.x);
    assert(run_turn(&a,&c,(Vec){-.0001f,0})&&a.count==1&&!a.value);++checks;
    c.obj.pos.x=5.f;a=(Call){false,false,0};
    assert(!run_turn(&a,&c,(Vec){-1,0})&&a.count==1);++checks;
    c.obj.pos.x=INFINITY;a=(Call){false,true,0};
    assert(!run_turn(&a,&c,(Vec){1,0})&&a.count==0);++checks;
    printf("PASS: %u exact local fragment checks; no product actor or input\n",checks);
}
'''
with tempfile.TemporaryDirectory() as d:
    path=pathlib.Path(d)
    (path/"test.c").write_text(program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",
        "-o",str(path/"test"),str(path/"test.c")],check=True)
    subprocess.run([str(path/"test")],check=True)
