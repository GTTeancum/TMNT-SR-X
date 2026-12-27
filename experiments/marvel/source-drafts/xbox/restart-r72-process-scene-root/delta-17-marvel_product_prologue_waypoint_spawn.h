#ifndef MARVEL_PRODUCT_PROLOGUE_WAYPOINT_SPAWN_H
#define MARVEL_PRODUCT_PROLOGUE_WAYPOINT_SPAWN_H
#include "marvel_product_prologue_character_factory.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProloguePathActor MarvelProloguePathActor;
typedef enum MarvelProloguePathVisit {
 MARVEL_PROLOGUE_PATH_CTOR=1,MARVEL_PROLOGUE_PATH_APPEND,MARVEL_PROLOGUE_PATH_INIT,MARVEL_PROLOGUE_PATH_RESET,MARVEL_PROLOGUE_PATH_POST_RESET,MARVEL_PROLOGUE_PATH_PRE_TICK,MARVEL_PROLOGUE_PATH_TICK,MARVEL_PROLOGUE_PATH_POST_TICK,MARVEL_PROLOGUE_PATH_VISIBILITY,MARVEL_PROLOGUE_PATH_LINKS,MARVEL_PROLOGUE_PATH_MESSAGE,MARVEL_PROLOGUE_PATH_RENDER,MARVEL_PROLOGUE_PATH_LOSE,MARVEL_PROLOGUE_PATH_REGAIN,MARVEL_PROLOGUE_PATH_POST_REGAIN
} MarvelProloguePathVisit;
typedef struct MarvelPrologueWaypointInfo {float x,y,tolerance;} MarvelPrologueWaypointInfo;
typedef enum MarvelProloguePathCtorPart {MPPC_PATH_SEGMENT_LIST=1,MPPC_PATH_WAYPOINT_LIST} MarvelProloguePathCtorPart;
/* The actual original List objects have retained identities separate
   from each backing array. WaypointInfo class instances are retained
   individually; the native points array is a value mirror only. */
typedef struct MarvelProloguePathSourceList {void**items;size_t count,capacity;} MarvelProloguePathSourceList;
typedef struct MarvelProloguePathOps {
 void*ctx;
 bool(*owns_source)(void*,const MarvelProloguePathActor*,MarvelProloguePathVisit);
 bool(*base_visit)(void*,MarvelProloguePathActor*,MarvelProloguePathVisit,float,SceneObject*,int,const void*);
 bool(*read_base_source)(void*,MarvelProloguePathActor*);
 bool(*read_editor)(void*,const MarvelProloguePathActor*,bool*);
 /* Exact Scene2d.GetGameObjectsOfType<PlayerSpawnPoint> source query; real
    same physical source objects, including currently uninitialized rows. */
 bool(*read_spawn_count)(void*,const MarvelProloguePathActor*,size_t*);
 bool(*read_spawn)(void*,const MarvelProloguePathActor*,size_t,MarvelProloguePathActor**);
 void(*fault)(void*,MarvelProloguePathActor*);
 bool(*diagnostic_ctor_list)(void*,MarvelProloguePathActor*,MarvelProloguePathCtorPart,const MarvelProloguePathSourceList*);
 bool(*diagnostic_construct_base)(void*,MarvelProloguePathActor*);
 /* Actual #1793 nested class constructor/base Read then literal typed
    field stores; exact actual original Waypoints getter/Add follows. */
 bool(*diagnostic_read_waypoint)(void*,MarvelProloguePathActor*,size_t,MarvelPrologueWaypointInfo*,const MarvelCookedRoleField*,const MarvelCookedRoleField*);
 bool(*diagnostic_add_waypoint)(void*,MarvelProloguePathActor*,size_t,MarvelPrologueWaypointInfo*,MarvelProloguePathSourceList*);
} MarvelProloguePathOps;
struct MarvelProloguePathActor {
 SceneObject native; /* physical original class, not a stock generic actor */
 MarvelProductPrologueLayer*layer;
 MarvelProloguePhysicalData*data;
 const MarvelStage01TypedActor*typed;
 const MarvelProloguePathOps*ops;
 char*name;
 MarvelPrologueWaypointInfo*points;
 MarvelProloguePathSourceList source_segments,source_waypoints;
 CameraSegment*segments;
 size_t count,segment_count;
 float length;
 int player_index;
 bool allow_go,constructed,appended,failed;
};
bool marvel_product_prologue_path_construct(MarvelProloguePathActor**,MarvelProductPrologueLayer*,MarvelProloguePhysicalData*,const MarvelProloguePathOps*,MarvelPrologueLayerItem*);
bool marvel_product_prologue_path_set_game_object(MarvelProloguePathActor*);
bool marvel_product_prologue_path_set_empty_template(MarvelProloguePathActor*);
bool marvel_product_prologue_path_append(MarvelProloguePathActor*);
bool marvel_product_prologue_path_owns(const MarvelProloguePathActor*,const MarvelPrologueLayerItem*);
bool marvel_product_prologue_path_visit(MarvelProloguePathActor*,MarvelProloguePathVisit,float,SceneObject*,int,const void*);
bool marvel_product_prologue_path_is_live(const MarvelProloguePathActor*);
#endif
#endif
