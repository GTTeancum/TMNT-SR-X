#ifndef MARVEL_ORIGINAL_LOGO_CTOR_OWNER_H
#define MARVEL_ORIGINAL_LOGO_CTOR_OWNER_H
#include "marvel_original_tribute_logo_binding.h"
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_DISC_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_LOGO_SESSION_SOURCE) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE)
#include "marvel_stage01_native_boot_runtime.h"
typedef struct MarvelOriginalLogoCtorOwner MarvelOriginalLogoCtorOwner;
typedef enum MarvelOriginalLogoCtorVisit { MLC_LOGO_POS=1,MLC_ANIMATOR,MLC_CONTEXT_CHANNEL,MLC_CONTEXT_OBJECT,MLC_TYPE_NAME,MLC_CHANNEL_ID,MLC_PROPERTY_CHANGED,MLC_COMPLETE } MarvelOriginalLogoCtorVisit;
typedef struct MarvelOriginalLogoCtorOps {
 void*ctx;
 bool(*owns_actual_ctor)(void*,const MarvelOriginalLogoCtorOwner*,MarvelOriginalLogoCtorVisit);
 /* Actual source GetType().Name at #19955; exact LogoScreen type. */
 bool(*read_actual_type_name)(void*,const MarvelOriginalLogoCtorOwner*,MarvelCookedBytes*);
 /* Original #9169 set_ID tail actual RaisePropertyChanged(ID), same
    fresh logical source NetworkChannelID; root authenticates real event
    and absence of subscribers, never skip an actual handler. */
 bool(*raise_actual_id_changed)(void*,const MarvelOriginalLogoCtorOwner*);
} MarvelOriginalLogoCtorOps;
struct MarvelOriginalLogoCtorOwner {
 const MarvelOriginalLogoCtorOps*ops;
 MarvelOriginalTributeLogoBinding*binding;
 MarvelStage01NativeBootRuntime*runtime;
 const MarvelBootContextRequest*request;
 const MarvelStage01NativeBootContextInfo*shell;
 const void*manager;
 uint64_t manager_id,context,ticket,worker,animator_id,channel_id;
 MarvelCookedBytes channel_name;
 float logo_pos[2];
 int channel_index;
 unsigned channel,phase;
 bool complete,failed;
};
bool marvel_original_logo_ctor_visit(MarvelOriginalLogoCtorOwner*,const MarvelOriginalLogoCtorOps*,const MarvelLogoAnimatorOps*,MarvelOriginalTributeLogoBinding*,MarvelStage01NativeBootRuntime*,const MarvelBootContextRequest*,const MarvelStage01NativeBootContextInfo*);
#endif
#endif
