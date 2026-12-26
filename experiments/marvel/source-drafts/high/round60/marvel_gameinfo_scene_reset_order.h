#ifndef MARVEL_GAMEINFO_SCENE_RESET_ORDER_H
#define MARVEL_GAMEINFO_SCENE_RESET_ORDER_H
#include <stdbool.h>
/* Original Scene2d.Reset #13172 IL0275 GameInfo.Singleton/SceneReset,
 * Game.exe #177 and Scene2d.set_DisableCameraShake #13137. This pure
 * order helper owns no source state; provider must authenticate each
 * actual reached source member. Editor skips all mutation. */
typedef struct MarvelGameInfoSceneResetOrder {
 void *ctx;
 bool (*gameinfo_get)(void*);
 bool (*editor_get)(void*,bool*);
 bool (*active_get)(void*);
 bool (*shaking_get)(void*,bool*);
 bool (*scene_store)(void*,bool);
 bool (*camera_list_store)(void*,bool);
 bool (*camera_list_clear)(void*);
} MarvelGameInfoSceneResetOrder;
static inline bool marvel_gameinfo_scene_reset_order(const MarvelGameInfoSceneResetOrder*o)
{
 bool editor=false,shaking=false;
 if(!o||!o->gameinfo_get||!o->editor_get||!o->active_get||!o->shaking_get||
    !o->scene_store||!o->camera_list_store||!o->camera_list_clear||
    !o->gameinfo_get(o->ctx)||!o->editor_get(o->ctx,&editor))return false;
 if(editor)return true;
 return o->active_get(o->ctx)&&o->shaking_get(o->ctx,&shaking)&&
    o->scene_store(o->ctx,!shaking)&&o->camera_list_store(o->ctx,!shaking)&&
    (shaking||o->camera_list_clear(o->ctx));
}
#endif
