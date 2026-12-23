#ifndef COOKED_STAGE01_FRONTEND_MENU_H
#define COOKED_STAGE01_FRONTEND_MENU_H
#include "cooked_scene_read.h"
typedef enum MarvelFrontendFieldKind {
    MARVEL_FRONTEND_I32,MARVEL_FRONTEND_U32,MARVEL_FRONTEND_F32,MARVEL_FRONTEND_FLAG,MARVEL_FRONTEND_STRING,
    MARVEL_FRONTEND_RGBA,MARVEL_FRONTEND_OPTIONAL_COLOR,MARVEL_FRONTEND_FONT,MARVEL_FRONTEND_SOUND,
    MARVEL_FRONTEND_ANIMATION,MARVEL_FRONTEND_ANIMATION_TEXTURE
} MarvelFrontendFieldKind;
typedef struct MarvelFrontendField {
    const char *name;
    MarvelFrontendFieldKind kind;
    unsigned count;
    union { int32_t i[4];uint32_t u;float f[3];bool flag; struct {uint8_t rgba[4];MarvelCookedBytes id;} color;MarvelCookedBytes text;} value;
} MarvelFrontendField;
typedef struct MarvelFrontendNode {
    MarvelCookedObjectPrefix base;
    size_t parent,depth,child_count,first_field,field_count;
} MarvelFrontendNode;
typedef struct MarvelFrontendMenu {
    MarvelCookedBytes source,key;
    MarvelFrontendNode *nodes;
    MarvelFrontendField *fields;
    size_t capacity,field_capacity,count,field_count,roots;
} MarvelFrontendMenu;
/* Exact all concrete source controls present in original MainMenu,
 * CharacterSelect, CharacterSelectPanel, MissionSelect, MissionSelectItem, Popup, SpeechBubble and Cutscene assets. Positional
 * typed read of each bounded source object and payload through exact EOF;
 * retains all derived fields and authored parent order. Does not
 * instantiate UI/menu renderer or resolve content dependencies. */
bool marvel_cooked_frontend_menu_read(MarvelCookedBytes key,MarvelCookedBytes payload,MarvelFrontendMenu *);
const MarvelFrontendField *marvel_cooked_frontend_field(const MarvelFrontendMenu *,size_t,const char *);
size_t marvel_cooked_frontend_named_child(const MarvelFrontendMenu *,size_t parent,const char *name);
#endif
