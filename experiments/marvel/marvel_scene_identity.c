#include "marvel_scene_identity.h"

static bool admitted(const Scene *s,const SceneObject *o)
{
    if(!s||!o||s->objectCount<0||s->objectCount>SCENE_MAX_OBJECTS) return false;
    /* On this lifecycle edge no dereference of a stale borrowed address.
     * Native objects move to earlier indexes when another object is removed. */
    for(int i=0;i<s->objectCount;++i) if(s->objects[i]==o) return true;
    return false;
}

bool marvel_scene_identity_bind(MarvelSceneIdentityOwner *v,SceneObject *o,MarvelSceneIdentity *out)
{
    uint64_t life;
    if(!v||!out||!v->slots||!v->capacity||v->capacity>UINT32_MAX||
       v->capacity>SIZE_MAX/sizeof *v->slots||!v->serial||!v->read_lifetime)
        return false;
    const Scene *const scene=v->scene;
    MarvelSceneIdentitySlot *const slots=v->slots;
    uint64_t *const serial=v->serial;
    const size_t capacity=v->capacity;
    if(!admitted(scene,o)||!v->read_lifetime(v->ctx,scene,o,&life)||!life||
       v->scene!=scene||v->slots!=slots||v->capacity!=capacity||v->serial!=serial||
       !admitted(scene,o))
        return false;
    size_t open=capacity;
    for(size_t i=0;i<capacity;++i){
        MarvelSceneIdentitySlot *s=slots+i;
        if(!s->id){
            if(open==capacity) open=i;
            continue;
        }
        if(s->body!=o) continue;
        if(s->owner_lifetime!=life) return false;
        *out=s->id;
        return true;
    }
    if(open==capacity||*serial>=UINT32_MAX) return false;
    ++*serial;
    const MarvelSceneIdentity id=(*serial<<32)|((uint64_t)open+1);
    slots[open]=(MarvelSceneIdentitySlot){.body=o,.owner_lifetime=life,.id=id};
    *out=id;
    return true;
}

bool marvel_scene_identity_resolve(const MarvelSceneIdentityOwner *v,MarvelSceneIdentity id,SceneObject **out)
{
    const uint32_t slot=(uint32_t)id;
    if(!v||!slot||!out||!v->slots||!v->scene||!v->read_lifetime||
       slot>v->capacity||v->capacity>SIZE_MAX/sizeof *v->slots)
        return false;
    const Scene *const scene=v->scene;
    if(scene->objectCount<0||scene->objectCount>SCENE_MAX_OBJECTS) return false;
    const MarvelSceneIdentitySlot *const slots=v->slots;
    const MarvelSceneIdentitySlot *const s=slots+(slot-1u);
    const MarvelSceneIdentitySlot captured=*s;
    if(captured.id!=id||!captured.body||!captured.owner_lifetime) return false;

    uint64_t life;
    if(!v->read_lifetime(v->ctx,scene,captured.body,&life)||life!=captured.owner_lifetime)
        return false;
    /* A synchronous owner visit is not proof the adapter slot still
     * refers to the captured incarnation. Never use a replacement body
     * merely because the lookup began with its predecessor's handle. */
    if(v->scene!=scene||v->slots!=slots||slot>v->capacity||
       scene->objectCount<0||scene->objectCount>SCENE_MAX_OBJECTS||
       s->id!=id||s->body!=captured.body||s->owner_lifetime!=life)
        return false;
    const int index=captured.body->index; /* captured lifetime still admitted */
    if(index<0||index>=scene->objectCount||scene->objects[index]!=captured.body)
        return false;
    *out=captured.body;
    return true;
}

bool marvel_scene_identity_retire(MarvelSceneIdentityOwner *v,SceneObject *o,uint64_t life)
{
    if(!v||!v->slots||!o||!life||v->capacity>SIZE_MAX/sizeof *v->slots)
        return false;
    for(size_t i=0;i<v->capacity;++i){
        MarvelSceneIdentitySlot *s=v->slots+i;
        if(!s->id||s->body!=o) continue;
        if(s->owner_lifetime!=life) return false;
        *s=(MarvelSceneIdentitySlot){0};
        return true;
    }
    return true;
}

bool marvel_scene_matches_team_special_reserve(const Scene *active,
    const MarvelSceneParticipants *participants,const MarvelSceneIdentityOwner *owner,
    const MarvelFixedHeroBinding *initiator,const MarvelFixedHeroBinding *reserve)
{
    if (!active||!participants||participants->count>MARVEL_SCENE_SEATS||
        !owner||owner->scene!=active||!initiator||!reserve||
        !initiator->actor||!reserve->actor||initiator->actor==reserve->actor)
        return false;
    const MarvelHeroSlotRef own=initiator->own, alternate=initiator->alternate;
    if (!own.seat||alternate.seat!=own.seat||reserve->own.seat!=alternate.seat||
        reserve->own.index!=alternate.index||own.index==alternate.index||
        own.index>=MARVEL_SCENE_HEROES_PER_SEAT||alternate.index>=MARVEL_SCENE_HEROES_PER_SEAT)
        return false;
    for (unsigned i=0;i<participants->count;++i)
        if (participants->seats[i].count>MARVEL_SCENE_HEROES_PER_SEAT)
            return false;
    if (marvel_scene_actor_at(participants,own.seat,own.index)!=initiator->actor||
        marvel_scene_actor_at(participants,alternate.seat,alternate.index)!=reserve->actor)
        return false;
    SceneObject *body,*partner;
    return marvel_scene_identity_resolve(owner,initiator->actor,&body)&&
        marvel_scene_identity_resolve(owner,reserve->actor,&partner)&&
        body!=partner&&body->kind==OBJ_PLAYER&&partner->kind==OBJ_PLAYER;
}
