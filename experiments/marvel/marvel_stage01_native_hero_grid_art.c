#include "marvel_stage01_native_hero_grid_art.h"
#include <math.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static const char *const grid_key="Animations\\Menu\\CharacterSelect\\HeroGrid\\HeroGrid";
static bool fail(MarvelNativeHeroGridArtOwner*o){if(o)o->failed=true;return false;}
static bool live(MarvelNativeHeroGridArtOwner*o){return o&&o->ready&&!o->failed&&o->art;}
static bool select_clip(MarvelNativeHeroGridArtOwner*o,MarvelFrontendAnimLease*l,Animator*a,MarvelCookedBytes clip)
{
    if(!clip.data||!clip.size||clip.size>=128||memchr(clip.data,0,clip.size)||
        !o->art->owns_animation(o->art->ctx,key(grid_key),l))return false;
    char name[128];memcpy(name,clip.data,clip.size);name[clip.size]=0;
    int id=animFind(l->view,name);
    if(id<0||!animatorRequireMarvelClip(a,(unsigned)id)||!animLoadRequiredVariantClip(l->view,(unsigned)id,l->texture_variant))return false;
    animatorSetAnim(a,id);return !animatorMarvelMessageFault(a);
}
static bool acquire(MarvelNativeHeroGridArtOwner*o,MarvelFrontendAnimLease*l,Animator*a,MarvelCookedBytes clip)
{
    if(!o->art->acquire_animation(o->art->ctx,key(grid_key),(MarvelCookedBytes){0},0,l)||!l->resource||!l->lease||
        !l->source_generation||!l->view||!l->view->hdr||l->view->hdr->paletteRows||l->texture_variant||
        !o->art->owns_animation(o->art->ctx,key(grid_key),l))return false;
    animatorInit(a,l->view);return select_clip(o,l,a,clip);
}
bool marvel_native_hero_grid_art_prepare(MarvelNativeHeroGridArtOwner*o,const MarvelFrontendPresenterOps*p,
    MarvelNativeMenuTextureOwner*t,const MarvelControllerOriginalContent*source,void*ctx,
    bool (*owns)(void*,uint64_t,const MarvelNativeHeroGridItem*))
{
    if(!o||o->ready||o->failed||!p||!p->acquire_animation||!p->owns_animation||!p->release_animation||!p->resolve_depth||
        !t||!t->prepared||!source||!owns)return fail(o);
    *o=(MarvelNativeHeroGridArtOwner){.art=p,.textures=t,.texture_source=source,.ctx=ctx,
        .owns_actual_grid_occurrence=owns,.ready=true};return true;
}
bool marvel_native_hero_grid_art_create(void*ctx,uint64_t zone,const MarvelNativeHeroGridItem*i,const char*a,const char*bg,const char*lock)
{
    MarvelNativeHeroGridArtOwner*o=ctx;
    if(!live(o)||!zone||!i||!i->item||!i->bg||!i->hero||!i->character||!a||strcmp(a,grid_key)||
        !bg||strcmp(bg,i->recommended?"RecommendedShadow":"DropShadow")||i->locked!=(i->lock!=0)||
        (i->locked?(!lock||strcmp(lock,"Menu\\Icons\\Locked")):lock!=NULL)||
        !o->owns_actual_grid_occurrence(o->ctx,zone,i)||o->count>=MARVEL_SOURCE_MAX_CHARACTERS)return fail(o);
    for(size_t j=0;j<o->count;++j)if(o->entries[j].item->item==i->item)return fail(o);
    MarvelNativeHeroGridArtEntry*e=o->entries+o->count;
    e->item=i;e->zone=zone;
    /* Original ctor names BG clip DropShadow/RecommendedShadow, then
     * animated hero named InternalName. On actual locked branch original
     * changes hero animation to Locked, never chooses another hero clip. */
    if(!acquire(o,&e->bg,&e->bg_animator,key(bg))||
        !acquire(o,&e->hero,&e->hero_animator,i->character->internal_name))return fail(o);
    if(i->locked){
        if(!select_clip(o,&e->hero,&e->hero_animator,key("Locked"))||!marvel_native_menu_texture_load(o->textures,o->texture_source,key(lock),&e->lock)||
            !marvel_native_menu_texture_owns(o->textures,o->texture_source,e->lock))return fail(o);
        e->lock_visible=false; /* source actual #2090 after MenuTextureControl.Init */
    }
    e->ready=true;++o->count;return true;
}
bool marvel_native_hero_grid_art_owns(void*ctx,const MarvelNativeHeroGridItem*i)
{
    MarvelNativeHeroGridArtOwner*o=ctx;if(!live(o)||!i)return false;
    for(size_t k=0;k<o->count;++k){MarvelNativeHeroGridArtEntry*e=o->entries+k;
        if(e->item==i)return e->ready&&o->owns_actual_grid_occurrence(o->ctx,e->zone,i)&&
            o->art->owns_animation(o->art->ctx,key(grid_key),&e->bg)&&o->art->owns_animation(o->art->ctx,key(grid_key),&e->hero)&&
            (!i->locked||(e->lock&&marvel_native_menu_texture_owns(o->textures,o->texture_source,e->lock)));
    }return false;
}
bool marvel_native_hero_grid_art_tick(MarvelNativeHeroGridArtOwner*o,float dt)
{
    if(!live(o)||!isfinite(dt)||dt<0)return fail(o);
    for(size_t j=0;j<o->count;++j){
        MarvelNativeHeroGridArtEntry*e=o->entries+j;if(!marvel_native_hero_grid_art_owns(o,e->item))return fail(o);
        if(e->item->hidden)continue;
        animatorTick(&e->bg_animator,dt);animatorTick(&e->hero_animator,dt);
        if(animatorMarvelMessageFault(&e->bg_animator)||animatorMarvelMessageFault(&e->hero_animator))return fail(o);
    }return true;
}
static bool draw(MarvelFrontendAnimLease*l,Animator*a,float x,float y,float depth)
{
    if(!l||!a||a->set!=l->view||a->anim<0||!animLoadRequiredVariantClip(l->view,(unsigned)a->anim,l->texture_variant))return false;
    if(a->visible)animDrawFrameColored(l->view,l->texture_variant,animatorFrame(a),x,y,depth,false,-1,0xffffffffu);
    return true;
}
bool marvel_native_hero_grid_art_draw(MarvelNativeHeroGridArtOwner*o,uint64_t zone,float ox,float oy)
{
    if(!live(o)||!zone||!isfinite(ox)||!isfinite(oy))return fail(o);
    float depth;
    /* Dynamic controls use source constructor default RenderPriorityID;
     * actual source priority owner resolves it, not arbitrary depth. */
    if(!o->art->resolve_depth(o->art->ctx,(MarvelCookedBytes){0},&depth)||!isfinite(depth))return fail(o);
    for(size_t j=0;j<o->count;++j){
        MarvelNativeHeroGridArtEntry*e=o->entries+j;const MarvelNativeHeroGridItem*i=e->item;
        if(e->zone!=zone||!marvel_native_hero_grid_art_owns(o,i))return fail(o);
        if(i->hidden)continue;
        if(!draw(&e->bg,&e->bg_animator,i->x+ox,i->y+oy,depth)||!draw(&e->hero,&e->hero_animator,i->x+ox,i->y+oy,depth))return fail(o);
        /* Constructor lock texture hidden. Later source UI owner must
         * reach actual visibility change before native texture draw. */
        if(e->lock_visible)return fail(o);
    }return true;
}

bool marvel_native_hero_grid_art_release(MarvelNativeHeroGridArtOwner*o)
{
    if(!o||!o->ready||!o->art)return false;
    bool ok=true;
    /* Retained source lease independent from shared native static textures.
     * Include a partially constructed entry if a genuine Init refused. */
    for(size_t i=0;i<MARVEL_SOURCE_MAX_CHARACTERS;++i){
        MarvelNativeHeroGridArtEntry*e=o->entries+i;
        if(e->hero.lease&&!o->art->release_animation(o->art->ctx,&e->hero))ok=false;
        if(e->bg.lease&&!o->art->release_animation(o->art->ctx,&e->bg))ok=false;
    }
    if(!ok)return fail(o);
    memset(o,0,sizeof *o);return true;
}
