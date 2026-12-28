#include "marvel_stage01_ordinary_spawn_source.h"
#ifdef TMNX_MARVEL_SCENE_ORDINARY_SPAWN_SOURCE
#include <math.h>
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool zero3(Vec3 p){return p.x==0.f&&p.y==0.f&&p.z==0.f;}
static bool scope(MarvelStage01OrdinarySpawnOwner*o,MarvelSourcePlayer*p,bool at,bool force)
{
 return o&&o->entered&&o->ops&&o->spawn&&o->spawn->ordinary==o&&
    marvel_stage01_spawn_owns_ordinary(o->spawn,p,at,force)&&
    o->ops->owns(o->ops->ctx,o->spawn,p);
}
bool marvel_stage01_ordinary_spawn_bind(MarvelStage01OrdinarySpawnOwner*o,MarvelStage01ProductSceneSpawnPlayers*s,const MarvelStage01OrdinarySpawnSource*x)
{
 if(!o||o->spawn||!s||!s->prepared||s->failed||s->ordinary||s->reset_visit||s->source_initialized||
    !s->room||!s->room->selection_observed||!s->room->selection.original_story_handoff||
    !x||!x->ctx||!x->owns||!x->read_template0_nonempty||!x->read_contains_key||!x->read_can_spawn||!x->read_player_id||
    !x->read_forced||!x->read_scene_id||!x->query_spawn_points||!x->read_screen_zone||!x->read_point||
    !x->read_point_player_index||!x->read_point_position||!x->screen_contains_point_2d||
    !x->read_actor_order||!x->read_actor_active||!x->read_actor_is_active_player||!x->read_actor_position||!x->read_is_3d||
    !x->read_height_at||!x->read_should_drop||!x->read_resolution_y||!x->spawn_gameinfo||!x->send_player_message17)return false;
 *o=(MarvelStage01OrdinarySpawnOwner){.spawn=s,.ops=x};s->ordinary=o;return true;
}
/* Actual #13180 partial source interpreter. The terrain search at IL014c
 * intentionally remains unavailable: neither a failed search nor a default
 * zero/point fallback is fabricated. Every getter belongs to the real
 * source query or exact branch-local receiver. */
static bool position(MarvelStage01OrdinarySpawnOwner*o,MarvelSourcePlayer*p,bool at,bool force,unsigned id,Vec3*out)
{
 const MarvelStage01OrdinarySpawnSource*x=o->ops;void*c=x->ctx;
 const Scene*s=o->spawn->room->scene;
 const MarvelSceneParticipants*m=&o->spawn->room->participants;
 Vec3 v={0},fallback={0};bool chosen=false,seen=false;
 #define CALL(expr) do{if(!(expr)||!scope(o,p,at,force))return false;}while(0)
 CALL(x->read_forced(c,&v));if(!finite3(v))return false;
 if(!zero3(v)){
   unsigned scene_id;CALL(x->read_scene_id(c,s,&scene_id));
   if(!scene_id){CALL(x->read_forced(c,&v));if(!finite3(v))return false;*out=v;return true;}
 }
 uint64_t query=0,zone=0;size_t count=0;
 CALL(x->query_spawn_points(c,s,&query,&count));if(!query)return false;
 v=(Vec3){0};
 CALL(x->read_screen_zone(c,s,&zone));if(!zone)return false;
 for(size_t i=0;i<count;++i){
   uint64_t row=0;unsigned index;bool contains=false;
   CALL(x->read_point(c,query,i,&row));if(!row)return false;
   CALL(x->read_point_player_index(c,row,&index));
   if(index!=id&&seen)continue;
   seen=true;CALL(x->read_point_position(c,row,&fallback));if(!finite3(fallback))return false;
   if(!at){CALL(x->screen_contains_point_2d(c,zone,row,&contains));if(!contains)continue;}
   chosen=true;CALL(x->read_point_position(c,row,&v));if(!finite3(v))return false;
 }
 /* Original Values and nested list enumeration, not the sorted
  * native array. Require actual ordered source membership evidence. */
 if(!chosen){
   uint64_t order[MARVEL_SCENE_SEATS*MARVEL_SCENE_HEROES_PER_SEAT]={0};size_t n=0,expected=0;
   for(unsigned i=0;i<m->count;++i)expected+=m->seats[i].count;
   CALL(x->read_actor_order(c,s,m,order,&n));
   if(n!=expected||n>sizeof(order)/sizeof(order[0]))return false;
   for(size_t i=0;i<n;++i){
     MarvelSceneBinding binding;bool a=false;uint64_t actor=order[i];
     if(!actor||!marvel_scene_actor_binding(m,actor,&binding))return false;
     for(size_t j=0;j<i;++j)if(order[j]==actor)return false;
     if(chosen)continue;
     CALL(x->read_actor_active(c,s,actor,&a));if(!a)continue;
     CALL(x->read_actor_is_active_player(c,s,actor,&a));if(!a)continue;
     CALL(x->read_actor_position(c,s,actor,&v));if(!finite3(v))return false;
     chosen=true;
   }
 }
 if(!chosen)return false; /* #13180 IL014c genuine terrain search unresolved. */
 if(!at){
   bool is3d=false;CALL(x->read_is_3d(c,s,&is3d));
   if(is3d){
     float h=0.f;bool drop=false;CALL(x->read_height_at(c,s,v,&h));
     if(!isfinite(h))return false;v.z=fmaxf(h,0.f);
     CALL(x->read_should_drop(c,&drop));
     if(drop){float y;CALL(x->read_resolution_y(c,&y));if(!isfinite(y))return false;v.z+=y;}
   }
 }
 #undef CALL
 if(!finite3(v))return false;*out=v;return true;
}
static bool visit(MarvelStage01OrdinarySpawnOwner*o,MarvelSourcePlayer*p,bool at,bool force,bool*spawned)
{
 const MarvelStage01OrdinarySpawnSource*x=o->ops;void*c=x->ctx;
 MarvelStage01RoomOwner*r=o->spawn->room;bool yes=false;unsigned id;Vec3 pos;
 #define CALL(expr) do{if(!(expr)||!scope(o,p,at,force))return false;}while(0)
 /* #13181 IL0049..0090 exactly: three independent source getters.
  * True result, spawned=false is genuine refusal, not missing authority. */
 CALL(x->read_template0_nonempty(c,p,&yes));if(!yes)return true;
 CALL(x->read_contains_key(c,&r->participants,p,&yes));
 bool stored=false;for(unsigned i=0;i<r->participants.count;++i)if(r->participants.seats[i].participant==p->id)stored=true;
 if(stored!=yes)return false;if(yes)return true;
 CALL(x->read_can_spawn(c,p,&yes));if(!yes)return true;
 CALL(x->read_player_id(c,p,&id));if(id!=p->player_id)return false;
 if(!position(o,p,at,force,id,&pos))return false;
 CALL(x->spawn_gameinfo(c,r,p,pos,at,force));
 /* #175 really inserts the selected source dictionary key and bodies;
  * no synthetic Message17 when the native placement owner did nothing. */
 const MarvelSceneSeat*seat=NULL;
 for(unsigned i=0;i<r->participants.count;++i)
   if(r->participants.seats[i].participant==p->id)seat=r->participants.seats+i;
 if(!seat||!seat->count||seat->player_id!=(int32_t)p->player_id)return false;
 CALL(x->send_player_message17(c,r,p));
 #undef CALL
 *spawned=true;return true;
}
bool marvel_stage01_ordinary_spawn_visit(MarvelStage01OrdinarySpawnOwner*o,MarvelSourcePlayer*p,bool at,Vec3 request,bool force,bool*spawned)
{
 if(!o||o->entered||!spawned||!zero3(request))return false;
 o->entered=true;bool out=false;bool ok=scope(o,p,at,force)&&visit(o,p,at,force,&out);
 o->entered=false;if(ok)*spawned=out;return ok;
}
#endif
