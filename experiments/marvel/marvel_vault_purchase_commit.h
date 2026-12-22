#ifndef MARVEL_VAULT_PURCHASE_COMMIT_H
#define MARVEL_VAULT_PURCHASE_COMMIT_H

#include "marvel_delta_vault.h"

typedef enum {
    MARVEL_VAULT_SELECTION_NO_TYPED_CUBE = 0, /* missing item or wrong Tag */
    MARVEL_VAULT_SELECTION_TYPED_CENTER,
    MARVEL_VAULT_SELECTION_TYPED_ITEM
} MarvelVaultPurchaseSelection;

typedef struct {
    void *menu;
    /* Read the still-live selection from the actual control, not a cached ID.
     * For an item the handle and authored GUID lease survive the transaction. */
    bool (*selected)(void *, MarvelVaultPurchaseSelection *,
                     uint64_t *cube_handle, const SaveGuid **authored_id);
    /* Real PlayerManager.LocalHostPlayer's typed SaveGame at commit. */
    bool (*local_host_save)(void *, const MarvelVaultView **);
    bool (*set_visual_unlocked)(void *, uint64_t cube_handle);
    bool (*set_unlock_timer)(void *, uint64_t cube_handle, float);
    bool (*request_save)(void *, const MarvelVaultView *);
    bool (*update_selection_description)(void *);
    bool (*update_progress)(void *);
    bool (*reset_held_timer)(void *);
    bool (*set_active_buttons_cancel_only)(void *);
    bool (*stop_unlocking_sound_immediate)(void *);
    bool (*play_unlock_sound)(void *);
} MarvelVaultPurchaseCommitOps;

typedef enum {
    MARVEL_VAULT_PURCHASE_NOT_REACHED = 0,
    MARVEL_VAULT_PURCHASE_NO_TYPED_SELECTION,
    MARVEL_VAULT_PURCHASE_UNAVAILABLE,
    MARVEL_VAULT_PURCHASE_INCOMPLETE,
    MARVEL_VAULT_PURCHASE_SEQUENCE_FINISHED
} MarvelVaultPurchaseCommitResult;

/* For actual admitted held-input branch AFTER current controller trigger,
 * latched Accept/can-spend checks, dt addition, and loop sound attempt. This
 * is not a new input/timer loop, fresh affordability check, or grant report.
 * No typed selection preserves the pending elapsed timer/sound. A malformed
 * host/center is unsupported; do not emulate managed null-throw side effects.
 * Sequence finished includes genuine duplicate/no-definition grant no-op. */
MarvelVaultPurchaseCommitResult marvel_vault_commit_held_purchase(
    const MarvelVaultCatalog *, const MarvelVaultPurchaseCommitOps *,
    float held_seconds_after_update);

typedef struct {
    void *menu;
    /* These operations refer to the same original retained Vault menu and
     * its actual unlocking sound/held timer, not a platform-global channel. */
    bool (*read_unlocking_sound_playing)(void *, bool *playing);
    /* Use the actual original Stop operands at this phase. The earlier
     * playing check does not establish their identity or read order. */
    bool (*stop_unlocking_sound_immediate)(void *);
    bool (*reset_held_timer)(void *);
} MarvelVaultUnheldOps;

typedef enum {
    MARVEL_VAULT_UNHELD_UNAVAILABLE,
    MARVEL_VAULT_UNHELD_INCOMPLETE,
    MARVEL_VAULT_UNHELD_COMPLETE
} MarvelVaultUnheldResult;

/* Only the genuine not-admitted arm of CosmicVault.Tick, after the
 * original controller/trigger/Accept/can-spend decision. Not the admitted
 * terminal with missing selection/Tag. Providers return false when they
 * cannot perform the original operation; an attempted write or stop may
 * already have taken effect on INCOMPLETE, so do not replay this visit.
 * This arm does not update action masks, purchase, or start a sound. */
MarvelVaultUnheldResult marvel_vault_finish_unheld_tick(
    const MarvelVaultUnheldOps *);

#endif
