#include "marvel_stage01_character_info.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static MarvelCookedBytes file(const char *p)
{
    FILE *f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>1);
    rewind(f);uint8_t *b=malloc((size_t)n+1);assert(b);
    assert(fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);b[n]=0;
    return (MarvelCookedBytes){b,(size_t)n};
}
static bool reject(void *ctx,const MarvelCookedRoleField *f)
{
    size_t *n=ctx;(void)f;return (*n)++<20;
}
static bool accept(void *ctx,const MarvelCookedRoleField *f)
{ size_t *n=ctx;(void)f;++*n;return true; }
static bool expected(const MarvelStage01CharacterInfo *c,const char *field,const char *s)
{
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,field);
    return f && f->kind==MARVEL_ROLE_STRING && f->width==1 &&
        marvel_cooked_string_equals(f->value.text[0],s);
}
static void list(const MarvelStage01CharacterInfo *c,const char *name,size_t count)
{
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,name);
    assert(f && f->kind==MARVEL_ROLE_LIST_COUNT && f->value.count==count);
    for (size_t i=0;i<count;++i)assert(marvel_stage01_character_info_attack_item(c,name,i));
    assert(!marvel_stage01_character_info_attack_item(c,name,count));
}
int main(int argc,char **argv)
{
    assert(argc>=3);
    for (int i=1;i<argc;++i) {
        MarvelCookedBytes b=file(argv[i]);
        MarvelCookedRoleField *fields=calloc(512,sizeof *fields);assert(fields);
        MarvelStage01CharacterInfo c={0};
        assert(marvel_stage01_character_info_decode(b,(uint64_t)i,1,fields,512,&c));
        assert(c.count>130 && c.character_info==(uint64_t)i);
        if (marvel_cooked_string_equals(c.internal_name,"Nova")) {
            assert(expected(&c,"ActorTemplate","Player\\Nova"));
            assert(expected(&c,"IdleAnimation","Idle") && expected(&c,"WalkAnimation","Walk") &&
                expected(&c,"WalkStartAnimation","Walkstart") && expected(&c,"WalkEndAnimation","Walkend") &&
                expected(&c,"SprintStopAnimation","Sprintend"));
            list(&c,"Attack",3);list(&c,"PowerAttack",3);list(&c,"ParryAttack",0);
        } else if (marvel_cooked_string_equals(c.internal_name,"Spiderman")) {
            assert(expected(&c,"ActorTemplate","Player\\Spiderman"));
            assert(expected(&c,"IdleAnimation","Idle") && expected(&c,"WalkAnimation","Walk") &&
                expected(&c,"WalkStartAnimation","Walkstart") && expected(&c,"WalkEndAnimation","") &&
                expected(&c,"SprintStopAnimation","Sprintend"));
            list(&c,"Attack",4);list(&c,"PowerAttack",1);list(&c,"ParryAttack",0);
        }
        size_t n=0;
        assert(!marvel_cooked_character_info_read((MarvelCookedBytes){b.data,b.size-1},accept,&n));
        n=0;assert(!marvel_cooked_character_info_read((MarvelCookedBytes){b.data,b.size+1},accept,&n));
        n=0;assert(!marvel_cooked_character_info_read(b,reject,&n));
        MarvelStage01CharacterInfo untouched={.character_info=UINT64_MAX};
        assert(!marvel_stage01_character_info_decode(b,1,1,fields,10,&untouched));
        assert(untouched.character_info==UINT64_MAX);
        printf("%.*s: %zu bytes, %zu original typed fields, exact EOF and negatives\n",
            (int)c.internal_name.size,c.internal_name.data,b.size,c.count);
        free(fields);free((void *)b.data);
    }
    return 0;
}
