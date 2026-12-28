#ifndef MARVEL_SOURCE_CONTROLLER_DERIVED_CONSTRUCTORS_H
#define MARVEL_SOURCE_CONTROLLER_DERIVED_CONSTRUCTORS_H
#include "marvel_source_controller_base_metadata.h"
#include "marvel_source_input_direction.h"
typedef struct MarvelSourceControllerDerivedCtorOps {
    const MarvelSourceControllerBaseMetadataOps *base;
    bool (*write_test_disconnection)(void *,const MarvelSourceScalarController *,bool);
    bool (*read_test_disconnection)(void *,const MarvelSourceScalarController *,bool *);
    /* Actual XNA Vector2.Zero source getter and direct retained constructor
     * field stores. These callbacks do not read or query mouse input. */
    bool (*get_vector2_zero)(void *,MarvelSourceDirectionVector *);
    bool (*write_mouse_analog_position)(void *,const MarvelSourceScalarController *,MarvelSourceDirectionVector);
    bool (*write_last_mouse_analog_position)(void *,const MarvelSourceScalarController *,MarvelSourceDirectionVector);
} MarvelSourceControllerDerivedCtorOps;
bool marvel_source_menu_controller_ctor(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *);
bool marvel_source_main_controller_ctor(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *);
bool marvel_source_player_controller_ctor(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *);
bool marvel_source_menu_controller_get_test_disconnection(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *,bool *);
bool marvel_source_menu_controller_set_test_disconnection(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *,bool);
bool marvel_source_main_controller_get_player_index(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *,int32_t *);
bool marvel_source_menu_controller_get_controller_index(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *,int32_t *);
bool marvel_source_player_controller_get_player_index(const MarvelSourceControllerDerivedCtorOps *,const MarvelSourceScalarController *,int32_t *);
#endif
