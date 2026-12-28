#include "marvel_original_scene_get_player.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture {
    MarvelOriginalScenePlayersRef ref;
    MarvelOriginalRepresentativeRef list,players[3],objects[3];
    size_t count;
    bool found,authorized,wrong_list,wrong_object,null_entry;
    unsigned preferred,active,used,fail_at,revoke_at;
    char trace[128];
} Fixture;
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_scene(void *ctx,const MarvelOriginalScenePlayersRef *r)
{
    Fixture *f=ctx;return f->authorized&&same(r->scene,f->ref.scene)&&same(r->dictionary,f->ref.dictionary)&&same(r->player_info,f->ref.player_info);
}
static bool owns_list(void *ctx,const MarvelOriginalScenePlayersRef *r,MarvelOriginalRepresentativeRef l)
{return owns_scene(ctx,r)&&same(((Fixture*)ctx)->list,l);}
static bool event(Fixture *f,char c)
{
    assert(f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;
    if(f->revoke_at==f->used)f->authorized=false;
    return f->fail_at!=f->used;
}
static bool lookup(void *ctx,const MarvelOriginalScenePlayersRef *r,bool *found,MarvelOriginalRepresentativeRef *list)
{
    Fixture *f=ctx;assert(owns_scene(ctx,r));*found=f->found;*list=f->list;
    if(f->wrong_list)++list->lifetime;
    return event(f,'D');
}
static bool step(void *ctx,MarvelOriginalRepresentativeRef list,size_t i,bool *end,MarvelOriginalRepresentativeRef *p)
{
    Fixture *f=ctx;assert(same(list,f->list));*end=i>=f->count;
    if(!*end)*p=f->null_entry&&i==0?(MarvelOriginalRepresentativeRef){0}:f->players[i];
    return event(f,(char)('0'+i));
}
static unsigned index_of(MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef *v)
{
    for(unsigned i=0;i<3;++i)if(same(r,v[i]))return i;
    assert(false);return 0;
}
static bool preferred(void *ctx,MarvelOriginalRepresentativeRef p,bool *v)
{Fixture *f=ctx;unsigned i=index_of(p,f->players);*v=(f->preferred&(1u<<i))!=0;return event(f,(char)('a'+i));}
static bool get_object(void *ctx,MarvelOriginalRepresentativeRef p,MarvelOriginalRepresentativeRef *g)
{Fixture *f=ctx;unsigned i=index_of(p,f->players);*g=f->objects[i];if(f->wrong_object)++g->lifetime;return event(f,(char)('g'+i));}
static bool owns_object(void *ctx,MarvelOriginalRepresentativeRef p,MarvelOriginalRepresentativeRef g)
{Fixture *f=ctx;return f->authorized&&same(g,f->objects[index_of(p,f->players)]);}
static bool active(void *ctx,MarvelOriginalRepresentativeRef g,bool *v)
{Fixture *f=ctx;unsigned i=index_of(g,f->objects);*v=(f->active&(1u<<i))!=0;return event(f,(char)('x'+i));}
static bool count(void *ctx,MarvelOriginalRepresentativeRef list,size_t *n)
{Fixture *f=ctx;assert(same(list,f->list));*n=f->count;return event(f,'C');}
static bool item(void *ctx,MarvelOriginalRepresentativeRef list,size_t i,MarvelOriginalRepresentativeRef *p)
{Fixture *f=ctx;assert(same(list,f->list)&&i==0&&f->count);*p=f->players[i];return event(f,'I');}
static MarvelOriginalScenePlayersOps ops(Fixture *f)
{return (MarvelOriginalScenePlayersOps){f,owns_scene,owns_list,lookup,step,preferred,get_object,owns_object,active,count,item};}
static Fixture make_fixture(int *ids)
{
    Fixture f={.ref={{ids,1},{ids+1,2},{ids+2,3}},.list={ids+3,4},.count=3,.found=true,.authorized=true};
    for(unsigned i=0;i<3;++i){f.players[i]=(MarvelOriginalRepresentativeRef){ids+4+i,5+i};f.objects[i]=(MarvelOriginalRepresentativeRef){ids+7+i,8+i};}return f;
}
static unsigned check(Fixture base,const char *trace,int expected)
{
    Fixture f=base;MarvelOriginalScenePlayersOps o=ops(&f);MarvelOriginalRepresentativeRef sentinel={&f,999},out=sentinel;
    MarvelOriginalRepresentativeRef want=expected<0?(MarvelOriginalRepresentativeRef){0}:f.players[expected];
    assert(marvel_original_scene_get_player(&f.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
    assert(!strcmp(f.trace,trace)&&same(out,want));
    unsigned passed=1;
    for(unsigned k=1;k<=f.used;++k){
        Fixture failure=base;failure.fail_at=k;o=ops(&failure);out=sentinel;
        assert(marvel_original_scene_get_player(&failure.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);
        assert(same(out,sentinel)&&failure.used==k&&!strncmp(failure.trace,trace,k));++passed;
        failure=base;failure.revoke_at=k;o=ops(&failure);out=sentinel;
        assert(marvel_original_scene_get_player(&failure.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);
        assert(same(out,sentinel)&&failure.used==k&&!strncmp(failure.trace,trace,k));++passed;
    }
    return passed;
}
int main(void)
{
    int ids[10];unsigned passed=0;Fixture base=make_fixture(ids);
    base.preferred=4;base.active=1;passed+=check(base,"D0a1b2c",2);
    base.preferred=3;passed+=check(base,"D0a",0);
    base.preferred=0;base.active=2;passed+=check(base,"D0a1b2c30gx1hy",1);
    base.active=0;passed+=check(base,"D0a1b2c30gx1hy2iz3CI",0);
    base.count=0;passed+=check(base,"D00C",-1);
    base.found=false;passed+=check(base,"D",-1);
    base.ref.player_info=(MarvelOriginalRepresentativeRef){0};passed+=check(base,"",-1);
    base=make_fixture(ids);MarvelOriginalScenePlayersOps o=ops(&base);
    MarvelOriginalRepresentativeRef sentinel={ids+9,99},out=sentinel;MarvelOriginalScenePlayersRef wrong=base.ref;wrong.dictionary.lifetime++;
    assert(marvel_original_scene_get_player(&wrong,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&same(out,sentinel)&&!base.used);++passed;
    base.wrong_list=true;
    assert(marvel_original_scene_get_player(&base.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,sentinel)&&!strcmp(base.trace,"D"));++passed;
    base=make_fixture(ids);base.null_entry=true;
    assert(marvel_original_scene_get_player(&base.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,sentinel)&&!strcmp(base.trace,"D0"));++passed;
    base=make_fixture(ids);base.wrong_object=true;
    assert(marvel_original_scene_get_player(&base.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,sentinel)&&!strcmp(base.trace,"D0a1b2c30g"));++passed;
    base=make_fixture(ids);base.preferred=1;o.game_object_active=NULL;
    assert(marvel_original_scene_get_player(&base.ref,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,base.players[0])&&!strcmp(base.trace,"D0a"));++passed;
    printf("PASS %u original Scene2d.GetPlayer cases\n",passed);return 0;
}
