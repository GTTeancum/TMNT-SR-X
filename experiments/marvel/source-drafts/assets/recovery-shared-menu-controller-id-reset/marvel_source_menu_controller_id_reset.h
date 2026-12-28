#ifndef MARVEL_SOURCE_MENU_CONTROLLER_ID_RESET_H
#define MARVEL_SOURCE_MENU_CONTROLLER_ID_RESET_H
#include "marvel_source_menu_controller_id_metadata.h"
/* Exact ldstr occurrences of original #19937, not physical controls,
 * runtime action selection, or authored level identities. */
typedef enum MarvelSourceMenuResetIdLiteral {
    MARVEL_SOURCE_RESET_MENU_MOVE, /* "MenuMove" */
    MARVEL_SOURCE_RESET_MENU_MOVE_SECONDARY, /* "MenuMoveSecondary" */
    MARVEL_SOURCE_RESET_MENU_ACCEPT, /* "MenuAccept" */
    MARVEL_SOURCE_RESET_MENU_CANCEL, /* "MenuCancel" */
    MARVEL_SOURCE_RESET_MENU_UP, /* "MenuMoveUp" */
    MARVEL_SOURCE_RESET_MENU_DOWN, /* "MenuMoveDown" */
    MARVEL_SOURCE_RESET_MENU_LEFT, /* "MenuMOveLeft" (original case) */
    MARVEL_SOURCE_RESET_MENU_RIGHT, /* "MenuMoveRight" */
    MARVEL_SOURCE_RESET_MENU_PAUSE, /* "MenuPause" */
    MARVEL_SOURCE_RESET_MENU_START, /* "MenuStart" */
    MARVEL_SOURCE_RESET_MENU_BACK, /* "MenuBack" */
    MARVEL_SOURCE_RESET_MENU_X, /* "MenuActionX" */
    MARVEL_SOURCE_RESET_MENU_Y, /* "MenuActionY" */
    MARVEL_SOURCE_RESET_MENU_LB, /* "MenuActionLB" */
    MARVEL_SOURCE_RESET_MENU_RB /* "MenuActionRB" */
} MarvelSourceMenuResetIdLiteral;
typedef struct MarvelSourceMenuControllerIdResetOps {
    const MarvelSourceMenuControllerIdMetadataOps *metadata;
    bool (*get_literal)(void *,MarvelSourceMenuResetIdLiteral,const MarvelSourceInputSetName **);
    /* Actual fresh original #11596/#11586 named newobj, completed using
     * canonical recovered source methods and genuine owner providers. No
     * fabricated identity, no selected/pressed input or actual device. */
    bool (*construct_direction_id)(void *,const MarvelSourceInputSetName *,const MarvelSourceDirectionId **);
    bool (*construct_scalar_id)(void *,const MarvelSourceInputSetName *,const MarvelSourceScalarId **);
} MarvelSourceMenuControllerIdResetOps;
/* Original logical Reset method only. No actual controller/root invocation. */
bool marvel_source_menu_controller_reset_ids(const MarvelSourceMenuControllerIdResetOps *,const MarvelSourceScalarController *);
#endif
