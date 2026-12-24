#include "marvel_stage01_character_info.h"
#include <string.h>
#include <stdlib.h>
typedef struct Collect {
    MarvelCookedRoleField *rows;
    size_t count,cap;
} Collect;
static bool collect(void *ctx,const MarvelCookedRoleField *f)
{
    Collect *c=ctx;
    if (c->count==c->cap) return false;
    c->rows[c->count++]=*f;
    return true;
}
static const MarvelCookedRoleField *find(const MarvelStage01CharacterInfo *c,const char *owner,
    const char *name,const char *list,size_t ordinal)
{
    const MarvelCookedRoleField *found=NULL;
    if (!c || !c->source.data || !c->fields || !c->count || !name) return NULL;
    for (size_t i=0;i<c->count;++i) {
        const MarvelCookedRoleField *f=&c->fields[i];
        if (strcmp(f->owner,owner) || strcmp(f->name,name) ||
            (list?(f->depth!=1 || strcmp(f->list[0],list) || f->index[0]!=ordinal):f->depth!=0)) continue;
        if (found) return NULL;
        found=f;
    }
    return found;
}
const MarvelCookedRoleField *marvel_stage01_character_info_field(const MarvelStage01CharacterInfo *c,
    const char *field)
{ return find(c,"CharacterInfo",field,NULL,0); }
const MarvelCookedRoleField *marvel_stage01_character_info_attack_item(
    const MarvelStage01CharacterInfo *c,const char *list,size_t ordinal)
{
    if (!list || (strcmp(list,"Attack") && strcmp(list,"PowerAttack") && strcmp(list,"ParryAttack"))) return NULL;
    const MarvelCookedRoleField *count=marvel_stage01_character_info_field(c,list);
    if (!count || count->kind!=MARVEL_ROLE_LIST_COUNT || ordinal>=count->value.count) return NULL;
    const MarvelCookedRoleField *f=find(c,"CharacterAttackInfo","AttackID",list,ordinal);
    return f && f->kind==MARVEL_ROLE_GUID && f->width==2 ? f:NULL;
}
static bool text(const MarvelStage01CharacterInfo *c,const char *name,MarvelCookedBytes *out)
{
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,name);
    if (!f || f->kind!=MARVEL_ROLE_STRING || f->width!=1) return false;
    *out=f->value.text[0]; return true;
}
bool marvel_stage01_character_info_decode(MarvelCookedBytes bytes,uint64_t character_info,uint64_t owner,
    MarvelCookedRoleField *staging,size_t capacity,MarvelStage01CharacterInfo *out)
{
    if (!character_info || !owner || !staging || !capacity || !out) return false;
    Collect collect_ctx={staging,0,capacity};
    if (!marvel_cooked_character_info_read(bytes,collect,&collect_ctx)) return false;
    MarvelStage01CharacterInfo c={.character_info=character_info,.content_owner=owner,
        .source=bytes,.fields=staging,.count=collect_ctx.count};
    if (!text(&c,"InternalName",&c.internal_name) || !text(&c,"ActorTemplate",&c.actor_template) ||
        !text(&c,"AnimationSetPath",&c.animator) || !c.internal_name.size ||
        !c.actor_template.size || !c.animator.size) return false;
    *out=c; return true;
}
static bool count_field(void*ctx,const MarvelCookedRoleField*f){
 Collect*c=ctx;return f&&c->count<c->cap&&++c->count!=0;
}
bool marvel_stage01_character_info_decode_owned(MarvelCookedBytes bytes,uint64_t id,uint64_t owner,
 size_t limit,MarvelCookedRoleField**storage,MarvelStage01CharacterInfo*out){
 if(!id||!owner||!limit||!storage||*storage||!out)return false;
 Collect count={.cap=limit};
 if(!marvel_cooked_character_info_read(bytes,count_field,&count)||!count.count||count.count>SIZE_MAX/sizeof(MarvelCookedRoleField))return false;
 MarvelCookedRoleField*rows=calloc(count.count,sizeof *rows);if(!rows)return false;
 MarvelStage01CharacterInfo value;
 if(!marvel_stage01_character_info_decode(bytes,id,owner,rows,count.count,&value)||value.count!=count.count){
  free(rows);return false;
 }
 *storage=rows;*out=value;return true;
}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b)
{ return a.size==b.size && a.data && b.data && !memcmp(a.data,b.data,a.size); }
bool marvel_stage01_character_info_matches_body(const MarvelStage01CharacterInfo *c,
    const MarvelStage01CharacterInfoOwner *owner,uint64_t participant,uint64_t hero_info,
    const MarvelStage01BodyLease *body)
{
    if (!c || !owner || !owner->owns_loaded_character_info || !owner->owns_selected_character_info ||
        !participant || !hero_info || !body || !body->input ||
        c->character_info!=body->input->source.character_info ||
        !equal(c->actor_template,body->input->source.actor_template_key) ||
        !equal(c->animator,body->input->source.character_animator_key) ||
        !owner->owns_loaded_character_info(owner->ctx,c) ||
        !owner->owns_selected_character_info(owner->ctx,participant,hero_info,c)) return false;
    return marvel_stage01_body_input_lease_matches(body,body->input,body->input->source.template_id,
        body->template_lease,body->input->source.actor_template_key);
}
