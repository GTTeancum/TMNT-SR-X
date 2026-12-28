#ifndef MARVEL_ORIGINAL_LOGO_SEQUENCE_BINDING_H
#define MARVEL_ORIGINAL_LOGO_SEQUENCE_BINDING_H
#include "marvel_original_fmod_logo_source.h"
#if defined(TMNX_MARVEL_DOTEMU_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE)
typedef struct MarvelOriginalLogoSequenceBinding MarvelOriginalLogoSequenceBinding;
typedef struct MarvelOriginalLogoSequenceOps {
 void*ctx;
 /* Actual independent same original source physical plain textures and
    native derived view identities. No fallback or legacy byte proof. */
 bool(*owns_actual_second_retained)(void*,const MarvelOriginalLogoSequenceBinding*);
 bool(*owns_actual_previous)(void*,const MarvelOriginalLogoSequenceBinding*,const MarvelFrontendAnimLease*);
 bool(*owns_actual_second_derived)(void*,const MarvelOriginalLogoSequenceBinding*,const MarvelFrontendAnimLease*);
 bool(*owns_actual_static)(void*,const MarvelOriginalLogoSequenceBinding*);
 /* Actual #1833 same renderer/GameScale getter prefix, then actual
    dependent draw current target. Third real HD source branch callback
    owns End/Begin/viewport/projection/restore and physical source texture. */
 bool(*visit_actual_draw_prefix)(void*,const MarvelOriginalLogoSequenceBinding*);
 bool(*owns_actual_draw)(void*,const MarvelOriginalLogoSequenceBinding*);
 bool(*draw_actual_static_hd)(void*,const MarvelOriginalLogoSequenceBinding*);
} MarvelOriginalLogoSequenceOps;
struct MarvelOriginalLogoSequenceBinding {
 const MarvelOriginalLogoSequenceOps*ops;
 const MarvelOriginalDotemuContentOps*second_ops;
 const MarvelOriginalFmodLogoOps*third_ops;
 MarvelOriginalTributeLogoBinding*first;
 MarvelOriginalDotemuContentSource second;
 MarvelOriginalFmodLogoSource third;
 MarvelStage01NativeBootLogoSourceOps original_session;
 MarvelProductLaterLogoSourceOps later_disc;
 bool prepared,failed;
};
/* After same R120 first binding, BEFORE actual first context enter.
   Extends existing stable session callbacks, not a parallel BootSession. */
bool marvel_original_logo_sequence_bind(MarvelOriginalLogoSequenceBinding*,const MarvelOriginalLogoSequenceOps*,const MarvelOriginalDotemuContentOps*,const MarvelOriginalFmodLogoOps*,MarvelOriginalTributeLogoBinding*);
#endif
#endif
