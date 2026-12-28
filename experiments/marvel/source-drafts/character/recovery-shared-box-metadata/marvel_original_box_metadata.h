#ifndef MARVEL_ORIGINAL_BOX_METADATA_H
#define MARVEL_ORIGINAL_BOX_METADATA_H
#include "marvel_original_attack_box_record_selector.h"
#include "marvel_original_animation_metadata_init.h"
typedef enum MarvelBoxMetadataMethod {
    MARVEL_BOX_ANIM_ATTACK_COUNT=16934,MARVEL_BOX_ANIM_ATTACK_INFO=16936,MARVEL_BOX_ANIM_VULN_INFO=16937,
    MARVEL_BOX_ANIM_ATTACK_NAME=16939,MARVEL_BOX_ANIM_VULN_COUNT=16948,MARVEL_BOX_ANIM_VULN_NAME=16950,
    MARVEL_BOX_CHAR_ATTACK_COUNT=5439,MARVEL_BOX_CHAR_ATTACK_NAME=5441,MARVEL_BOX_CHAR_VULN_COUNT=5442,
    MARVEL_BOX_CHAR_ATTACK_INFO=5445,MARVEL_BOX_CHAR_VULN_INFO=5446,MARVEL_BOX_CHAR_VULN_NAME=5447
} MarvelBoxMetadataMethod;
typedef struct MarvelBoxMetadataResult { int32_t count; MarvelOriginalAnimatorRef box,name; } MarvelBoxMetadataResult;
typedef struct MarvelBoxMetadataOps {
    const MarvelOriginalAnimatorSetterOps *setter;
    const MarvelOriginalAnimationMetadataInitOps *metadata;
    bool (*qualify_character)(void *,MarvelArmorCharacter *,MarvelBoxMetadataMethod,int32_t);
    bool (*owns_animator_query)(void *,const MarvelOriginalAnimatorCall *,unsigned);
    bool (*character_animator)(void *,MarvelArmorCharacter *,MarvelOriginalAnimatorRef *);
    bool (*equipment_overlay_field)(void *,MarvelArmorCharacter *,MarvelOriginalAnimatorRef *);
    bool (*overlay_visible)(void *,MarvelOriginalAnimatorRef,bool *);
    bool (*equipment_vulnerable)(void *,MarvelArmorCharacter *,bool *);
    bool (*overlay_animator)(void *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,MarvelArmorCharacter *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,unsigned,unsigned,MarvelOriginalAnimatorCall *);
    bool (*metadata_getter_visit)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimationMetadataCall *);
    bool (*box_count)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*box_item)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef *);
    bool (*static_empty_string)(void *,MarvelArmorCharacter *,MarvelOriginalAnimatorRef *);
} MarvelBoxMetadataOps;
MarvelDamageRecordStatus marvel_original_animator_box_metadata(const MarvelBoxMetadataOps *,void *,const MarvelOriginalAnimatorCall *,MarvelBoxMetadataMethod,int32_t,MarvelBoxMetadataResult *);
MarvelDamageRecordStatus marvel_original_character_box_metadata(const MarvelBoxMetadataOps *,void *,MarvelArmorCharacter *,MarvelBoxMetadataMethod,int32_t,MarvelBoxMetadataResult *);
#endif
