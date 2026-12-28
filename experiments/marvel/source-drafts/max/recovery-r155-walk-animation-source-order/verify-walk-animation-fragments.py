#!/usr/bin/env python3
"""Exact extracted optional source fragments with isolated callback-order probes.
Unit fixtures only: no game actor, source material or controller input."""
import pathlib
import subprocess
import sys
import tempfile

src=pathlib.Path(sys.argv[1]).read_text()
start=src.index("static bool update_motion_anim(")
end=src.index("\nstatic bool reverse(",start)
motion=src[start:end]
i=src.index("/* Original #9779 at 00c4/00e6")
start=src.rfind("    if (!c->turningAround) {",0,i)
end=src.index("\n    if (!predicate(b,MARVEL_PLAYER_KO",i)
walk=src[start:end]
program=r'''#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture Fixture;
typedef struct Anim {bool finished;const char*name;Fixture*owner;} Anim;
typedef struct Character {Anim anim;bool turningAround;} Character;
typedef struct Player {Character c;} Player;
typedef struct MarvelStage01DetachedBody {Player player;Fixture*owner;} MarvelStage01DetachedBody;
struct Fixture {
    MarvelStage01DetachedBody body;
    int calls[12];unsigned count,fail_at;
    bool live,keep;
};
enum { N=1,W=2,S=3,R=4,P=5 };
static bool rec(Fixture*f,int k){
    assert(f->count<12);f->calls[f->count++]=k;return f->fail_at!=f->count;
}
static bool usable(const MarvelStage01DetachedBody*b){return b&&b->owner->live;}
static const char *animatorName(Anim*a){(void)rec(a->owner,N);return a->name;}
static bool info_clip(MarvelStage01DetachedBody*b,const char*name,char*out,size_t size){
    Fixture*f=b->owner;const char*value=NULL;int op=0;
    if(!strcmp(name,"WalkAnimation")){value="walk";op=W;}
    else if(!strcmp(name,"WalkStartAnimation")){value="start";op=S;}
    else if(!strcmp(name,"RunAnimation")){value="run";op=R;}
    else assert(false);
    if(!usable(b)||!rec(f,op))return false;
    assert(strlen(value)<size);strcpy(out,value);return true;
}
static bool anim_play(MarvelStage01DetachedBody*b,const char*name,bool keep){
    assert(!strcmp(name,"walk")||!strcmp(name,"run"));
    b->owner->keep=keep;return rec(b->owner,P);
}
''' + motion + r'''
static bool corrective_walk(MarvelStage01DetachedBody*b){
    Character*c=&b->player.c;char loop[128],start[128];
''' + walk + r'''
    return true;
}
static void init(Fixture*f,bool live,bool finished,bool turning,const char*name,unsigned fail){
    *f=(Fixture){.live=live,.fail_at=fail};
    f->body.owner=f;
    f->body.player.c=(Character){.anim={finished,name,f},.turningAround=turning};
}
static void expect(Fixture*f,unsigned n,const int*ops){
    assert(f->count==n);
    for(unsigned i=0;i<n;i++)assert(f->calls[i]==ops[i]);
}
int main(void){
    Fixture f;unsigned n=0;MarvelStage01DetachedBody*b=&f.body;
    init(&f,false,false,false,"walk",0);assert(!update_motion_anim(b,false));expect(&f,0,NULL);++n;
    init(&f,true,false,false,"other",0);assert(update_motion_anim(b,false));expect(&f,0,NULL);++n;
    init(&f,true,true,false,"walk",0);assert(update_motion_anim(b,false));expect(&f,2,(int[]){N,W});++n;
    init(&f,true,true,false,"other",0);assert(update_motion_anim(b,false)&&!f.keep);
    expect(&f,4,(int[]){N,W,W,P});++n;
    init(&f,true,true,false,"other",2);assert(!update_motion_anim(b,false));expect(&f,2,(int[]){N,W});++n;
    init(&f,true,true,false,"other",3);assert(!update_motion_anim(b,false));expect(&f,3,(int[]){N,W,W});++n;
    init(&f,true,true,false,"other",4);assert(!update_motion_anim(b,false));expect(&f,4,(int[]){N,W,W,P});++n;
    init(&f,true,true,false,"run",0);assert(update_motion_anim(b,true));expect(&f,2,(int[]){N,R});++n;
    init(&f,true,true,false,"other",0);assert(update_motion_anim(b,true)&&!f.keep);
    expect(&f,4,(int[]){N,R,R,P});++n;
    init(&f,true,true,false,NULL,0);assert(update_motion_anim(b,false));expect(&f,4,(int[]){N,W,W,P});++n;
    init(&f,true,true,true,"other",0);assert(corrective_walk(b));expect(&f,0,NULL);++n;
    init(&f,true,true,false,"walk",0);assert(corrective_walk(b));expect(&f,2,(int[]){N,W});++n;
    init(&f,true,true,false,"start",0);assert(corrective_walk(b));expect(&f,4,(int[]){N,W,N,S});++n;
    init(&f,true,true,false,"other",0);assert(corrective_walk(b)&&f.keep);
    expect(&f,6,(int[]){N,W,N,S,W,P});++n;
    init(&f,true,true,false,"other",2);assert(!corrective_walk(b));expect(&f,2,(int[]){N,W});++n;
    init(&f,true,true,false,"other",4);assert(!corrective_walk(b));expect(&f,4,(int[]){N,W,N,S});++n;
    init(&f,true,true,false,"other",5);assert(!corrective_walk(b));expect(&f,5,(int[]){N,W,N,S,W});++n;
    init(&f,true,true,false,"other",6);assert(!corrective_walk(b));expect(&f,6,(int[]){N,W,N,S,W,P});++n;
    printf("PASS: %u animation source-order fixture checks; no product actor or input\n",n);
}
'''
with tempfile.TemporaryDirectory() as d:
    path=pathlib.Path(d)
    (path/"test.c").write_text(program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",
                    "-o",str(path/"test"),str(path/"test.c")],check=True)
    subprocess.run([str(path/"test")],check=True)
