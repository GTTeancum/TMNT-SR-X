#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_SPAWNPOINT_SOURCE_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_SPAWNPOINT_SOURCE_H
#include "cooked_stage01_catalog.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* The next exact authored reader occurrence, NOT an Init or player ID.
   This validates actual typed row identity and properties. Original
   PlayerSpawnPointReadWriter #1769 invokes base Read only; PlayerIndex
   has no serialized setter and is ctor -1 until original Init #17669. */
static inline bool marvel_prologue_diagnostic_spawnpoint_row(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a)
{
 return c&&c->objects&&c->object_count==67&&a==c->objects+4&&
   a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT&&!a->is_texture&&!a->field_count&&
   marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.PlayerSpawnPointReadWriter")&&
   marvel_cooked_string_equals(a->common.name,"PlayerSpawner")&&
   marvel_cooked_string_equals(a->common.render_priority,"Default")&&
   marvel_cooked_string_equals(a->common.instance_properties,"Position,Name,InstanceProperties,RenderPriority")&&
   a->common.starts_active&&a->common.x==56.f&&a->common.y==216.f&&a->common.z==0.f;
}
#endif
#endif
