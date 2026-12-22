#include "marvel_story_continue.h"

static bool valid_text(MarvelStoryAuthoredText text)
{
    if (!text.observed || text.count>(size_t)INT32_MAX)
        return false;
    if (text.is_null)
        return !text.units && !text.count;
    return !text.count || text.units!=NULL;
}

static bool same_key(MarvelStoryAuthoredText a,MarvelStoryAuthoredText b)
{
    if (a.count!=b.count)
        return false;
    for (size_t i=0;i<a.count;++i)
        if (a.units[i]!=b.units[i])
            return false;
    return true;
}

MarvelStoryContinueGate marvel_story_continue_gate(MarvelStoryProfileMarker local_host)
{
    if (!local_host.profile_observed)
        return MARVEL_STORY_CONTINUE_UNAVAILABLE;
    if (!local_host.has_profile)
        return MARVEL_STORY_CONTINUE_DISABLED;
    const MarvelStoryAuthoredText marker=local_host.last_story_stage_played;
    if (!valid_text(marker))
        return MARVEL_STORY_CONTINUE_UNAVAILABLE;
    return marker.count ? MARVEL_STORY_CONTINUE_ENABLED : MARVEL_STORY_CONTINUE_DISABLED;
}

MarvelStoryPickResult marvel_story_continue_pick(
    MarvelStoryProfileMarker networked_host, MarvelStoryAuthoredText first_stage_name,
    const MarvelStoryMissionNode *nodes, size_t count, bool actual_comparer_is_ordinal,
    MarvelStoryCursor *cursor)
{
    if (!cursor || !networked_host.profile_observed)
        return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
    if (!networked_host.has_profile)
        return MARVEL_STORY_PICK_NO_PROFILE;
    if (!nodes || !count || !actual_comparer_is_ordinal)
        return MARVEL_STORY_PICK_UNSUPPORTED_DECK;

    const MarvelStoryAuthoredText saved=networked_host.last_story_stage_played;
    if (!valid_text(saved))
        return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
    const bool has_saved=saved.count!=0;
    const MarvelStoryAuthoredText key=has_saved ? saved : first_stage_name;
    if (!valid_text(key) || !key.count)
        return MARVEL_STORY_PICK_UNSUPPORTED_DECK;

    const MarvelStoryMissionNode *current = NULL;
    for (size_t i = 0; i < count; ++i) {
        const MarvelStoryMissionNode *row = &nodes[i];
        if (!row->node || !valid_text(row->stage_id) || row->stage_id.is_null)
            return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
        /* Genuine authored dictionary equality, not a C-string prefix. */
        if (!same_key(row->stage_id,key))
            continue;
        if (current)
            return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
        current = row;
    }
    if (!current)
        return has_saved ? MARVEL_STORY_PICK_MISSING_MARKER :
                           MARVEL_STORY_PICK_UNSUPPORTED_DECK;

    /* A well-formed chain must end within the actual count. No substitute
     * for a missing reference/cycle; no search of siblings or unlocked nodes. */
    for (size_t visited = 0; visited < count; ++visited) {
        if (!current->locked || !current->first_previous) {
            *cursor = (MarvelStoryCursor){current->node, current->locked};
            return MARVEL_STORY_PICK_SELECTED;
        }
        const uint64_t parent = current->first_previous;
        const MarvelStoryMissionNode *previous = NULL;
        for (size_t i = 0; i < count; ++i) {
            if (nodes[i].node != parent)
                continue;
            if (previous)
                return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
            previous = &nodes[i];
        }
        if (!previous)
            return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
        current = previous;
    }
    return MARVEL_STORY_PICK_UNSUPPORTED_DECK;
}
