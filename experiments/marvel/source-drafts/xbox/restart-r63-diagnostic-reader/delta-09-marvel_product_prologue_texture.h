#ifndef MARVEL_PRODUCT_PROLOGUE_TEXTURE_H
#define MARVEL_PRODUCT_PROLOGUE_TEXTURE_H
#include "marvel_product_prologue_character_factory.h"
#include "fx.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProloguePhysicalTexture MarvelProloguePhysicalTexture;
typedef struct MarvelPrologueTextureLease {
 const void *source_texture,*native_texture;
 uint64_t source_generation,lease;
 unsigned width,height;
} MarvelPrologueTextureLease;
typedef enum MarvelPrologueTextureVisit {
 MARVEL_PROLOGUE_TEXTURE_CTOR=1,MARVEL_PROLOGUE_TEXTURE_APPEND,MARVEL_PROLOGUE_TEXTURE_INIT,MARVEL_PROLOGUE_TEXTURE_RESET,MARVEL_PROLOGUE_TEXTURE_POST_RESET,MARVEL_PROLOGUE_TEXTURE_TICK,MARVEL_PROLOGUE_TEXTURE_POST_TICK,MARVEL_PROLOGUE_TEXTURE_VISIBILITY,MARVEL_PROLOGUE_TEXTURE_LINKS,MARVEL_PROLOGUE_TEXTURE_MESSAGE,MARVEL_PROLOGUE_TEXTURE_RENDER,MARVEL_PROLOGUE_TEXTURE_LOSE,MARVEL_PROLOGUE_TEXTURE_REGAIN,MARVEL_PROLOGUE_TEXTURE_POST_REGAIN
} MarvelPrologueTextureVisit;
typedef struct MarvelPrologueTextureOps {
 void *ctx;
 bool(*owns_source)(void*,const MarvelProloguePhysicalTexture*,MarvelPrologueTextureVisit);
 /* #17677 exact ShouldLoadFile + ContentManager.Load<ReloadableTexture>, actual source unpadded dimensions. */
 bool(*load_texture)(void*,MarvelProloguePhysicalTexture*,MarvelCookedBytes,MarvelPrologueTextureLease*);
 bool(*owns_texture)(void*,const MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*);
 bool(*base_visit)(void*,MarvelProloguePhysicalTexture*,MarvelPrologueTextureVisit,float,SceneObject*,int,const void*);
 bool(*read_render_priority)(void*,MarvelProloguePhysicalTexture*,float*);
 bool(*draw_texture)(void*,MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*,float,float,float,float,float,float,float,float,float,float,float,unsigned,const uint8_t[4],float);
 void(*fault)(void*,MarvelProloguePhysicalTexture*);
 /* Actual standalone #17671/#9330 constructor and #1961 base Read,
    no authored field overwrite before original ctor. Mandatory only
    genuine diagnostic source emission; no fake lifecycle callbacks. */
 bool(*diagnostic_construct_base)(void*,MarvelProloguePhysicalTexture*);
 bool(*diagnostic_read_base)(void*,MarvelProloguePhysicalTexture*);

} MarvelPrologueTextureOps;
struct MarvelProloguePhysicalTexture {
 TextureObject native;
 MarvelProductPrologueLayer *layer;
 MarvelProloguePhysicalData *data;
 const MarvelPrologueTextureOps *ops;
 const MarvelStage01TypedActor *typed;
 MarvelPrologueTextureLease lease;
 char *name;
 uint8_t color[4],override[4];
 float fade_duration;
 unsigned fade_state;
 bool has_override,constructed,appended,failed;
};
bool marvel_product_prologue_texture_construct(MarvelProloguePhysicalTexture**,MarvelProductPrologueLayer*,MarvelProloguePhysicalData*,const MarvelPrologueTextureOps*,MarvelPrologueLayerItem*);
bool marvel_product_prologue_texture_set_game_object(MarvelProloguePhysicalTexture*);
bool marvel_product_prologue_texture_set_empty_template(MarvelProloguePhysicalTexture*);
bool marvel_product_prologue_texture_append(MarvelProloguePhysicalTexture*);
bool marvel_product_prologue_texture_owns(const MarvelProloguePhysicalTexture*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_texture_visit(MarvelProloguePhysicalTexture*,MarvelPrologueTextureVisit,float,SceneObject*,int,const void*);
bool marvel_product_prologue_texture_render(MarvelProloguePhysicalTexture*);
bool marvel_product_prologue_texture_visibility_zone(const MarvelProloguePhysicalTexture*,Rect*);
#endif
#endif
