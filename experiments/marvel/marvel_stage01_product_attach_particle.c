#include "marvel_stage01_product_attach_particle.h"
bool marvel_stage01_product_common_attach_particle(MarvelStage01ProductCommonOwner*o,MarvelOriginalGlobalPoolRuntime*g,MarvelParticleRuntimeOwner*p,
 void*u,bool(*owns)(void*,const MarvelOriginalGlobalPoolRuntime*,const MarvelParticleRuntimeOwner*))
{
 if(!o||!o->prepared||o->failed||o->class_only||o->common.failed||!g||!g->prepared||!g->source_product_mode||
    !p||!p->prepared||p->global_failed||p->direct_count||g->particle!=p||p->source_generation!=o->source_generation||
    g->dictionary.source_generation!=o->source_generation||p->pool_generation||!p->has_spawn_bin||
    !p->global_pools||p->global_pools->ctx!=g||!owns||!owns(u,g,p))return false;
 if(o->common.particles&&o->common.particles!=p)return false;
 o->common.particles=p;return owns(u,g,p);
}
