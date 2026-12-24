#ifndef MARVEL_STAGE01_FULL_POST_RESET_H
#define MARVEL_STAGE01_FULL_POST_RESET_H
#include "marvel_stage01_joint_room_scope.h"
typedef struct {
    size_t source_ordinal,physical_visits,texture_visits,inherited_empty;
    size_t characters,enemies,bosses,breakables,camblocks;
    size_t waves,group_member_occurrences,active_writes,message_visits,enemy_messages,breakable_messages,cinematic_messages;
    size_t expected_messages,expected_active_writes;
    size_t last_block_source;
    bool camera_queue_preserved,complete;
} MarvelStage01FullPostResetReceipt;
struct MarvelStage01FullPostResetOwner {
    MarvelStage01JointRoomScope *room;
    bool (*verify_original_reset)(void*,MarvelStage01ClassLocalScope*);
    MarvelStage01ClassCamBlockOps wave_ops;
    const SceneObject *current_block;
    MarvelStage01FullPostResetReceipt receipt,first_receipt;
    uint64_t completed_registry_generation;
    unsigned reset_pass;
    void*repeat_empty_ctx;
    bool(*repeat_empty_postreset)(void*,MarvelStage01ClassLocalScope*,size_t,const SceneObject*);
    volatile uint32_t *progress;
    bool prepared,running,failed;
};
/* Explicit full original authored source GameObjectLayer.PostReset pass,
 * reverse source Saveable order, actual 412 native +5 texture source
 * occurrences. Dynamic pooled births already ran their own source
 * PostReset, so exclude nonsaveable transient actor data. This does
 * not claim the later original visibility pass or gameplay start. */
bool marvel_stage01_joint_room_enable_post_reset(MarvelStage01JointRoomScope*,MarvelStage01FullPostResetOwner*);
bool marvel_stage01_full_post_reset_run(MarvelStage01FullPostResetOwner*,MarvelStage01ClassLocalScope*);
bool marvel_stage01_full_post_reset_begin_repeat(MarvelStage01FullPostResetOwner*,MarvelStage01ClassLocalScope*,
    void*ctx,bool(*owns_actual_repeat_post_reset)(void*,const MarvelStage01ClassLocalScope*));
/* Optional exact original GameObjectLayer final visibility driver after
 * the source PostReset receipt; Wave owns concrete source virtual zones. */
bool marvel_stage01_joint_room_enable_visibility(MarvelStage01JointRoomScope*);
#endif
