#ifndef MARVEL_ORIGINAL_CAMBLOCK_END_H
#define MARVEL_ORIGINAL_CAMBLOCK_END_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalWaveList MarvelOriginalWaveList;
typedef struct MarvelOriginalWaveInfo MarvelOriginalWaveInfo;
typedef struct MarvelOriginalScene2d MarvelOriginalScene2d;
typedef struct MarvelOriginalGroupId MarvelOriginalGroupId;
typedef struct MarvelOriginalGameObjectGroup MarvelOriginalGameObjectGroup;
typedef struct MarvelOriginalGroupMembers MarvelOriginalGroupMembers;
typedef struct MarvelOriginalWaveEnumerator MarvelOriginalWaveEnumerator;
typedef struct MarvelOriginalMemberEnumerator MarvelOriginalMemberEnumerator;
typedef struct MarvelOriginalMemberPair MarvelOriginalMemberPair;
typedef struct MarvelOriginalGameObjectData MarvelOriginalGameObjectData;
typedef struct MarvelOriginalGameObject2d MarvelOriginalGameObject2d;
typedef struct MarvelOriginalMessageSystem MarvelOriginalMessageSystem;
typedef struct MarvelOriginalWaveMemberGuid {uint8_t bytes[16];} MarvelOriginalWaveMemberGuid;
typedef struct MarvelOriginalCamBlockEndOps {
 bool(*get_active_scene)(void*,const MarvelOriginalScene2d**);
 bool(*get_waves)(void*,const MarvelOriginalCamBlock*,const MarvelOriginalWaveList**);
 bool(*open_waves)(void*,const MarvelOriginalWaveList*,MarvelOriginalWaveEnumerator**);
 bool(*move_wave)(void*,MarvelOriginalWaveEnumerator*,bool*);
 bool(*current_wave)(void*,MarvelOriginalWaveEnumerator*,const MarvelOriginalWaveInfo**);
 bool(*dispose_waves)(void*,MarvelOriginalWaveEnumerator*);
 bool(*get_group_id)(void*,const MarvelOriginalWaveInfo*,const MarvelOriginalGroupId**);
 bool(*get_group)(void*,const MarvelOriginalGroupId*,const MarvelOriginalGameObjectGroup**);
 bool(*get_members)(void*,const MarvelOriginalGameObjectGroup*,const MarvelOriginalGroupMembers**);
 bool(*open_members)(void*,const MarvelOriginalGroupMembers*,MarvelOriginalMemberEnumerator**);
 bool(*move_member)(void*,MarvelOriginalMemberEnumerator*,bool*);
 bool(*current_member)(void*,MarvelOriginalMemberEnumerator*,const MarvelOriginalMemberPair**);
 bool(*get_key)(void*,const MarvelOriginalMemberPair*,MarvelOriginalWaveMemberGuid*);
 bool(*dispose_members)(void*,MarvelOriginalMemberEnumerator*);
 bool(*get_game_object_data_by_id)(void*,const MarvelOriginalScene2d*,MarvelOriginalWaveMemberGuid,const MarvelOriginalGameObjectData**);
 bool(*get_message_system)(void*,const MarvelOriginalMessageSystem**);
 bool(*get_game_object)(void*,const MarvelOriginalGameObjectData*,const MarvelOriginalGameObject2d**);
 bool(*send_message_to)(void*,const MarvelOriginalMessageSystem*,const MarvelOriginalCamBlock*,const MarvelOriginalGameObject2d*,int32_t,const void*,bool,bool);
} MarvelOriginalCamBlockEndOps;
/* Actual source callers/owners remain required, successful null is distinct
 * from unavailable. Successful iterator opens must yield live handles. */
bool marvel_original_camblock_send_end(const MarvelOriginalCamBlockEndOps*,void*,const MarvelOriginalCamBlock*);
#endif
