#include "marvel_stage01_enemy_eager_reach.h"
#include <limits.h>
#include <math.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,const char*b)
{return a.size==strlen(b)&&(!a.size||(a.data&&!memcmp(a.data,b,a.size)));}
static bool checked_name(const AnimSet*s,uint32_t at,const char**out)
{
    if(!s||!s->hdr||!s->strings||at>=s->hdr->stringBytes||!memchr(s->strings+at,0,s->hdr->stringBytes-at))return false;
    *out=s->strings+at;return true;
}
static unsigned char fold(unsigned char c){return c>='A'&&c<='Z'?c+32:c;}
static bool same_clip(const char*s,MarvelCookedBytes a)
{
    if(!a.data||strlen(s)!=a.size)return false;
    for(size_t i=0;i<a.size;++i)if(fold((unsigned char)s[i])!=fold(a.data[i]))return false;
    return true;
}
static bool combine(Rect a,Rect b,Rect*out)
{
    int64_t x=a.x<b.x?a.x:b.x,y=a.y<b.y?a.y:b.y,ar=(int64_t)a.x+a.w,br=(int64_t)b.x+b.w;
    int64_t ab=(int64_t)a.y+a.h,bb=(int64_t)b.y+b.h,w=(ar>br?ar:br)-x,h=(ab>bb?ab:bb)-y;
    if(w<INT_MIN||w>INT_MAX||h<INT_MIN||h>INT_MAX)return false;
    *out=(Rect){(int)x,(int)y,(int)w,(int)h};return true;
}
static bool add(Rect*dst,Rect v)
{
    if(rectIsEmpty(*dst)){*dst=v;return true;}
    return combine(*dst,v,dst);
}
static bool clip_geometry(const AnimSet*s,MarvelCookedBytes label,const char*box,Rect*out,bool*found)
{
    if(!s||!s->hdr||!s->anims||!s->frames||!out||!found)return false;
    *out=(Rect){0};*found=false;
    for(unsigned i=0;i<s->hdr->animCount;++i){
        const TanmAnim*a=s->anims+i;const char*n;
        if(!checked_name(s,a->name,&n))return false;
        if(!same_clip(n,label))continue;
        if(*found)return false; /* Native/source names must identify one exact occurrence. */
        *found=true;
        if(a->firstFrame>s->hdr->frameCount||a->frameCount>s->hdr->frameCount-a->firstFrame)return false;
        for(unsigned j=0;j<a->frameCount;++j){
            const TanmFrame*f=s->frames+a->firstFrame+j;
            if(f->boxFirst>s->hdr->boxCount||f->attackCount>s->hdr->boxCount-f->boxFirst||
                (f->attackCount&&!s->boxes))return false;
            for(unsigned k=0;k<f->attackCount;++k){
                const TanmBox*b=s->boxes+f->boxFirst+k;
                if(!checked_name(s,b->name,&n))return false;
                if(!strcmp(n,box)&&!add(out,(Rect){b->x,b->y,b->w,b->h}))return false;
            }
        }
    }
    return true;
}
static MarvelCookedBytes member(const MarvelCookedAttackGroup*g,int i)
{return i==0?g->start:i==1?g->loop:g->recovery;}
static MarvelCookedBytes clip(const MarvelCookedAttackRow*r,int i,unsigned flags)
{
    MarvelCookedBytes a=member(r->group+MARVEL_ATTACK_AERIAL,i),alt=member(r->group+MARVEL_ATTACK_AERIAL_ALT,i);
    if((flags&1)&&a.size)return (flags&2)&&alt.size?alt:a;
    /* Original moving selector ANDs literal zero, cannot reach moving group. */
    a=member(r->group+MARVEL_ATTACK_NORMAL,i);alt=member(r->group+MARVEL_ATTACK_NORMAL_ALT,i);
    return (flags&2)&&alt.size?alt:a;
}
bool marvel_stage01_enemy_attack_reach(const MarvelCookedAttackRow*r,const AnimSet*primary,const AnimSet*equipment,
    unsigned flags,const MarvelStage01EnemyReachOps*ops,Rect*out,Range*depth)
{
    if(!r||!out||!depth||r->kind<MARVEL_ATTACK_MELEE||r->kind>MARVEL_ATTACK_PLAYER||
       (flags&~3u)||!isfinite(r->depth[0])||!isfinite(r->depth[1]))return false;
    Rect reach={0};
    if(r->reach_override_enabled)reach=(Rect){r->reach_rect[0],r->reach_rect[1],r->reach_rect[2],r->reach_rect[3]};
    else{
        if(!primary||!ops||!ops->read_equipment_clip||!ops->read_projectile)return false;
        for(int i=0;i<3;++i){
            MarvelCookedBytes k=clip(r,i,flags);if(!k.size)continue;
            const char*box=eq(k,"Attackgrabstart")||eq(k,"Grabstart")||eq(k,"Divinggrab")||eq(k,"Divinggrabstart")?"GrabBox":"";
            Rect v;bool found;
            if(!clip_geometry(primary,k,box,&v,&found))return false;
            if(!found)continue;
            MarvelCookedBytes e={0};
            if(!ops->read_equipment_clip(ops->ctx,k,&e))return false;
            if(e.size&&equipment){
                Rect extra;
                if(!clip_geometry(equipment,e,"",&extra,&found))return false;
                /* Original union even if either rectangle is empty. */
                if(found&&!combine(v,extra,&v))return false;
            }
            if(!rectIsEmpty(v)&&!add(&reach,v))return false;
        }
        if(r->reach_adds_projectile){
            MarvelCookedReader reader={r->projectile_steps,0};
            for(size_t i=0;i<r->projectile_count;++i){
                MarvelCookedProjectileStep p;const MarvelCookedAttackRow*q=NULL;
                if(!marvel_cooked_attack_projectile_step(&reader,&p)||!ops->read_projectile(ops->ctx,&p,&q))return false;
                if(q){
                    int64_t x=(int64_t)q->tail.projectile.reach+p.range_adjustment;
                    if(q->kind!=MARVEL_ATTACK_PROJECTILE||x<INT_MIN||x>INT_MAX||
                       !add(&reach,(Rect){(int)x,0,50,20}))return false;
                }
            }
            if(reader.at!=reader.bytes.size)return false;
        }
    }
    *out=reach;*depth=(Range){r->depth[0],r->depth[1]};return true;
}
bool marvel_stage01_enemy_available_layers(bool ranged,bool limited,Rect reach,float close,float medium,float far,unsigned*out)
{
    if(!out||!isfinite(close)||!isfinite(medium)||!isfinite(far))return false;
    unsigned layers=5;
    if(ranged&&limited){
        float low=(float)reach.x-32.f,high=(float)((int64_t)reach.x+reach.w)+32.f;
        layers=(low<close&&high>=close?1u:0u)|(low<medium&&high>=medium?2u:0u)|(low<far&&high>=far?4u:0u);
        if(!layers)layers=1;
    }
    *out=layers;return true;
}
typedef struct {MarvelStage01EnemyReachOwner*o;MarvelStage01LiveCharacter*a;} Visit;
static bool equip(void*ctx,MarvelCookedBytes k,MarvelCookedBytes*out)
{Visit*v=ctx;return v->o->read_equipment_clip(v->o->ctx,v->a,k,out);}
static bool projectile(void*ctx,const MarvelCookedProjectileStep*p,const MarvelCookedAttackRow**out)
{
    Visit*v=ctx;const MarvelNativeAttackOwner*g=v->o->attacks;
    static const char tag[]="ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.ProjectileAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]";
    /* Exact typed parser already consumed this wrapper and all three GUIDs.
     * Retain source getter Init side effect through the real global owner. */
    MarvelCookedRoleField f={.kind=MARVEL_ROLE_GUID,.width=3,.wire_type={(const uint8_t*)tag,sizeof tag-1}};
    f.value.guid[0]=p->indexed;f.value.guid[1]=p->id;f.value.guid[2]=p->derived_id;
    const AttackStats*actual=NULL;size_t ord=SIZE_MAX;
    if(!marvel_native_attack_owner_read(g,&f,MARVEL_ATTACK_CAST_PROJECTILE,&ord,&actual))return false;
    if(!actual){*out=NULL;return true;}
    MarvelAttackEmissionObservation edge;
    if(marvel_attack_lineage_verify_occurrence(&g->lineage,ord,actual,&edge)!=MARVEL_ATTACK_LINEAGE_OK||
       edge.source_ordinal>=g->catalog.count)return false;
    const MarvelCookedAttackRow*q=&g->catalog.occurrences[edge.source_ordinal].row;
    if(q->kind!=MARVEL_ATTACK_PROJECTILE||memcmp(q->id.identity,p->derived_id.identity,16))return false;
    *out=q;return true;
}
bool marvel_stage01_enemy_live_attack_reach(void*ctx,MarvelStage01LiveCharacter*a,const AttackStats*p,Rect*out,Range*depth)
{
    MarvelStage01EnemyReachOwner*o=ctx;
    if(!o||!a||!p||!o->attacks||!marvel_native_attack_owner_still_live(o->attacks)||
       !o->owns_actor_and_animators||!o->owns_actor_and_animators(o->ctx,a)||!o->read_current_attack_flags||
       !o->read_equipment_clip)return false;
    const MarvelNativeAttackOwner*g=o->attacks;const MarvelCookedAttackRow*r=NULL;
    for(size_t i=0;i<(size_t)g->list.count;++i)if(g->list.attacks+i==p){
        MarvelAttackEmissionObservation edge;
        if(marvel_attack_lineage_verify_occurrence(&g->lineage,i,p,&edge)!=MARVEL_ATTACK_LINEAGE_OK||
           edge.source_ordinal>=g->catalog.count)return false;
        r=&g->catalog.occurrences[edge.source_ordinal].row;break;
    }
    if(!r)return false;
    unsigned flags=0;
    if(!o->read_current_attack_flags(o->ctx,a,&flags))return false;
    Visit visit={o,a};MarvelStage01EnemyReachOps ops={&visit,equip,projectile};
    return marvel_stage01_enemy_attack_reach(r,a->animated.anim_data,a->input.equipment,flags,&ops,out,depth);
}
