#include "cooked_boot_settings.h"
#include <string.h>
#include <math.h>
#define PS "ParisSerializer."

typedef enum Kind {W_TEXT,W_FLOAT,W_INT,W_I64_OMIT,W_BOOL,W_RGBA,W_VEC2,W_OPTIONAL_COLOR,
                   W_COLORS,W_STRINGS,W_MUSIC,W_SOUND} Kind;
typedef struct Field { Kind kind; size_t offset; const char *shared; } Field;
#define OMIT ((size_t)-1)
#define WIRE(kind) {W_##kind,OMIT,NULL}
#define SHARED(kind,name) {W_##kind,OMIT,#name}
#define ENGINE(kind,member) {W_##kind,offsetof(MarvelCookedBootEngineSettings,member),NULL}
#define ENGINE_SHARED(kind,member,name) {W_##kind,offsetof(MarvelCookedBootEngineSettings,member),#name}
#define MENU(kind,member) {W_##kind,offsetof(MarvelCookedBootMenuSettings,member),NULL}

/* Unselected fields still have their exact source wire layouts. Platform-only
 * fields are discarded locally rather than exposing them in the port. */
static const Field engine[]={
    ENGINE(TEXT,action_sets), /* ActionSets */
    ENGINE(BOOL,allows_controller_hotswap_on_pc), /* AllowHotswappingInputsOnPC */
    WIRE(BOOL), /* AssertOnPlayfieldCollisionStepTooSmall */
    ENGINE_SHARED(FLOAT,default_attack_freeze_duration,AttackFreezeDuration), /* AttackFreezeDuration */
    SHARED(FLOAT,AutoScrollActiveCharacterSpeedFactor), /* AutoScrollActiveCharacterSpeedFactor */
    SHARED(FLOAT,AutoScrollAirHazardSpeedFactor), /* AutoScrollAirHazardSpeedFactor */
    SHARED(FLOAT,AutoScrollDeadCharacterSpeedFactor), /* AutoScrollDeadCharacterSpeedFactor */
    SHARED(FLOAT,AutoScrollDespawnBorder), /* AutoScrollDespawnBorder */
    SHARED(FLOAT,AutoScrollEdgeSpawnOffset), /* AutoScrollEdgeSpawnOffset */
    SHARED(FLOAT,AutoScrollGroundHazardSpeedFactor), /* AutoScrollGroundHazardSpeedFactor */
    SHARED(FLOAT,AutoScrollHazardWarningTimeThreshold), /* AutoScrollHazardWarningTimeThreshold */
    SHARED(FLOAT,AutoScrollParticleSpeedFactor), /* AutoScrollParticleSpeedFactor */
    SHARED(FLOAT,AutoScrollPickupScrollSpeedFactor), /* AutoScrollPickupScrollSpeedFactor */
    WIRE(FLOAT), /* BigRumble */
    SHARED(VEC2,ButtonDisplayButtonOffset), /* ButtonDisplayButtonOffset */
    SHARED(BOOL,ButtonDisplayButtonVerticalCenter), /* ButtonDisplayButtonVerticalCenter */
    WIRE(OPTIONAL_COLOR), /* ButtonDisplayDropShadowColor */
    SHARED(VEC2,ButtonDisplayIconOffset), /* ButtonDisplayIconOffset */
    WIRE(BOOL), /* ButtonDisplayIgnoreButtonSize */
    WIRE(OPTIONAL_COLOR), /* ButtonDisplayOutlineColor */
    WIRE(INT), /* ButtonDisplayTextCase */
    WIRE(OPTIONAL_COLOR), /* ButtonDisplayTextColor */
    WIRE(OPTIONAL_COLOR), /* ButtonDisplayTextGradientColor */
    SHARED(VEC2,ButtonDisplayTextOffset), /* ButtonDisplayTextOffset */
    ENGINE_SHARED(VEC2,camera_deadzone_horizontal,CameraDeadzoneHorizontal), /* CameraDeadzoneHorizontal */
    ENGINE_SHARED(VEC2,camera_deadzone_vertical,CameraDeadzoneVertical), /* CameraDeadzoneVertical */
    WIRE(INT), /* CircleDegreeIncrement */
    SHARED(FLOAT,DamageTakerInvulnerabilityBlinkFrequency), /* DamageTakerInvulnerabilityBlinkFrequency */
    SHARED(FLOAT,DamageTakerInvulnerabilityHurtDuration), /* DamageTakerInvulnerabilityHurtDuration */
    ENGINE(BOOL,default_3d_scenes), /* Default3DScenes */
    ENGINE(TEXT,default_camera_template), /* DefaultCameraTemplate */
    WIRE(RGBA), /* DefaultFontGradientColor */
    WIRE(RGBA), /* DefaultFontGradientColor2 */
    WIRE(BOOL), /* DefaultFontGradientSmooth */
    ENGINE(TEXT,default_hud), /* DefaultHUD */
    WIRE(FLOAT), /* DefaultMusicVolume */
    WIRE(FLOAT), /* DefaultSoundVolume */
    WIRE(FLOAT), /* DefaultVoiceOverVolume */
    WIRE(COLORS), /* DefinedColors */
    WIRE(I64_OMIT), /* platform-only field */
    WIRE(FLOAT), /* DLCMissingPopupOverlayFadeDuration */
    ENGINE_SHARED(FLOAT,input_double_tap_time,DoubleTapTime), /* DoubleTapTime */
    WIRE(TEXT), /* platform-only field */
    WIRE(TEXT), /* platform-only field */
    WIRE(TEXT), /* EpicDevIDDev */
    WIRE(TEXT), /* EpicDevIDRetail */
    WIRE(TEXT), /* EpicDevIDStaging */
    WIRE(TEXT), /* EpicProductID */
    WIRE(TEXT), /* EpicSandboxID */
    WIRE(TEXT), /* EpicSandboxIDDev */
    WIRE(TEXT), /* EpicSandboxIDStaging */
    WIRE(TEXT), /* platform-only field */
    WIRE(TEXT), /* platform-only field */
    WIRE(TEXT), /* GameCursor */
    ENGINE(TEXT,font_list), /* GameFontList */
    ENGINE_SHARED(VEC2,logical_resolution,GameResolution), /* GameResolution */
    WIRE(TEXT), /* platform-only field */
    WIRE(BOOL), /* HasOnlineMultiplayer */
    WIRE(BOOL), /* HasUGC */
    WIRE(FLOAT), /* LightRumble */
    ENGINE(BOOL,local_players_authoritative), /* LocalPlayersAuthoritative */
    ENGINE(INT,max_players), /* MaxPlayers */
    ENGINE(BOOL,menu_allow_mouse), /* MenuAllowMouse */
    WIRE(FLOAT), /* MidRumble */
    WIRE(FLOAT), /* NetworkActorPositionCorrectionThreshold */
    ENGINE(INT,save_slots), /* SaveSlots */
    ENGINE(TEXT,save_filename), /* SaveSystemFilename */
    WIRE(INT), /* SceneSectorReach */
    SHARED(VEC2,SceneSectorSize), /* SceneSectorSize */
    SHARED(FLOAT,ShadowOpacity), /* ShadowOpacity */
    SHARED(TEXT,ShadowPriority), /* ShadowPriority */
    ENGINE(BOOL,share_save_per_account), /* ShareSavePerAccount */
    WIRE(BOOL), /* ShouldSpawnDropFromCeiling */
    WIRE(TEXT), /* SoundsSettings */
    SHARED(FLOAT,StartTriggeredFadeDuration), /* StartTriggeredFadeDuration */
    SHARED(FLOAT,StopTriggeredFadeDuration), /* StopTriggeredFadeDuration */
    WIRE(BOOL), /* ToastSetAchievementName */
    WIRE(FLOAT), /* ToastShowDuration */
    WIRE(FLOAT), /* ToastSlideInDuration */
    WIRE(FLOAT), /* ToastSlideOutDuration */
    WIRE(INT), /* ToastStartDirection */
    WIRE(INT), /* UGCLimitToKeepIfNotOwner */
    WIRE(STRINGS), /* UGCTagsToKeep */
    WIRE(FLOAT), /* VideoVolumeFactor */
};

static const Field menu[]={
    WIRE(SOUND), /* ArmoredBarDepletedSound */
    WIRE(MUSIC), /* BossFightMusic */
    WIRE(SOUND), /* BossIntroLetterboxSound */
    WIRE(SOUND), /* ChallengeCompletedSound */
    WIRE(RGBA), /* ChallengeDescriptionColorCompleted */
    WIRE(RGBA), /* ChallengeDescriptionColorFailed */
    WIRE(RGBA), /* ChallengeDescriptionColorUpdate */
    WIRE(RGBA), /* ChallengeDescriptionOutlineColorCompleted */
    WIRE(RGBA), /* ChallengeDescriptionOutlineColorFailed */
    WIRE(RGBA), /* ChallengeDescriptionOutlineColorUpdate */
    WIRE(SOUND), /* ChallengeFailedSound */
    WIRE(RGBA), /* ChallengeTitleColorCompleted */
    WIRE(RGBA), /* ChallengeTitleColorFailed */
    WIRE(RGBA), /* ChallengeTitleColorUpdate */
    WIRE(RGBA), /* ChallengeTitleOutlineColorCompleted */
    WIRE(RGBA), /* ChallengeTitleOutlineColorFailed */
    WIRE(RGBA), /* ChallengeTitleOutlineColorUpdate */
    MENU(SOUND,character_confirm), /* CharacterSelectConfirmSound */
    MENU(SOUND,character_move), /* CharacterSelectMoveCursorSound */
    WIRE(MUSIC), /* CreditsMusic */
    WIRE(MUSIC), /* FinalBossFightMusic */
    WIRE(MUSIC), /* GameOverMusic */
    WIRE(SOUND), /* GoIndicatorSound */
    MENU(MUSIC,hero_and_map_music), /* HeroAndMapSelectionMusic */
    MENU(MUSIC,main_menu_music), /* MainMenuMusic */
    MENU(SOUND,menu_confirm), /* MenuConfirmSound */
    WIRE(SOUND), /* MenuDeleteSaveWarningSound */
    WIRE(SOUND), /* MenuDeniedSound */
    WIRE(SOUND), /* MenuEndScreenGlobalTallySound */
    WIRE(SOUND), /* MenuEndScreenPlayerTallySound */
    MENU(SOUND,menu_exit), /* MenuExitSound */
    WIRE(SOUND), /* MenuHorizontalMoveCursorSound */
    MENU(SOUND,cursor_move), /* MenuMoveCursorSound */
    WIRE(SOUND), /* MenuPauseSound */
    WIRE(SOUND), /* MenuQuitWarningSound */
    WIRE(SOUND), /* MenuRankUpSound */
    WIRE(SOUND), /* MenuToggleSound */
    WIRE(SOUND), /* MenuVaultUnlockingSound */
    WIRE(SOUND), /* MenuVaultUnlockSound */
    WIRE(SOUND), /* MenuWarningSound */
    WIRE(SOUND), /* ModifiersSound */
    MENU(SOUND,palette_change), /* PaletteChangeSound */
    WIRE(SOUND), /* PartyUpSound */
    MENU(SOUND,player_join[1]), /* Player2JoinSound */
    MENU(SOUND,player_join[2]), /* Player3JoinSound */
    MENU(SOUND,player_join[3]), /* Player4JoinSound */
    WIRE(SOUND), /* PlayerAmmoDepletedSound */
    WIRE(SOUND), /* PlayerDefaultKOSound */
    MENU(SOUND,player_swap), /* PlayerHeroSwapSound */
    MENU(SOUND,player_join[0]), /* PlayerJoinSound */
    WIRE(SOUND), /* PlayerTeamSpecialActivationSound */
    WIRE(MUSIC), /* PressAnyButtonMusic */
    WIRE(SOUND), /* PressAnyButtonSound */
    WIRE(MUSIC), /* StageEndMusic */
    WIRE(MUSIC), /* VaultAchievementsMusic */
    WIRE(MUSIC), /* VaultCorpsFilesMusic */
    WIRE(MUSIC), /* VaultCosmicMatrixMusic */
    WIRE(MUSIC), /* VaultHeroLabMusic */
};

static bool tag(MarvelCookedReader *r,const char *s)
{
    MarvelCookedBytes b;
    return marvel_cooked_string(r,&b)&&marvel_cooked_string_equals(b,s);
}
static bool string_array(MarvelCookedReader *r,bool colors)
{
    int32_t n;
    if(!marvel_cooked_i32(r,&n)||n<0||(size_t)n>(r->bytes.size-r->at)/(colors?6u:1u)) return false;
    for(int32_t i=0;i<n;++i) {
        MarvelCookedBytes v;
        if(colors&&(!tag(r,PS "TemplateColorsReadWriter")||!marvel_cooked_read_bytes(r,4,&v))) return false;
        if(!marvel_cooked_string(r,&v)) return false;
    }
    return true;
}
static bool consume(MarvelCookedReader *r,const Field *d,uint8_t *out,
    size_t ordinal,const MarvelCookedEngineSharedOps *visit)
{
    const size_t at=r->at;
    MarvelCookedBytes b;
    float f[2];
    int32_t i;
    bool v;
    const void *p=NULL;
    size_t n=0;
    switch(d->kind) {
    case W_MUSIC:
    case W_SOUND:
        if(!tag(r,d->kind==W_MUSIC?PS "MusicIDReadWriter":PS "SoundIDReadWriter")) return false;
        /* Both typed wrappers contain one string. */
        if(!marvel_cooked_string(r,&b)) return false;
        p=&b;n=sizeof b;break;
    case W_TEXT:
        if(!marvel_cooked_string(r,&b)) return false;
        p=&b;n=sizeof b;break;
    case W_FLOAT:
        if(!marvel_cooked_f32(r,f)) return false;
        p=f;n=sizeof f[0];break;
    case W_VEC2:
        if(!marvel_cooked_f32(r,f)||!marvel_cooked_f32(r,f+1)) return false;
        p=f;n=sizeof f;break;
    case W_INT:
        if(!marvel_cooked_i32(r,&i)) return false;
        p=&i;n=sizeof i;break;
    case W_BOOL:
        if(!marvel_cooked_flag(r,&v)) return false;
        p=&v;n=sizeof v;break;
    case W_I64_OMIT: return marvel_cooked_read_bytes(r,8,&b);
    case W_RGBA: return marvel_cooked_read_bytes(r,4,&b);
    case W_OPTIONAL_COLOR:
        return tag(r,PS "OptionalColorIDReadWriter")&&marvel_cooked_read_bytes(r,4,&b)&&
               tag(r,PS "ColorIDReadWriter")&&marvel_cooked_string(r,&b);
    case W_COLORS: return string_array(r,true);
    case W_STRINGS: return string_array(r,false);
    default: return false;
    }
    if(d->offset!=OMIT) memcpy(out+d->offset,p,n);
    if(visit && visit->field && d->shared) {
        MarvelCookedEngineSharedField x={.name=d->shared,.source_ordinal=ordinal,
            .raw={r->bytes.data+at,r->at-at}};
        switch(d->kind) {
        case W_TEXT: x.kind=MARVEL_ENGINE_SHARED_TEXT;x.value.text=b;break;
        case W_FLOAT: x.kind=MARVEL_ENGINE_SHARED_F32;x.value.vector[0]=f[0];break;
        case W_VEC2: x.kind=MARVEL_ENGINE_SHARED_VEC2;x.value.vector[0]=f[0];x.value.vector[1]=f[1];break;
        case W_BOOL: x.kind=MARVEL_ENGINE_SHARED_BOOL;x.value.flag=v;break;
        default: return false;
        }
        if (!visit->field(visit->ctx,&x)) return false;
    }
    return true;
}
static bool read(MarvelCookedBytes b,const char *type,const Field *f,size_t n,uint8_t *out,const MarvelCookedEngineSharedOps *visit)
{
    MarvelCookedReader r={b,0};
    if(!b.data||!tag(&r,type)) return false;
    for(size_t i=0;i<n;++i) if(!consume(&r,f+i,out,i,visit)) return false;
    return r.at==b.size;
}
bool marvel_cooked_boot_engine_settings_visit(MarvelCookedBytes b,
    const MarvelCookedEngineSharedOps *visit,MarvelCookedBootEngineSettings *out)
{
    MarvelCookedBootEngineSettings s={0};
    if(!out||!read(b,PS "EngineSettingsReadWriter",engine,sizeof engine/sizeof engine[0],(uint8_t *)&s,visit)) return false;
    *out=s;return true;
}
bool marvel_cooked_boot_engine_settings(MarvelCookedBytes b,MarvelCookedBootEngineSettings *out)
{
    return marvel_cooked_boot_engine_settings_visit(b,NULL,out);
}
bool marvel_cooked_boot_menu_settings(MarvelCookedBytes b,MarvelCookedBootMenuSettings *out)
{
    MarvelCookedBootMenuSettings s={0};
    if(!out||!read(b,PS "MenuSettingsReadWriter",menu,sizeof menu/sizeof menu[0],(uint8_t *)&s,NULL)) return false;
    *out=s;return true;
}

/* Same actual authored EngineSettings field order, selecting typed UI
 * fields only. All remaining fields consumed by existing strict schema. */
enum {UI_BUTTON_OFFSET=14,UI_BUTTON_VERTICAL=15,UI_ICON_OFFSET=17,
 UI_BUTTON_IGNORE=18,UI_TEXT_CASE=20,UI_TEXT_OFFSET=23,UI_COLORS=38,UI_RESOLUTION=55};
static bool ui_vec(MarvelCookedReader*r,float*out){return marvel_cooked_f32(r,out)&&marvel_cooked_f32(r,out+1)&&isfinite(out[0])&&isfinite(out[1]);}
static bool ui_colors(MarvelCookedReader*r,MarvelCookedEngineUIColor*color,size_t capacity,size_t*out){
 int32_t n;if(!marvel_cooked_i32(r,&n)||n<0||(size_t)n>capacity)return false;
 for(int32_t i=0;i<n;i++){
  MarvelCookedBytes rgba,name;
  if(!tag(r,PS "TemplateColorsReadWriter")||!marvel_cooked_read_bytes(r,4,&rgba)||
     !marvel_cooked_string(r,&name)||!name.size||memchr(name.data,0,name.size))return false;
  for(int32_t j=0;j<i;j++)if(color[j].name.size==name.size&&!memcmp(color[j].name.data,name.data,name.size))return false;
  memcpy(color[i].rgba,rgba.data,4);color[i].name=name;
 }
 *out=(size_t)n;return true;
}
bool marvel_cooked_boot_engine_ui_settings(MarvelCookedBytes b,MarvelCookedEngineUIColor*colors,size_t capacity,MarvelCookedEngineUISettings*out){
 if(!b.data||!out||!colors||!capacity)return false;
 MarvelCookedReader r={b,0};MarvelCookedBootEngineSettings scratch={0};MarvelCookedEngineUISettings s={.source=b,.colors=colors};
 if(!tag(&r,PS "EngineSettingsReadWriter"))return false;
 for(size_t i=0;i<sizeof engine/sizeof *engine;i++){
  const Field*f=engine+i;bool ok;
  switch(i){
  case UI_BUTTON_OFFSET:ok=f->kind==W_VEC2&&ui_vec(&r,s.button_offset);break;
  case UI_BUTTON_VERTICAL:ok=f->kind==W_BOOL&&marvel_cooked_flag(&r,&s.vertical_center);break;
  case UI_ICON_OFFSET:ok=f->kind==W_VEC2&&ui_vec(&r,s.button_icon_offset);break;
  case UI_BUTTON_IGNORE:ok=f->kind==W_BOOL&&marvel_cooked_flag(&r,&s.ignore_button_size);break;
  case UI_TEXT_CASE:ok=f->kind==W_INT&&marvel_cooked_i32(&r,&s.button_text_case);break;
  case UI_TEXT_OFFSET:ok=f->kind==W_VEC2&&ui_vec(&r,s.button_text_offset);break;
  case UI_COLORS:ok=f->kind==W_COLORS&&ui_colors(&r,colors,capacity,&s.color_count);break;
  case UI_RESOLUTION:ok=f->kind==W_VEC2&&ui_vec(&r,s.resolution);break;
  default:ok=consume(&r,f,(uint8_t*)&scratch,i,NULL);break;
  }
  if(!ok)return false;
 }
 if(r.at!=b.size||s.resolution[0]<=0||s.resolution[1]<=0)return false;
 *out=s;return true;
}
bool marvel_cooked_boot_engine_ui_color(const MarvelCookedEngineUISettings*s,MarvelCookedBytes k,uint32_t*out){
 if(!s||!s->source.data||!s->colors||!out||!k.data||!k.size)return false;
 for(size_t i=0;i<s->color_count;i++){
  const MarvelCookedEngineUIColor*c=s->colors+i;
  if(c->name.size==k.size&&!memcmp(c->name.data,k.data,k.size)){
   *out=(uint32_t)c->rgba[0]|(uint32_t)c->rgba[1]<<8|(uint32_t)c->rgba[2]<<16|(uint32_t)c->rgba[3]<<24;return true;
  }
 }
 return false;
}

bool marvel_cooked_boot_engine_video_volume_factor(MarvelCookedBytes b,float*out,MarvelCookedBytes*raw){
 if(!b.data||!out)return false;
 MarvelCookedReader r={b,0};MarvelCookedBootEngineSettings scratch={0};
 if(!tag(&r,PS "EngineSettingsReadWriter"))return false;
 const size_t fields=sizeof engine/sizeof *engine;
 _Static_assert(sizeof engine/sizeof *engine==84,"original EngineSettings final field changed");
 for(size_t i=0;i+1<fields;i++)if(!consume(&r,engine+i,(uint8_t*)&scratch,i,NULL))return false;
 size_t at=r.at;float value;
 if(engine[fields-1].kind!=W_FLOAT||!marvel_cooked_f32(&r,&value)||!isfinite(value)||r.at!=b.size)return false;
 *out=value;if(raw)*raw=(MarvelCookedBytes){b.data+at,r.at-at};return true;
}
