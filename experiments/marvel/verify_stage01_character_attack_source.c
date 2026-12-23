#include "marvel_stage01_character_info.h"
#include "marvel_stage01_guid_attack_lease.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static MarvelCookedBytes file(const char *p)
{
    FILE *f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
    assert(n>0);uint8_t *b=malloc((size_t)n);assert(b);
    assert(fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
typedef struct Counts { size_t found,empty,missing; } Counts;
static void check(Counts *stats,const MarvelCookedAttackCatalog *catalog,
    const MarvelCookedRoleField *f,MarvelStage01GlobalAttackCast cast)
{
    assert(f);MarvelStage01GuidAttackSource source;
    MarvelStage01GuidAttackResult r=marvel_stage01_guid_attack_source(catalog,f,cast,&source);
    if (r==MARVEL_GUID_ATTACK_FOUND) ++stats->found;
    else if (r==MARVEL_GUID_ATTACK_EMPTY) ++stats->empty;
    else if (r==MARVEL_GUID_ATTACK_MISSING) ++stats->missing;
    else assert(!"invalid authored attack reference or actual source class");
}
static void group(Counts *stats,const MarvelCookedAttackCatalog *a,const MarvelStage01CharacterInfo *c,const char *key)
{
    const MarvelCookedRoleField *n=marvel_stage01_character_info_field(c,key);
    assert(n && n->kind==MARVEL_ROLE_LIST_COUNT);
    for (size_t i=0;i<n->value.count;++i)
        check(stats,a,marvel_stage01_character_info_attack_item(c,key,i),MARVEL_ATTACK_CAST_PLAYER);
}
static bool empty(const MarvelCookedRoleField *f)
{
    assert(f && f->kind==MARVEL_ROLE_GUID && f->width==2);
    MarvelCookedGuid g={0};return !memcmp(&g,&f->value.guid[1],sizeof g);
}
static const MarvelCookedRoleField *body_field(const MarvelStage01BodyInput *b,const char *owner,
    const char *name,const char *list,size_t ordinal)
{
    for (size_t i=0;i<b->field_count;++i) {
        const MarvelCookedRoleField *f=&b->fields[i];
        if (!strcmp(f->owner,owner) && !strcmp(f->name,name) &&
            (list?(f->depth==1 && !strcmp(f->list[0],list)&&f->index[0]==ordinal):f->depth==0))return f;
    }
    return NULL;
}
int main(int argc,char **argv)
{
    assert(argc==6);
    MarvelCookedBytes raw=file(argv[1]);
    MarvelCookedAttackOccurrence *rows=calloc(1024,sizeof *rows);assert(rows);
    MarvelCookedAttackCatalog catalog={0};assert(marvel_cooked_attack_catalog_read(raw,rows,1024,&catalog));
    for (int i=2;i<6;i+=2) {
        MarvelCookedBytes ci=file(argv[i]),body=file(argv[i+1]);
        MarvelCookedRoleField *cf=calloc(512,sizeof *cf),*bf=calloc(256,sizeof *bf);assert(cf&&bf);
        MarvelStage01CharacterInfo c;
        assert(marvel_stage01_character_info_decode(ci,(uint64_t)i,1,cf,512,&c));
        MarvelStage01BodySource bs={.character_info=(uint64_t)i,.template_id=(uint64_t)i,.content_owner=1,
            .actor_template_key=c.actor_template,.character_animator_key=c.animator,.payload=body};
        MarvelStage01BodyInput b;
        assert(marvel_stage01_body_input_decode(&bs,bf,256,&b));
        Counts stats={0};
        group(&stats,&catalog,&c,"Attack");
        static const char *base[]={"AttackFinisher","HeavySwingAttack","HeavySwingAttackFullyCharged","AirAttack","TackleAttack"};
        for (size_t j=0;j<sizeof base/sizeof base[0];++j)
            check(&stats,&catalog,marvel_stage01_character_info_field(&c,base[j]),MARVEL_ATTACK_CAST_PLAYER);
        const MarvelCookedRoleField *dodge=marvel_stage01_character_info_field(&c,"DodgeTackleAttack");
        bool fallback=empty(dodge);
        if (!fallback) check(&stats,&catalog,dodge,MARVEL_ATTACK_CAST_PLAYER);
        group(&stats,&catalog,&c,"PowerAttack");
        check(&stats,&catalog,marvel_stage01_character_info_field(&c,"SpecialAttack"),MARVEL_ATTACK_CAST_PLAYER);
        check(&stats,&catalog,marvel_stage01_character_info_field(&c,"SprintPassiveAttack"),MARVEL_ATTACK_CAST_PLAYER);
        group(&stats,&catalog,&c,"ParryAttack");
        if (b.type==MARVEL_BODY_TEMPLATE_NOVA) {
            const MarvelCookedRoleField *n=body_field(&b,"Nova","NovaForceAttacks",NULL,0);
            assert(n&&n->kind==MARVEL_ROLE_LIST_COUNT);
            for (size_t j=0;j<n->value.count;++j)
                check(&stats,&catalog,body_field(&b,"CharacterAttackInfo","AttackID","NovaForceAttacks",j),MARVEL_ATTACK_CAST_PLAYER);
        } else {
            check(&stats,&catalog,body_field(&b,"WebUsingPlayer","WebPullCapturedAttack",NULL,0),MARVEL_ATTACK_CAST_MELEE);
            check(&stats,&catalog,body_field(&b,"WebUsingPlayer","WebPullGrazedAttack",NULL,0),MARVEL_ATTACK_CAST_MELEE);
            check(&stats,&catalog,marvel_stage01_character_info_field(&c,"SwingingKickAttack"),MARVEL_ATTACK_CAST_PLAYER);
            check(&stats,&catalog,body_field(&b,"Spiderman","WebPullDeliveredAttack",NULL,0),MARVEL_ATTACK_CAST_PLAYER);
        }
        assert(stats.found && !stats.missing);
        printf("%.*s: SetupAttacks exact source getter classes found=%zu empty=%zu dodge-fallback=%d (no native runtime claim)\n",
            (int)c.internal_name.size,c.internal_name.data,stats.found,stats.empty,fallback);
        free(cf);free(bf);free((void *)ci.data);free((void *)body.data);
    }
    free(rows);free((void *)raw.data);return 0;
}
