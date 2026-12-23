#ifndef MARVEL_STAGE01_HERO_TRAIL_H
#define MARVEL_STAGE01_HERO_TRAIL_H
#include "marvel_stage01_native_body_materializer.h"
#include "marvel_retained_anim_owner.h"
typedef struct MarvelSourceTrailItem {
    float x,y,rotation;
    int32_t clip,frame;
    bool visible,flipped;
} MarvelSourceTrailItem;
typedef struct MarvelSourceHeroTrail {
    MarvelStage01DetachedBody *body;
    const MarvelRetainedAnimOwner *resources;
    const MarvelRetainedAnimAsset *asset;
    const Animator *target;
    MarvelSourceTrailItem items[5];
    size_t count;
    float interval,timer,extra_timer,blink_timer,blink_interval;
    bool source_indexed,active,force_active,following,initialized;
    uint8_t colors[5][4];
    size_t color_count;
    /* Actual installed native renderer Trail shader filter operations;
     * used when any visible item is reached, not an inactive fake filter. */
    void (*begin_trail)(const uint8_t color[4]);
    void (*end_trail)(void);
} MarvelSourceHeroTrail;
bool marvel_source_hero_trail_init(MarvelSourceHeroTrail *,MarvelStage01DetachedBody *,
    const MarvelRetainedAnimOwner *,const MarvelRetainedAnimAsset *,bool actual_indexed_shader);
bool marvel_source_hero_trail_reset(MarvelSourceHeroTrail *);
bool marvel_source_hero_trail_tick(MarvelSourceHeroTrail *,float dt);
bool marvel_source_hero_trail_stop(MarvelSourceHeroTrail *);
#endif
