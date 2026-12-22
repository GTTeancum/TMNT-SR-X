#ifndef MARVEL_CHARACTER_MANAGER_INIT_EDITOR_GATE_H
#define MARVEL_CHARACTER_MANAGER_INIT_EDITOR_GATE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_MANAGER_INIT_UNAVAILABLE,
    MARVEL_CHARACTER_MANAGER_INIT_INCOMPLETE,
    MARVEL_CHARACTER_MANAGER_INIT_SETUP_SKIPPED,
    MARVEL_CHARACTER_MANAGER_INIT_SETUP_RETURNED
} MarvelCharacterManagerInitGateResult;

typedef struct {
    void *ctx;
    /* Actual original EditorMode observation, not a CLI option, target
       platform guess, or assumption based on mounted content. */
    bool (*read_original_editor_mode)(void *, bool *);
    /* Genuine same-manager Setup with its original content context. */
    bool (*setup_original_character_manager)(void *, MarvelHeroIdentity manager);
} MarvelCharacterManagerInitGateOps;

/* Original admitted CharacterManager.Init conditional Setup visit. A
   false EditorMode result is a legitimate skip at this site only, not
   a global preload suppression. CharacterManagerPreload has an
   independent call and is outside scope. No lazy construction, content
   selection, metadata capture, or repeated attempt after provider
   failure. */
static inline MarvelCharacterManagerInitGateResult marvel_character_manager_init_editor_gate(
    const MarvelCharacterManagerInitGateOps *ops, MarvelHeroIdentity manager)
{
    if (!ops || !manager || !ops->read_original_editor_mode)
        return MARVEL_CHARACTER_MANAGER_INIT_UNAVAILABLE;

    bool editor = false;
    if (!ops->read_original_editor_mode(ops->ctx, &editor))
        return MARVEL_CHARACTER_MANAGER_INIT_INCOMPLETE;
    if (!editor)
        return MARVEL_CHARACTER_MANAGER_INIT_SETUP_SKIPPED;
    if (!ops->setup_original_character_manager ||
        !ops->setup_original_character_manager(ops->ctx, manager))
        return MARVEL_CHARACTER_MANAGER_INIT_INCOMPLETE;
    return MARVEL_CHARACTER_MANAGER_INIT_SETUP_RETURNED;
}

#endif
