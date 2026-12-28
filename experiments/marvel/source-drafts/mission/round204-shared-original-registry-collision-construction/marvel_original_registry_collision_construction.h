#ifndef MARVEL_ORIGINAL_REGISTRY_COLLISION_CONSTRUCTION_H
#define MARVEL_ORIGINAL_REGISTRY_COLLISION_CONSTRUCTION_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalRegistryConstructorRef {
    MarvelOriginalRepresentativeRef registry,actual_constructor_occurrence;
} MarvelOriginalRegistryConstructorRef;
typedef struct MarvelOriginalRegistryConstructorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalRegistryConstructorRef *);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
    /* Actual TypeSpec1362 ConcurrentDictionary<Guid,GameObject2d>
     * parameterless ctor and exact 0x27a9 field store. */
    bool (*new_object_dictionary)(void *,MarvelOriginalRepresentativeRef *);
    bool (*write_objects_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalRegistryConstructorOps;
#define MRCN_VALID(x) marvel_original_representative_valid(x)
static inline bool mrcn_owned(const MarvelOriginalRegistryConstructorRef*r,const MarvelOriginalRegistryConstructorOps*o)
{return r&&o&&o->owns_constructor&&MRCN_VALID(r->registry)&&MRCN_VALID(r->actual_constructor_occurrence)&&o->owns_constructor(o->ctx,r);}
#define MRCN_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mrcn_owned(r,o))
/* Exact original #17878 .ctor: System.Object base first; actual new
 * retained concurrent dictionary next, then original field store. */
static inline MarvelOriginalRepresentativeResult marvel_original_registry_construct(
    const MarvelOriginalRegistryConstructorRef*r,const MarvelOriginalRegistryConstructorOps*o)
{
    if(!mrcn_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0};
    return MRCN_CALL(base_object_ctor,r->registry)&&MRCN_CALL(new_object_dictionary,&map)&&MRCN_VALID(map)&&
        MRCN_CALL(write_objects_field,r->registry,map)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MRCN_CALL
typedef enum MarvelOriginalCollisionCtorField {
    MARVEL_ORIGINAL_COLLISION_CTOR_ACTIVE_RIGID_1FBE,
    MARVEL_ORIGINAL_COLLISION_CTOR_INVALIDATED_RIGID_1FBF,
    MARVEL_ORIGINAL_COLLISION_CTOR_ATTACKER_1FC2,
    MARVEL_ORIGINAL_COLLISION_CTOR_DEFENDER_1FC3,
    MARVEL_ORIGINAL_COLLISION_CTOR_ENEMY_1FC4,
    MARVEL_ORIGINAL_COLLISION_CTOR_FRIENDLY_1FC5,
    MARVEL_ORIGINAL_COLLISION_CTOR_INVALIDATED_OBJECTS_1FC6,
    MARVEL_ORIGINAL_COLLISION_CTOR_VICTIM_BOX_DETECTED_1FC7,
    MARVEL_ORIGINAL_COLLISION_CTOR_NEED_TEST_1FC8,
    MARVEL_ORIGINAL_COLLISION_CTOR_TYPE_CACHE_1FC9,
    MARVEL_ORIGINAL_COLLISION_CTOR_THREAD_LOCK_1FCA
} MarvelOriginalCollisionCtorField;
typedef struct MarvelOriginalCollisionConstructorRef {
    MarvelOriginalRepresentativeRef manager,actual_constructor_occurrence;
} MarvelOriginalCollisionConstructorRef;
typedef struct MarvelOriginalCollisionConstructorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalCollisionConstructorRef *);
    /* Actual original typed generic constructors, shared callbacks
     * only for the same source constructed type, not generic fallback. */
    bool (*new_list_unique_rigid_body)(void *,MarvelOriginalRepresentativeRef *); /* TypeSpec1202 */
    bool (*new_hash_set_rigid_body)(void *,MarvelOriginalRepresentativeRef *); /* TypeSpec1207 */
    bool (*new_list_unique_game_object)(void *,MarvelOriginalRepresentativeRef *); /* TypeSpec1205 */
    bool (*new_hash_set_game_object)(void *,MarvelOriginalRepresentativeRef *); /* TypeSpec1206 */
    bool (*new_int_list)(void *,int32_t,MarvelOriginalRepresentativeRef *); /* TypeSpec1009 capacity */
    bool (*new_collision_type_dictionary)(void *,MarvelOriginalRepresentativeRef *); /* TypeSpec1199 */
    bool (*new_object_mutex)(void *,MarvelOriginalRepresentativeRef *);
    bool (*write_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollisionCtorField,MarvelOriginalRepresentativeRef);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalCollisionConstructorOps;
static inline bool mccn_owned(const MarvelOriginalCollisionConstructorRef*r,const MarvelOriginalCollisionConstructorOps*o)
{return r&&o&&o->owns_constructor&&MRCN_VALID(r->manager)&&MRCN_VALID(r->actual_constructor_occurrence)&&o->owns_constructor(o->ctx,r);}
#define MCCN_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mccn_owned(r,o))
static inline bool mccn_new_field(const MarvelOriginalCollisionConstructorRef*r,const MarvelOriginalCollisionConstructorOps*o,MarvelOriginalCollisionCtorField field)
{
    MarvelOriginalRepresentativeRef value={0};bool made;
    switch(field){
        case MARVEL_ORIGINAL_COLLISION_CTOR_ACTIVE_RIGID_1FBE:
        case MARVEL_ORIGINAL_COLLISION_CTOR_NEED_TEST_1FC8:
            made=MCCN_CALL(new_list_unique_rigid_body,&value);break;
        case MARVEL_ORIGINAL_COLLISION_CTOR_INVALIDATED_RIGID_1FBF:
            made=MCCN_CALL(new_hash_set_rigid_body,&value);break;
        case MARVEL_ORIGINAL_COLLISION_CTOR_ATTACKER_1FC2:
        case MARVEL_ORIGINAL_COLLISION_CTOR_DEFENDER_1FC3:
        case MARVEL_ORIGINAL_COLLISION_CTOR_ENEMY_1FC4:
        case MARVEL_ORIGINAL_COLLISION_CTOR_FRIENDLY_1FC5:
            made=MCCN_CALL(new_list_unique_game_object,&value);break;
        case MARVEL_ORIGINAL_COLLISION_CTOR_INVALIDATED_OBJECTS_1FC6:
            made=MCCN_CALL(new_hash_set_game_object,&value);break;
        case MARVEL_ORIGINAL_COLLISION_CTOR_VICTIM_BOX_DETECTED_1FC7:
            made=MCCN_CALL(new_int_list,8,&value);break;
        case MARVEL_ORIGINAL_COLLISION_CTOR_TYPE_CACHE_1FC9:
            made=MCCN_CALL(new_collision_type_dictionary,&value);break;
        case MARVEL_ORIGINAL_COLLISION_CTOR_THREAD_LOCK_1FCA:
            made=MCCN_CALL(new_object_mutex,&value);break;
        default:return false;
    }
    return made&&MRCN_VALID(value)&&MCCN_CALL(write_field,r->manager,field,value);
}
/* Exact original #13562 constructor. All eleven original retained
 * fields initialized in order before original System.Object ctor.
 * No Init/Reset/body list population or physics operation. */
static inline MarvelOriginalRepresentativeResult marvel_original_collision_manager_construct(
    const MarvelOriginalCollisionConstructorRef*r,const MarvelOriginalCollisionConstructorOps*o)
{
    if(!mccn_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(int k=MARVEL_ORIGINAL_COLLISION_CTOR_ACTIVE_RIGID_1FBE;k<=MARVEL_ORIGINAL_COLLISION_CTOR_THREAD_LOCK_1FCA;++k)
        if(!mccn_new_field(r,o,(MarvelOriginalCollisionCtorField)k))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MCCN_CALL(base_object_ctor,r->manager)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MCCN_CALL
#undef MRCN_VALID
#endif
