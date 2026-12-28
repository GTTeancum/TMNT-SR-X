#ifndef MARVEL_SOURCE_GAME_PLAYER_CONTROLLER_METADATA_H
#define MARVEL_SOURCE_GAME_PLAYER_CONTROLLER_METADATA_H
#include "marvel_source_controller_derived_constructors.h"
#include "marvel_source_menu_controller_named_id_composition.h"
typedef enum MarvelSourceGameControllerDirectionField {
    MARVEL_SOURCE_GAME_MOVEMENT_ANALOG,MARVEL_SOURCE_GAME_MOVEMENT_DIGITAL
} MarvelSourceGameControllerDirectionField;
typedef enum MarvelSourceGameControllerScalarField {
    MARVEL_SOURCE_GAME_JUMP,MARVEL_SOURCE_GAME_ATTACK,MARVEL_SOURCE_GAME_POWER_ATTACK,
    MARVEL_SOURCE_GAME_SPECIAL_ATTACK,MARVEL_SOURCE_GAME_DODGE_BLOCK_PARRY,
    MARVEL_SOURCE_GAME_TEAM_SWAP,MARVEL_SOURCE_GAME_SHOW_PLAYER_ID,MARVEL_SOURCE_GAME_PAUSE
} MarvelSourceGameControllerScalarField;
typedef enum MarvelSourceGameControllerIdLiteral {
    MARVEL_SOURCE_GAME_PLAYER_MOVE_ANALOG, /* "PlayerMoveAnalog" */
    MARVEL_SOURCE_GAME_PLAYER_MOVE_DIGITAL, /* "PlayerMoveDigital" */
    MARVEL_SOURCE_GAME_PLAYER_JUMP, /* "PlayerJump" */
    MARVEL_SOURCE_GAME_PLAYER_ATTACK, /* "PlayerAttack" */
    MARVEL_SOURCE_GAME_PLAYER_POWER_ATTACK, /* "PlayerPowerAttack" */
    MARVEL_SOURCE_GAME_PLAYER_SPECIAL_ATTACK, /* "PlayerSpecialAttack" */
    MARVEL_SOURCE_GAME_PLAYER_DODGE_BLOCK_PARRY, /* "PlayerDodgeBlockParry" */
    MARVEL_SOURCE_GAME_PLAYER_TEAM_SWAP, /* "PlayerTeamSwap" */
    MARVEL_SOURCE_GAME_PLAYER_SHOW_ID, /* "ShowPlayerID" */
    MARVEL_SOURCE_GAME_PLAYER_PAUSE /* "PlayerPause" */
} MarvelSourceGameControllerIdLiteral;
typedef struct MarvelSourceGamePlayerControllerMetadataOps {
    const MarvelSourceControllerDerivedCtorOps *base;
    const MarvelSourceMenuNamedIdCompositionOps *named;
    bool (*get_literal)(void *,MarvelSourceGameControllerIdLiteral,const MarvelSourceInputSetName **);
    bool (*get_direction)(void *,const MarvelSourceScalarController *,MarvelSourceGameControllerDirectionField,const MarvelSourceDirectionId **);
    bool (*set_direction)(void *,const MarvelSourceScalarController *,MarvelSourceGameControllerDirectionField,const MarvelSourceDirectionId *);
    bool (*get_scalar)(void *,const MarvelSourceScalarController *,MarvelSourceGameControllerScalarField,const MarvelSourceScalarId **);
    bool (*set_scalar)(void *,const MarvelSourceScalarController *,MarvelSourceGameControllerScalarField,const MarvelSourceScalarId *);
} MarvelSourceGamePlayerControllerMetadataOps;
bool marvel_source_game_player_controller_ctor(const MarvelSourceGamePlayerControllerMetadataOps *,const MarvelSourceScalarController *);
bool marvel_source_game_player_controller_get_direction_id(const MarvelSourceGamePlayerControllerMetadataOps *,const MarvelSourceScalarController *,MarvelSourceGameControllerDirectionField,const MarvelSourceDirectionId **);
bool marvel_source_game_player_controller_set_direction_id(const MarvelSourceGamePlayerControllerMetadataOps *,const MarvelSourceScalarController *,MarvelSourceGameControllerDirectionField,const MarvelSourceDirectionId *);
bool marvel_source_game_player_controller_get_scalar_id(const MarvelSourceGamePlayerControllerMetadataOps *,const MarvelSourceScalarController *,MarvelSourceGameControllerScalarField,const MarvelSourceScalarId **);
bool marvel_source_game_player_controller_set_scalar_id(const MarvelSourceGamePlayerControllerMetadataOps *,const MarvelSourceScalarController *,MarvelSourceGameControllerScalarField,const MarvelSourceScalarId *);
bool marvel_source_game_player_controller_reset_ids(const MarvelSourceGamePlayerControllerMetadataOps *,const MarvelSourceScalarController *);
#endif
