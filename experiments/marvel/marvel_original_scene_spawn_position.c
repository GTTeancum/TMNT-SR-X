#include "marvel_original_scene_spawn_position.h"
#include <math.h>
#include <limits.h>
static bool finite3(MarvelOriginalSpawnPosition p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool zero(MarvelOriginalSpawnPosition p){return p.x==0.f&&p.y==0.f&&p.z==0.f;}
static bool intok(float f){return isfinite(f)&&(double)f>=INT32_MIN&&(double)f<=INT32_MAX;}
static bool flag(const MarvelOriginalSpawnPosOps*o,MarvelOriginalSpawnPositionReceipt*r,float x,float y,uint32_t*out)
{
    if(!intok(x)||!intok(y)||!o->read_flag(o->ctx,x,y,out)||r->flag_reads==SIZE_MAX)return false;
    ++r->flag_reads;return true;
}
static bool height(const MarvelOriginalSpawnPosOps*o,MarvelOriginalSpawnPositionReceipt*r,float x,float y,float*out)
{
    int16_t v;if(!isfinite(x)||!isfinite(y)||!o->read_height(o->ctx,x,y,&v)||r->height_reads==SIZE_MAX)return false;
    ++r->height_reads;*out=fmaxf(0.f,(float)v);return true;
}
bool marvel_original_scene_get_spawn_position(const MarvelOriginalSpawnPosOps*o,int32_t id,bool at,MarvelOriginalSpawnPositionReceipt*out)
{
    if(!o||!out||id<0||!o->read_forced_position||!o->read_current_camera||!o->read_spawn_count||!o->read_spawn_point||
       !o->read_player_body_count||!o->read_player_body||!o->read_playfield||!o->read_flag||!o->read_height||
       !o->read_allow_spawning_over_pits||!o->read_drop_from_ceiling||!o->read_game_resolution_height)return false;
    MarvelOriginalSpawnPositionReceipt r={0};uint8_t scene_id;MarvelOriginalSpawnPosition forced={0},fallback={0};
    if(!o->read_forced_position(o->ctx,&scene_id,&forced)||!finite3(forced))return false;
    /* #13180 0x0c..0x2a immediate original source return, no marker,
       current camera, terrain or drop-height query. */
    if(!zero(forced)&&!scene_id){r.result=forced;r.branch=MARVEL_ORIGINAL_SPAWN_FORCED;*out=r;return true;}
    size_t count=0;MarvelOriginalSpawnCamera c={0};
    if(!o->read_spawn_count(o->ctx,&count)||!o->read_current_camera(o->ctx,&c)||
       !isfinite(c.zoom)||c.zoom<=0.f||!intok(c.x)||!intok(c.y)||
       !intok(c.width/c.zoom)||!intok(c.height/c.zoom)||c.width/c.zoom<1.f||c.height/c.zoom<1.f)return false;
    const int32_t sx=(int32_t)c.x,sy=(int32_t)c.y,sw=(int32_t)(c.width/c.zoom),sh=(int32_t)(c.height/c.zoom);
    if((int64_t)sx+sw>INT32_MAX||(int64_t)sy+sh>INT32_MAX)return false;
    bool considered=false,found=false;
    for(size_t i=0;i<count;i++){
        int32_t player;MarvelOriginalSpawnPosition p;
        if(!o->read_spawn_point(o->ctx,i,&player,&p)||!finite3(p)||!intok(p.x)||!intok(p.y))return false;
        ++r.spawn_points;
        if(player!=id&&considered)continue;
        considered=true;fallback=p;
        /* Original RectangleExtensions.Contains(Vector2) -> ToPoint
         * conv.i4 each, then FNA left/top inclusive right/bottom exclusive. */
        const int32_t x=(int32_t)p.x,y=(int32_t)p.y;
        if(at||(x>=sx&&y>=sy&&x<sx+sw&&y<sy+sh)){
            found=true;r.result=p;r.branch=MARVEL_ORIGINAL_SPAWN_MARKER;
        }
    }
    if(!found){
        if(!o->read_player_body_count(o->ctx,&count))return false;
        for(size_t i=0;i<count;i++){
            /* The original enumerates all remaining list items, but casts
             * and reads Active/IsActivePlayerObject only until first found.
             * Provider reads actual identity/order; after found no flag or
             * pose request. This loop's later rows are retained by the
             * provider's already-qualified actual enumeration count. */
            ++r.player_bodies;
            if(found)continue;
            bool active=false,selected=false;MarvelOriginalSpawnPosition p;
            if(!o->read_player_body(o->ctx,i,&active,&selected,&p))return false;
            if(active&&selected){if(!finite3(p))return false;found=true;r.result=p;r.branch=MARVEL_ORIGINAL_SPAWN_EXISTING_PLAYER;}
        }
    }
    bool is3d;int32_t scale;
    if(!found){
        if(!o->read_playfield(o->ctx,&is3d,&scale)||scale<=0)return false;
        /* FNA Vector2.operator /(scalar) #2122 multiplies both
         * components by a stored reciprocal, unlike GetScreenZone's
         * scalar div instructions. CenterPos applies /zoom then /2. */
        const float inv=1.f/c.zoom;
        const float center_y=c.y+(c.height*inv)*.5f;
        float x=c.x+(c.width*inv)*.5f,y=c.y+(float)sh;
        if(!isfinite(center_y)||!isfinite(x)||!isfinite(y))return false;
        bool terrain=false;
        /* #13180 0x2ea..0x2fa: continue while !found OR sample Y>centerY.
           Source begins at camera bottom with exact integer screen height;
           scans up TileScale, then one TileScale left and restarts bottom. */
        do {
            if(r.terrain_candidates==SIZE_MAX)return false;++r.terrain_candidates;
            uint32_t f0;bool pits;
            if(!flag(o,&r,x,y,&f0)||!o->read_allow_spawning_over_pits(o->ctx,&pits))return false;
            const uint32_t mask=pits?768u:256u;
            if(f0&mask){
                uint32_t fplus,fminus;
                if(!flag(o,&r,x,y+16.f,&fplus)||!flag(o,&r,x,y-16.f,&fminus))return false;
                if((fplus&mask)&&(fminus&mask)){
                    float z;if(!height(o,&r,x,y,&z))return false;
                    if(z<32767.f){
                        terrain=true;r.result=(MarvelOriginalSpawnPosition){x,y,0.f};r.branch=MARVEL_ORIGINAL_SPAWN_TERRAIN;
                        if(is3d){bool drop;if(!o->read_drop_from_ceiling(o->ctx,&drop))return false;
                            if(drop)r.result.z+=z+(float)sh;}
                    }
                }
            }
            float next=y-(float)scale;if(!isfinite(next)||next>=y)return false;y=next;
            if(y<0.f){
                next=x-(float)scale;if(!isfinite(next)||next>=x)return false;x=next;y=c.y+(float)sh;
            }
            if(x<0.f){
                /* Exact original Debug.Throw(string) #9922 forwards
                 * #9923 release literal ret. The authored fallback is
                 * used even if zero; never invent a safe ground point. */
                ++r.release_throw_visits;r.result=fallback;r.branch=MARVEL_ORIGINAL_SPAWN_RELEASE_THROW_FALLBACK;
                break;
            }
        }while(!terrain||y>center_y);
    }
    /* #13180 0x2ff..0x358: at-spawn true bypasses final height; otherwise
       original Scene2d.Is3D branch gets real source floor unconditionally,
       then adds actual GameResolution.Y only if ShouldSpawnDropFromCeiling. */
    if(!at){
        if(!o->read_playfield(o->ctx,&is3d,&scale)||scale<=0)return false;
        if(is3d){bool drop;float h;if(!height(o,&r,r.result.x,r.result.y,&h)||!o->read_drop_from_ceiling(o->ctx,&drop))return false;
            r.result.z=h;
            if(drop){if(!o->read_game_resolution_height(o->ctx,&h)||!isfinite(h)||h<=0.f)return false;r.result.z+=h;}
        }
    }
    if(!r.branch||!finite3(r.result))return false;
    *out=r;return true;
}
