#ifndef MARVEL_TYPED_ANIMATION_MESSAGES_H
#define MARVEL_TYPED_ANIMATION_MESSAGES_H

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "animdata.h"

/* Original Paris.Engine.Graphics.Animations.CustomMessageTypes constants,
 * verified from owned metadata. Keep typed custom distinct from the
 * original AnimationStringMessage route; no numeric or colon-name aliases.
 */
typedef enum {
    MARVEL_CUSTOM_SPAWN=0, MARVEL_CUSTOM_COMBAT_REACTION=1,
    MARVEL_CUSTOM_THROW_REACTION=2, MARVEL_CUSTOM_SHAKE_OBJECT=3,
    MARVEL_CUSTOM_ACTIVATE_SPAWNER=4, MARVEL_CUSTOM_CAMERA_SHAKE=5,
    MARVEL_CUSTOM_PLAYFIELD_FLASH=6, MARVEL_CUSTOM_ACTIVATE_TRIGGER=7,
    MARVEL_CUSTOM_OTHER=8
} MarvelCustomAnimationType;

/* Original CombatReactionAnimationMessageData.Reaction enum metadata. */
typedef enum {
    MARVEL_REACTION_END_OF_ANTIC=0, MARVEL_REACTION_START_OF_RECOVERY=1,
    MARVEL_REACTION_SHOOT=2, MARVEL_REACTION_HURT=3,
    MARVEL_REACTION_ARMOR_OFF=4, MARVEL_REACTION_LANDED=5,
    MARVEL_REACTION_TEAM_SPECIAL_HOLD=6
} MarvelCombatReactionState;

typedef struct {const char *data;size_t size;} MarvelAnimationText;
typedef enum {
    MARVEL_SPAWN_PARENT=0, MARVEL_SPAWN_INVERT_PARENT=1,
    MARVEL_SPAWN_FLIP=2, MARVEL_SPAWN_NO_FLIP=3
} MarvelSpawnFlip;

typedef struct {
    int32_t type;
    const char *original_value; /* exact preserved original source */
    bool decoded; /* false for types with no concrete parser in this subset */
    union {
        struct {MarvelAnimationText path, animation, anchor;
                MarvelSpawnFlip flip;bool linked;} spawn;
        /* Original enum textual value and optional actual anchor. The
         * actual Character/Player reaction owner resolves the source enum.
         * NULL anchor differs from a serialized empty second field. */
        struct {MarvelCombatReactionState state;MarvelAnimationText reaction,anchor;} combat;
        struct {bool horizontal,vertical;float rotation;
                MarvelAnimationText anchor,animation_to_play;
                float offset_y,freeze_duration;} thrown;
        struct {MarvelAnimationText anchor;} spawner;
    } value;
} MarvelTypedAnimationValue;

static inline bool marvel_animation_text_eq(MarvelAnimationText x,const char *s)
{
    return x.data&&s&&x.size==strlen(s)&&!memcmp(x.data,s,x.size);
}
static inline bool marvel_animation_split(const char *s,MarvelAnimationText *out,
                                         size_t cap,size_t *count)
{
    if(!s||!out||!cap||!count)return false;
    size_t n=0;
    for(const char *p=s;;){
        if(n==cap)return false;
        const char *q=strchr(p,':');
        out[n++]=(MarvelAnimationText){p,q?(size_t)(q-p):strlen(p)};
        if(!q)break;
        p=q+1; /* preserve serialized empty fields, including tail */
    }
    *count=n;return true;
}
static inline bool marvel_animation_bool(MarvelAnimationText in,bool *out)
{
    if(marvel_animation_text_eq(in,"True")){*out=true;return true;}
    if(marvel_animation_text_eq(in,"False")){*out=false;return true;}
    return false;
}
static inline bool marvel_animation_float(MarvelAnimationText text,float *out)
{
    char tmp[48];
    if(!text.data||!text.size||text.size>=sizeof tmp)return false;
    /* Actual admitted original decimal subset; no locale alias/NaN. */
    for(size_t i=0;i<text.size;i++){
        char c=text.data[i];
        if(!(c>='0'&&c<='9')&&c!='-'&&c!='+'&&c!='.')return false;
    }
    memcpy(tmp,text.data,text.size);tmp[text.size]=0;
    char *end=NULL;float f=strtof(tmp,&end);
    if(end!=tmp+text.size||!isfinite(f))return false;
    *out=f;return true;
}

/* Exact source parser subset for currently reached typed original rows.
 * Original Parse methods split Value by colon and default absent/invalid
 * enum fields. We admit actual known source encodings only; never invent
 * values for malformed/unqualified variants. Other types remain raw
 * explicit unavailable unless an authentic original owner proves no-op or
 * separately qualifies their concrete decoder. */
static inline bool marvel_decode_typed_animation_value(int32_t type,const char *raw,
                                                        MarvelTypedAnimationValue *out)
{
    if(!raw||!out)return false;
    MarvelTypedAnimationValue v={.type=type,.original_value=raw};
    MarvelAnimationText s[7]={{0}};size_t n=0;
    switch(type){
    case MARVEL_CUSTOM_SPAWN:
        if(!marvel_animation_split(raw,s,5,&n)||n!=5||!s[0].size||
           !marvel_animation_bool(s[4],&v.value.spawn.linked))return false;
        v.value.spawn.path=s[0];v.value.spawn.animation=s[1];v.value.spawn.anchor=s[3];
        if(marvel_animation_text_eq(s[2],"Parent"))v.value.spawn.flip=MARVEL_SPAWN_PARENT;
        else if(marvel_animation_text_eq(s[2],"InvertParent"))v.value.spawn.flip=MARVEL_SPAWN_INVERT_PARENT;
        else if(marvel_animation_text_eq(s[2],"Flip"))v.value.spawn.flip=MARVEL_SPAWN_FLIP;
        else if(marvel_animation_text_eq(s[2],"NoFlip"))v.value.spawn.flip=MARVEL_SPAWN_NO_FLIP;
        else return false;
        break;
    case MARVEL_CUSTOM_COMBAT_REACTION: {
        if(!marvel_animation_split(raw,s,2,&n)||!s[0].size)return false;
        static const char *const actual_names[]={"EndOfAntic","StartOfRecovery","Shoot",
            "Hurt","ArmorOff","Landed","TeamSpecialHold"};
        size_t i=0;
        while(i<sizeof actual_names/sizeof actual_names[0]&&
              !marvel_animation_text_eq(s[0],actual_names[i]))i++;
        if(i==sizeof actual_names/sizeof actual_names[0])return false;
        v.value.combat.state=(MarvelCombatReactionState)i;
        v.value.combat.reaction=s[0];v.value.combat.anchor=s[1];
        break;
    }
    case MARVEL_CUSTOM_THROW_REACTION:
        if(!marvel_animation_split(raw,s,7,&n)||n!=7||
           !marvel_animation_bool(s[0],&v.value.thrown.horizontal)||
           !marvel_animation_bool(s[1],&v.value.thrown.vertical)||
           !marvel_animation_float(s[2],&v.value.thrown.rotation)||
           !marvel_animation_float(s[5],&v.value.thrown.offset_y)||
           !marvel_animation_float(s[6],&v.value.thrown.freeze_duration)||
           !s[4].size)return false;
        v.value.thrown.anchor=s[3];v.value.thrown.animation_to_play=s[4];
        break;
    case MARVEL_CUSTOM_ACTIVATE_SPAWNER:
        if(!marvel_animation_split(raw,s,1,&n)||n!=1)return false;
        v.value.spawner.anchor=s[0];break;
    default:
        *out=v;return true;
    }
    v.decoded=true;*out=v;return true;
}

/* Original actual BasicAnimated and BasicShadow classes (not a Button,
 * Character, Spawner or arbitrary subclass) forward both message methods
 * through GameAnimationMessageSystem. Original Game.exe override simply
 * calls base AnimationMessageSystem; string handler is truly empty; custom
 * only Spawn, CameraShake and PlayfieldFlash have branches. Character and
 * Player/Enemy override the custom path separately and MUST NOT use this
 * no-op classification. */
static inline bool marvel_original_exact_basic_noop(uint32_t kind,int32_t custom)
{
    return kind==TANM_MSG_EVENT || (kind==TANM_MSG_MARVEL_CUSTOM&&
           custom!=MARVEL_CUSTOM_SPAWN&&custom!=MARVEL_CUSTOM_CAMERA_SHAKE&&
           custom!=MARVEL_CUSTOM_PLAYFIELD_FLASH);
}
#endif

