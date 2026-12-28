#!/usr/bin/env python3
"""Exact extracted local source branch tests, no game actor or input."""
import pathlib
import subprocess
import sys
import tempfile

src=pathlib.Path(sys.argv[1]).read_text()
i=src.index("/* #9778 at 0201: Idlewait")
start=src.rfind("        if (c->anim.finished) {",0,i)
end=src.index("\n        }",i)+len("\n        }")
assert start>=0
fragment=src[start:end]
program=r'''#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture Fixture;
typedef struct Anim {bool finished;const char*name;Fixture*owner;} Anim;
typedef struct Character {Anim anim;} Character;
typedef struct Body {Character c;Fixture*owner;} Body;
struct Fixture {Body body;int calls[8];unsigned count;bool field_ok,play_ok;};
enum { N=1,S=2,I=3,P=4 };
static void rec(Fixture*f,int k){assert(f->count<8);f->calls[f->count++]=k;}
static const char *animatorName(Anim*a){rec(a->owner,N);return a->name;}
static bool name_is(Body*b,const char*key){
    const char*n=animatorName(&b->c.anim);
    return n&&key&&!strcmp(n,key);
}
static bool info_clip(Body*b,const char*name,char*out,size_t size){
    rec(b->owner,S);assert(!strcmp(name,"SprintStopAnimation"));
    if(!b->owner->field_ok)return false;
    assert(size>4);strcpy(out,"stop");return true;
}
static const char *marvel_stage01_first_live_idle_anim(Character*c){
    rec(c->anim.owner,I);return "idle";
}
static bool anim_play(Body*b,const char*name,bool keep){
    rec(b->owner,P);assert(!strcmp(name,"idle")&&!keep);return b->owner->play_ok;
}
static bool run(Body*b){Character*c=&b->c;
''' + fragment + r'''
    return true;
}
static void init(Fixture*f,bool finished,const char*name,bool field,bool play){
    *f=(Fixture){.field_ok=field,.play_ok=play};
    f->body.owner=f;f->body.c.anim=(Anim){finished,name,f};
}
static void expect(Fixture*f,unsigned n,const int*ops){
    assert(f->count==n);for(unsigned i=0;i<n;i++)assert(f->calls[i]==ops[i]);
}
int main(void){
    Fixture f;Body*b=&f.body;unsigned n=0;
    init(&f,false,"Idlewait",false,false);assert(run(b));expect(&f,0,NULL);++n;
    init(&f,true,"Idlewait",false,true);assert(run(b));expect(&f,3,(int[]){N,I,P});++n;
    init(&f,true,"stop",true,true);assert(run(b));expect(&f,5,(int[]){N,N,S,I,P});++n;
    init(&f,true,"other",true,true);assert(run(b));expect(&f,3,(int[]){N,N,S});++n;
    init(&f,true,"other",false,true);assert(!run(b));expect(&f,3,(int[]){N,N,S});++n;
    init(&f,true,"Idlewait",false,false);assert(!run(b));expect(&f,3,(int[]){N,I,P});++n;
    init(&f,true,"stop",true,false);assert(!run(b));expect(&f,5,(int[]){N,N,S,I,P});++n;
    init(&f,true,NULL,true,true);assert(run(b));expect(&f,3,(int[]){N,N,S});++n;
    printf("PASS: %u Idle source-order fixture checks; no product actor or input\n",n);
}
'''
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)
    (p/"test.c").write_text(program)
    subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",
                    "-o",str(p/"test"),str(p/"test.c")],check=True)
    subprocess.run([str(p/"test")],check=True)
