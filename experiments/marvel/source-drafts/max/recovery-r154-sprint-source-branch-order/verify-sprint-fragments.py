#!/usr/bin/env python3
"""Isolated checks of exact patched branch excerpts, no product actor or input."""
import pathlib
import subprocess
import sys
import tempfile
src=pathlib.Path(sys.argv[1]).read_text()
i=src.index("    /* #9780 at 0230 skips the entire")
start=src.rfind("    MarvelSourceDirection d;",0,i)
end=src.index("\n    }",i)+len("\n    }")
prefix=src[start:end]
i=src.index("    /* #9780 at 044a:")
end=src.index("\n    float vertical;",i)
tail=src[i:end]
program=r'''#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
typedef struct Vec {float x,y;} MarvelSourceDirection;
static const MarvelSourceDirection zero={0,0};
enum { MARVEL_PLAYER_SPRINT_START=1, READ=2, MARVEL_PLAYER_SPRINT_UPDATE=3,
       DIR=4, MARVEL_PLAYER_SPRINT_ROOM_EXIT=5, NEXT=6 };
typedef struct Fixture {
    int calls[8];unsigned count;
    int fail; bool moved,exit;float sprint_dir;
    MarvelSourceDirection sample;
    unsigned state;
} Fixture;
static bool record(Fixture*b,int v){
    assert(b->count<8);b->calls[b->count++]=v;return b->fail!=v;
}
static bool visit(Fixture*b,int v,float dt,bool arg,MarvelSourceDirection z,void*out){
    (void)dt;(void)z;(void)out;
    if(v==MARVEL_PLAYER_SPRINT_UPDATE)b->moved=arg;
    return record(b,v);
}
static bool direction(Fixture*b,MarvelSourceDirection*out){
    if(!record(b,READ))return false;*out=b->sample;return true;
}
static bool read_dir(void*ctx,Fixture*b,float*out){
    assert(ctx==b);
    if(!record(b,DIR))return false;*out=b->sprint_dir;return true;
}
typedef struct Ops {void*ctx;bool(*read_sprint_direction)(void*,Fixture*,float*);} Ops;
static bool predicate(Fixture*b,int p,bool*out){
    if(!record(b,p))return false;*out=b->exit;return true;
}
static bool next(Fixture*b,unsigned state){b->state=state;return record(b,NEXT);}
static bool run_prefix(Fixture*b,float speed,float dt){
''' + prefix + r'''
    return true;
}
static bool run_tail(Fixture*b,MarvelSourceDirection d){
    const Ops o0={b,read_dir},*o=&o0;
    bool room_exit=false;float dir=0;
''' + tail + r'''
    return true;
}
static void order(Fixture*f,unsigned n,int a,int b,int c){
    assert(f->count==n);
    if(n>=1)assert(f->calls[0]==a);
    if(n>=2)assert(f->calls[1]==b);
    if(n>=3)assert(f->calls[2]==c);
}
int main(void){
    unsigned n=0;Fixture f={0};
    assert(run_prefix(&f,2,1));order(&f,0,0,0,0);++n;
    f=(Fixture){0};assert(run_prefix(&f,0,1)&&!f.moved);
    order(&f,3,1,2,3);++n;
    f=(Fixture){.sample={0,1}};assert(run_prefix(&f,-0.0f,1)&&f.moved);
    order(&f,3,1,2,3);++n;
    f=(Fixture){.fail=1};assert(!run_prefix(&f,0,1));order(&f,1,1,0,0);++n;
    f=(Fixture){.fail=2};assert(!run_prefix(&f,0,1));order(&f,2,1,2,0);++n;
    f=(Fixture){.fail=3};assert(!run_prefix(&f,0,1));order(&f,3,1,2,3);++n;
    f=(Fixture){0};assert(run_tail(&f,(MarvelSourceDirection){0,1})&&f.state==6);
    order(&f,2,5,6,0);++n;
    f=(Fixture){.exit=true};assert(run_tail(&f,(MarvelSourceDirection){.1f,-1})&&!f.state);
    order(&f,1,5,0,0);++n;
    f=(Fixture){.sprint_dir=1};assert(run_tail(&f,(MarvelSourceDirection){1,0})&&!f.state);
    order(&f,1,4,0,0);++n;
    f=(Fixture){.sprint_dir=1};assert(run_tail(&f,(MarvelSourceDirection){-1,0})&&f.state==6);
    order(&f,3,4,5,6);++n;
    f=(Fixture){.sprint_dir=1,.exit=true};
    assert(run_tail(&f,(MarvelSourceDirection){-1,0})&&!f.state);
    order(&f,2,4,5,0);++n;
    f=(Fixture){.sprint_dir=1};assert(run_tail(&f,(MarvelSourceDirection){.5f,.5f})&&!f.state);
    order(&f,1,4,0,0);++n;
    f=(Fixture){0};assert(run_tail(&f,(MarvelSourceDirection){0,0})&&!f.state);
    order(&f,0,0,0,0);++n;
    f=(Fixture){.fail=4};assert(!run_tail(&f,(MarvelSourceDirection){1,0}));
    order(&f,1,4,0,0);++n;
    f=(Fixture){.fail=5};assert(!run_tail(&f,(MarvelSourceDirection){0,-1}));
    order(&f,1,5,0,0);++n;
    f=(Fixture){.fail=6};assert(!run_tail(&f,(MarvelSourceDirection){0,1}));
    order(&f,2,5,6,0);++n;
    printf("PASS: %u exact local fragment checks; no product actor or input\n",n);
}
'''
# Fixture functions above use explicit separate stores after the callback guard.
program=program.replace("return false;*out=","return false;\n    *out=")
with tempfile.TemporaryDirectory() as d:
    path=pathlib.Path(d)
    (path/"test.c").write_text(program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",
                    "-o",str(path/"test"),str(path/"test.c")],check=True)
    subprocess.run([str(path/"test")],check=True)
