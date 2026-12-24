#ifndef MARVEL_ORIGINAL_EFFECT_OWNER_H
#define MARVEL_ORIGINAL_EFFECT_OWNER_H
#include "marvel_original_effect_program.h"
typedef struct {
    void *ctx;
    bool (*owns_actual_manifest)(void*,MarvelCookedBytes,uint64_t);
    /* Returns stable actual original user-provided FXB resource extent. */
    bool (*read_actual_effect)(void*,const char*,MarvelCookedBytes*);
    bool (*owns_actual_effect_bytes)(void*,const char*,MarvelCookedBytes,uint64_t);
    bool (*owns_actual_install_visit)(void*,const char*,size_t); /* 5 Renderer, 4 GameContextManager */
    bool (*owns_actual_sampler_visit)(void*);
    bool (*owns_actual_shader_visit)(void*,const char*,uint64_t,const MarvelSourceShaderInvocation*,bool pixel);
} MarvelOriginalEffectOwnerOps;
typedef struct {
    const char *name;
    uint8_t sha[32];uint32_t extent;
    MarvelOriginalEffectProgram program;uint64_t identity;
} MarvelOriginalEffectEntry;
typedef struct {
    MarvelOriginalEffectOwnerOps ops;MarvelCookedBytes manifest;
    MarvelOriginalEffectEntry entries[MARVEL_SOURCE_EFFECT_COUNT];
    uint64_t generation,*serial,sampler_identity;size_t installed;
    bool prepared,failed;
} MarvelOriginalEffectOwner;
bool marvel_original_effect_owner_prepare(MarvelOriginalEffectOwner*,MarvelCookedBytes,uint64_t,uint64_t*,MarvelOriginalEffectOwnerOps);
bool marvel_original_effect_install(void*,const char*,uint64_t*);
bool marvel_original_effect_owns(void*,const char*,uint64_t);
/* Actual Renderer.Init sampler slot1 PointClamp, AlphaTestEffect
 * VertexColorEnabled, White diffuse, Greater reference0, world/view
 * identity and current original Projection retained by source renderer.
 * Native source alpha test is executed by this owner, not an install
 * boolean standing in for a shader. */
bool marvel_original_effect_install_sampler(void*,uint64_t*);
bool marvel_original_effect_owns_sampler(void*,uint64_t);
bool marvel_original_effect_alpha_test(MarvelOriginalEffectOwner*,uint64_t,MarvelShaderVec textured,MarvelShaderVec vertex,MarvelShaderVec*out,bool*discarded);
bool marvel_original_effect_run(MarvelOriginalEffectOwner*,const char*,uint64_t,bool pixel,const MarvelSourceShaderInvocation*,MarvelSourceShaderResult*);
const MarvelSourceShaderProgram* marvel_original_effect_program(const MarvelOriginalEffectOwner*,const char*,uint64_t,bool pixel);
#endif
