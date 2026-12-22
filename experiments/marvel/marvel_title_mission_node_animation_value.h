#ifndef MARVEL_TITLE_MISSION_NODE_ANIMATION_VALUE_H
#define MARVEL_TITLE_MISSION_NODE_ANIMATION_VALUE_H

typedef enum {
    MARVEL_TITLE_MISSION_ANIM_UNOBSERVED,
    MARVEL_TITLE_MISSION_ANIM_OBSERVED_FALSE,
    MARVEL_TITLE_MISSION_ANIM_OBSERVED_TRUE
} MarvelTitleMissionNodeAnimFact;

typedef enum {
    MARVEL_TITLE_MISSION_NODE_ANIM_UNAVAILABLE,
    MARVEL_TITLE_MISSION_NODE_ANIM_ACTIVE,   /* original Nodeactive */
    MARVEL_TITLE_MISSION_NODE_ANIM_LOCKED,   /* original Nodelocked */
    MARVEL_TITLE_MISSION_NODE_ANIM_UNLOCKED  /* original Nodeunlocked */
} MarvelTitleMissionNodeAnimChoice;

/* Value priority only for a genuine already-reached UpdateAnim visit
 * with the actual same mission node's observed Selected/Locked facts.
 * Selected=true settles the value without a lock observation; otherwise
 * require genuine selected=false and the actual lock value. This does
 * not prescribe any source read order, use IsCompleted, authorize an
 * unlock/launch, resolve a clip, or change the existing animator. */
static inline MarvelTitleMissionNodeAnimChoice marvel_title_mission_node_anim_choice(
    MarvelTitleMissionNodeAnimFact selected, MarvelTitleMissionNodeAnimFact locked)
{
    if (selected == MARVEL_TITLE_MISSION_ANIM_OBSERVED_TRUE)
        return MARVEL_TITLE_MISSION_NODE_ANIM_ACTIVE;
    if (selected != MARVEL_TITLE_MISSION_ANIM_OBSERVED_FALSE)
        return MARVEL_TITLE_MISSION_NODE_ANIM_UNAVAILABLE;
    if (locked == MARVEL_TITLE_MISSION_ANIM_OBSERVED_TRUE)
        return MARVEL_TITLE_MISSION_NODE_ANIM_LOCKED;
    if (locked == MARVEL_TITLE_MISSION_ANIM_OBSERVED_FALSE)
        return MARVEL_TITLE_MISSION_NODE_ANIM_UNLOCKED;
    return MARVEL_TITLE_MISSION_NODE_ANIM_UNAVAILABLE;
}

#endif
