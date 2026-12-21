#ifndef MARVEL_ROOM_EXIT_STEP_TARGET_H
#define MARVEL_ROOM_EXIT_STEP_TARGET_H

#include <stdbool.h>
#include <stdint.h>

typedef struct { float x,y; } MarvelRoomExitStepPoint;
typedef struct { int32_t x,y,width,height; } MarvelRoomExitStepZone;

typedef enum {
    MARVEL_ROOM_EXIT_STEP_UNAVAILABLE,
    MARVEL_ROOM_EXIT_STEP_INCOMPLETE,
    MARVEL_ROOM_EXIT_STEP_COMPLETE
} MarvelRoomExitStepResult;

/* Each successful getter supplies its real value. The caller retains the
 * same actor and mutable door-list owner through all callbacks. A failed
 * sample or store can already have effects; never retry INCOMPLETE. */
typedef struct {
    void *ctx;
    bool (*read_doing_exit)(void *,bool *);
    bool (*read_step_count)(void *,int32_t *); /* actual current door/list */
    bool (*read_step_index)(void *,int32_t *);
    bool (*read_step_zone)(void *,int32_t,MarvelRoomExitStepZone *);
    bool (*sample_zone)(void *,MarvelRoomExitStepZone,MarvelRoomExitStepPoint *);
    bool (*read_position_2d)(void *,MarvelRoomExitStepPoint *);
    bool (*read_active_playfield_x)(void *,float *);
    bool (*read_position_x)(void *,float *);
    bool (*read_position_y)(void *,float *);
    bool (*write_step_index)(void *,int32_t);
    bool (*write_target)(void *,MarvelRoomExitStepPoint);
    bool (*read_target)(void *,MarvelRoomExitStepPoint *);
    bool (*read_keep_previous_y)(void *,int32_t,bool *);
} MarvelRoomExitStepOps;

static inline MarvelRoomExitStepResult marvel_room_exit_setup_step(const MarvelRoomExitStepOps *ops)
{
    if (!ops || !ops->read_doing_exit)
        return MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;
    bool doing;
    if (!ops->read_doing_exit(ops->ctx,&doing))
        return MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;
    if (!doing)
        return MARVEL_ROOM_EXIT_STEP_COMPLETE;
    int32_t count;
    if (!ops->read_step_count || !ops->read_step_count(ops->ctx,&count) || count<0)
        return MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;

    if (!count) {
        MarvelRoomExitStepPoint here;
        float width;
        if (!ops->read_position_2d || !ops->read_active_playfield_x || !ops->write_target ||
            !ops->read_position_2d(ops->ctx,&here) ||
            !ops->read_active_playfield_x(ops->ctx,&width))
            return MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;
        here.x=width+100.0f;
        return ops->write_target(ops->ctx,here) ? MARVEL_ROOM_EXIT_STEP_COMPLETE :
                                                 MARVEL_ROOM_EXIT_STEP_INCOMPLETE;
    }

    int32_t i;
    bool sampled=false;
    if (!ops->read_step_index || !ops->read_step_index(ops->ctx,&i) || i<0)
        return MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;
    for (;;) {
        if (!ops->read_step_count(ops->ctx,&count) || count<0)
            return sampled ? MARVEL_ROOM_EXIT_STEP_INCOMPLETE : MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;
        if (i>=count)
            return MARVEL_ROOM_EXIT_STEP_COMPLETE;
        MarvelRoomExitStepZone zone;
        if (!ops->read_step_zone || !ops->sample_zone || !ops->read_step_zone(ops->ctx,i,&zone))
            return sampled ? MARVEL_ROOM_EXIT_STEP_INCOMPLETE : MARVEL_ROOM_EXIT_STEP_UNAVAILABLE;
        MarvelRoomExitStepPoint pick;
        sampled=true;
        if (!ops->sample_zone(ops->ctx,zone,&pick) ||
            !ops->read_step_count(ops->ctx,&count) || count<0)
            return MARVEL_ROOM_EXIT_STEP_INCOMPLETE;

        bool accept = i==count-1;
        if (!accept) {
            float x;
            if (!ops->read_position_x || !ops->read_position_x(ops->ctx,&x))
                return MARVEL_ROOM_EXIT_STEP_INCOMPLETE;
            accept = pick.x>x; /* ordered, no X read on actual last entry */
        }
        if (!accept) {
            ++i;
            continue;
        }
        bool keep;
        if (!ops->write_step_index || !ops->write_step_index(ops->ctx,i) ||
            !ops->write_target || !ops->write_target(ops->ctx,pick) ||
            !ops->read_keep_previous_y || !ops->read_keep_previous_y(ops->ctx,i,&keep))
            return MARVEL_ROOM_EXIT_STEP_INCOMPLETE;
        if (keep) {
            MarvelRoomExitStepPoint target;
            float y;
            if (!ops->read_target || !ops->read_position_y ||
                !ops->read_target(ops->ctx,&target) || !ops->read_position_y(ops->ctx,&y))
                return MARVEL_ROOM_EXIT_STEP_INCOMPLETE;
            target.y=y;
            if (!ops->write_target(ops->ctx,target))
                return MARVEL_ROOM_EXIT_STEP_INCOMPLETE;
        }
        return MARVEL_ROOM_EXIT_STEP_COMPLETE;
    }
}

#endif
