#ifndef MARVEL_SOURCE_MENU_CONTROLLER_ID_METADATA_H
#define MARVEL_SOURCE_MENU_CONTROLLER_ID_METADATA_H
#include "marvel_source_controller_base_metadata.h"
#include "marvel_source_input_action_id_constructors.h"
#include "marvel_source_input_direction.h"
/* These enum values identify retained backing fields, NOT original
 * MenuAction enum values, nor physical controller inputs. */
typedef enum MarvelSourceMenuScalarIdField {
    MARVEL_SOURCE_MENU_ACCEPT,MARVEL_SOURCE_MENU_CANCEL,MARVEL_SOURCE_MENU_UP,
    MARVEL_SOURCE_MENU_DOWN,MARVEL_SOURCE_MENU_LEFT,MARVEL_SOURCE_MENU_RIGHT,
    MARVEL_SOURCE_MENU_PAUSE,MARVEL_SOURCE_MENU_START,MARVEL_SOURCE_MENU_BACK,
    MARVEL_SOURCE_MENU_X,MARVEL_SOURCE_MENU_Y,MARVEL_SOURCE_MENU_LB,MARVEL_SOURCE_MENU_RB
} MarvelSourceMenuScalarIdField;
typedef enum MarvelSourceMenuDirectionIdField {
    MARVEL_SOURCE_MENU_MOVE,MARVEL_SOURCE_MENU_MOVE_SECONDARY
} MarvelSourceMenuDirectionIdField;
typedef struct MarvelSourceMenuControllerIdMetadataOps {
    const MarvelSourceControllerBaseMetadataOps *base;
    const MarvelSourceInputActionIdCtorOps *id_ctor;
    bool (*read_scalar_id)(void *,const MarvelSourceScalarController *,MarvelSourceMenuScalarIdField,const MarvelSourceScalarId **);
    bool (*write_scalar_id)(void *,const MarvelSourceScalarController *,MarvelSourceMenuScalarIdField,const MarvelSourceScalarId *);
    bool (*read_direction_id)(void *,const MarvelSourceScalarController *,MarvelSourceMenuDirectionIdField,const MarvelSourceDirectionId **);
    bool (*write_direction_id)(void *,const MarvelSourceScalarController *,MarvelSourceMenuDirectionIdField,const MarvelSourceDirectionId *);
    bool (*reserve_scalar_id)(void *,const MarvelSourceScalarId **);
} MarvelSourceMenuControllerIdMetadataOps;
bool marvel_source_menu_controller_get_scalar_id(const MarvelSourceMenuControllerIdMetadataOps *,const MarvelSourceScalarController *,MarvelSourceMenuScalarIdField,const MarvelSourceScalarId **);
bool marvel_source_menu_controller_set_scalar_id(const MarvelSourceMenuControllerIdMetadataOps *,const MarvelSourceScalarController *,MarvelSourceMenuScalarIdField,const MarvelSourceScalarId *);
bool marvel_source_menu_controller_get_direction_id(const MarvelSourceMenuControllerIdMetadataOps *,const MarvelSourceScalarController *,MarvelSourceMenuDirectionIdField,const MarvelSourceDirectionId **);
bool marvel_source_menu_controller_set_direction_id(const MarvelSourceMenuControllerIdMetadataOps *,const MarvelSourceScalarController *,MarvelSourceMenuDirectionIdField,const MarvelSourceDirectionId *);
bool marvel_source_menu_controller_get_action_id_from_menu_action(const MarvelSourceMenuControllerIdMetadataOps *,const MarvelSourceScalarController *,int32_t,const MarvelSourceScalarId **);
#endif
