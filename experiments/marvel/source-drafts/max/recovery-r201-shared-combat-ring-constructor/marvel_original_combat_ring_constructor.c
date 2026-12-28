#include "marvel_original_combat_ring_constructor.h"
#include <stddef.h>
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool add_slot(const MOOriginalCombatAddSlotOps *o,MOCombatRing *r,const MORingAddSlotOccurrence *q,MORingSlotKind kind,MOCombatRingSlot *slot,MOCombatRingSlots *retained,MOCombatRingSlot **out)
{
    if (!out) return false;
    *out=NULL;
    MOCombatRingSlots *array=NULL;int32_t id;
    if (!o || !r || !q || !slot || (kind!=MO_RING_ATTACK_SLOT && kind!=MO_RING_WAIT_SLOT) ||
        !CALL(o,owns_add_slot,r,q,kind,slot) || !CALL(o,slots_field,r,&array) || !array ||
        (retained && array!=retained) || !CALL(o,slot_id,slot,&id) ||
        !CALL(o,write_slot,array,id,slot)) return false;
    *out=slot;
    return true;
}
bool marvel_original_combat_ring_add_slot(const MOOriginalCombatAddSlotOps *o,MOCombatRing *r,const MORingAddSlotOccurrence *q,MORingSlotKind kind,MOCombatRingSlot *slot,MOCombatRingSlot **out)
{return add_slot(o,r,q,kind,slot,NULL,out);}
static bool added(const MOOriginalCombatRingConstructorOps *o,MOCombatRing *r,const MORingConstructorOccurrence *q,MORingSlotKind kind,MOCombatRingSlot *slot,MOCombatRingSlots *array,MORingSlotField f,MOCombatRingSlot *seen[10],unsigned n)
{
    if (!slot) return false;
    for(unsigned i=0;i<n;++i) if(seen[i]==slot) return false;
    const MORingAddSlotOccurrence *add=NULL;MOCombatRingSlot *result=NULL;
    if (!CALL(o,claim_add_slot,r,q,kind,slot,&add) || !add ||
        !add_slot(o->add,r,add,kind,slot,array,&result) || result!=slot ||
        !CALL(o,store_slot_field,r,f,result)) return false;
    seen[n]=result;return true;
}
bool marvel_original_combat_ring_constructor(const MOOriginalCombatRingConstructorOps *o,MOCombatRing *r,const MORingConstructorOccurrence *q,MOJumpActor *owner)
{
    MOCombatRingSlots *array=NULL;MOCombatRingSlot *seen[10]={0},*slot=NULL;
    MOJumpSettings *s=NULL;MOCombatGameInfo *g=NULL;MOOriginalDifficultyInt difficulty;int32_t mode;
    const MORingReallocateOccurrence *rq=NULL;
    if (!o || !r || !q || !owner || !CALL(o,owns_constructor,r,q,owner) ||
        !CALL(o,new_slots,r,10,&array) || !array || !CALL(o,store_slots,r,array) ||
        !CALL(o,object_ctor,r) || !CALL(o,store_owner,r,owner)) return false;
    /* Exact unrolled original generic class constructor occurrences,
     * not authored room/wave/hero positions. Each reads fresh settings. */
    static const struct {float direction;int32_t id,layer;MORingAttackOffset offset;MORingSlotField field;} attacks[]={
        {-1.f,0,1,MO_RING_CLOSE_OFFSET,MO_RING_CLOSE_LEFT},{1.f,1,1,MO_RING_CLOSE_OFFSET,MO_RING_CLOSE_RIGHT},
        {-1.f,2,2,MO_RING_MEDIUM_OFFSET,MO_RING_MEDIUM_LEFT},{1.f,3,2,MO_RING_MEDIUM_OFFSET,MO_RING_MEDIUM_RIGHT},
        {-1.f,4,4,MO_RING_FAR_OFFSET,MO_RING_FAR_LEFT},{1.f,5,4,MO_RING_FAR_OFFSET,MO_RING_FAR_RIGHT}};
    for(unsigned i=0;i<6;++i){
        float offset;
        if (!CALL(o,game_settings,&s) || !s || !CALL(o,attack_offset,s,attacks[i].offset,&offset) ||
            !CALL(o,new_attack_slot,r,0,attacks[i].direction,attacks[i].id,offset,attacks[i].layer,&slot) ||
            !added(o,r,q,MO_RING_ATTACK_SLOT,slot,array,attacks[i].field,seen,i)) return false;
    }
    static const struct {float x,y;int32_t id;MORingSlotField field;} waits[]={
        {-1.f,-1.f,6,MO_RING_WAIT_TL},{1.f,-1.f,8,MO_RING_WAIT_TR},{-1.f,1.f,7,MO_RING_WAIT_BL},{1.f,1.f,9,MO_RING_WAIT_BR}};
    for(unsigned i=0;i<4;++i){
        MOJumpVec2 offset,direction,result;
        if (!CALL(o,game_settings,&s) || !s || !CALL(o,wait_offset,s,&offset) ||
            !CALL(o,vector2_ctor,waits[i].x,waits[i].y,&direction) ||
            !CALL(o,vector2_multiply,offset,direction,&result) ||
            !CALL(o,new_wait_slot,r,2,result,waits[i].id,1,&slot) ||
            !added(o,r,q,MO_RING_WAIT_SLOT,slot,array,waits[i].field,seen,i+6)) return false;
    }
    return CALL(o,game_settings,&s) && s && CALL(o,attack_slots,s,&difficulty) &&
        CALL(o,game_info,&g) && g && CALL(o,difficulty_setting,g,&mode) &&
        CALL(o,store_max_attack_occupants,r,marvel_original_difficulty_int_get(difficulty,mode)) &&
        o->reallocate && CALL(o,claim_reallocate,r,q,o->reallocate,&rq) && rq &&
        marvel_original_combat_ring_reallocate(o->reallocate,r,rq);
}
#undef CALL
