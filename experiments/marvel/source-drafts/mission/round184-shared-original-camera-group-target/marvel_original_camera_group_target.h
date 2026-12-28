#ifndef MARVEL_ORIGINAL_CAMERA_GROUP_TARGET_H
#define MARVEL_ORIGINAL_CAMERA_GROUP_TARGET_H
#include "marvel_original_scene_screen_visibility.h"
#include <math.h>
typedef enum MarvelOriginalGroupTempList {
    MARVEL_ORIGINAL_GROUP_POSITIONS,
    MARVEL_ORIGINAL_GROUP_FAR,
    MARVEL_ORIGINAL_GROUP_NEAR
} MarvelOriginalGroupTempList;
typedef struct MarvelOriginalCameraGroupTargetOps {
    void *ctx;
    bool (*owns_camera)(void *,MarvelOriginalRepresentativeRef);
    /* Real virtual body, including Marvel override if qualified. */
    bool (*get_use_legacy)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_center)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2 *);
    bool (*get_targets)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*should_camera_target)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_camera_follow_position)(void *,MarvelOriginalRepresentativeRef,bool *,MarvelOriginalScreenVec3 *);
    bool (*get_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3 *);
    bool (*as_body_component_owner)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_body_component)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_collision_rect)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect *);
    bool (*get_rect_center)(void *,MarvelOriginalScreenRect,int32_t *,int32_t *);
    bool (*point_to_vector3)(void *,int32_t,int32_t,MarvelOriginalScreenVec3 *);
    bool (*vector3_add)(void *,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3,MarvelOriginalScreenVec3 *);
    bool (*to_vector2)(void *,MarvelOriginalScreenVec3,MarvelOriginalScreenVec2 *);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_scene_is_3d)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_floor_height_ignoring_pits)(void *,MarvelOriginalRepresentativeRef,float *);
    bool (*source_get_floor)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*source_get_round)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_add)(void *,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2,MarvelOriginalScreenVec2 *);
    bool (*vector2_divide)(void *,MarvelOriginalScreenVec2,float,MarvelOriginalScreenVec2 *);
    bool (*set_group_target_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_temp_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupTempList,MarvelOriginalRepresentativeRef *);
    bool (*clear_temp_list)(void *,MarvelOriginalRepresentativeRef);
    bool (*add_temp_flags)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*add_temp_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*get_temp_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_temp_position)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalScreenVec2 *);
    bool (*get_temp_flags)(void *,MarvelOriginalRepresentativeRef,int32_t,int32_t *);
    bool (*get_group_direction)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*set_group_direction)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*set_group_target_x)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_group_target_y)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_projection_mode)(void *,MarvelOriginalRepresentativeRef,int32_t *);
} MarvelOriginalCameraGroupTargetOps;
#define MGT_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_camera(o->ctx,camera))
static inline bool marvel_original_camera_group_owned(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o)
{return o&&o->owns_camera&&marvel_original_representative_valid(camera)&&o->owns_camera(o->ctx,camera);}
/* Exact shared target projection prefix of #12953 and #12955; body
 * metadata only, no actual collision solve. Both source isinst calls
 * retained when first succeeds. */
static inline bool marvel_original_camera_target_projection(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o,
    MarvelOriginalRepresentativeRef actor,bool *eligible,MarvelOriginalScreenVec2 *out)
{
    bool active,target,has,is3d;MarvelOriginalScreenVec3 pos,center;MarvelOriginalScreenRect rect;
    MarvelOriginalRepresentativeRef iface={0},body={0},scene={0};
    *eligible=false;
    if(!marvel_original_representative_valid(actor)||!MGT_CALL(get_active,actor,&active))return false;
    if(!active)return true;
    if(!MGT_CALL(should_camera_target,actor,&target))return false;
    if(!target)return true;
    if(!MGT_CALL(get_camera_follow_position,actor,&has,&pos))return false;
    if(!has&&!MGT_CALL(get_position,actor,&pos))return false;
    if(!MGT_CALL(as_body_component_owner,actor,&iface)||!marvel_original_representative_nullable(iface))return false;
    if(iface.object){
        if(!MGT_CALL(as_body_component_owner,actor,&iface)||!marvel_original_representative_valid(iface)||
           !MGT_CALL(get_body_component,iface,&body)||!marvel_original_representative_nullable(body))return false;
    }
    if(body.object){
        int32_t x,y;
        if(!MGT_CALL(get_collision_rect,body,&rect)||!MGT_CALL(get_rect_center,rect,&x,&y)||!MGT_CALL(point_to_vector3,x,y,&center)||
           !MGT_CALL(vector3_add,pos,center,&pos))return false;
    }
    if(!MGT_CALL(to_vector2,pos,out)||!MGT_CALL(get_active_scene,&scene)||!marvel_original_representative_valid(scene)||
       !MGT_CALL(get_scene_is_3d,scene,&is3d))return false;
    if(is3d&&body.object){
        float floor;
        if(!MGT_CALL(get_floor_height_ignoring_pits,body,&floor))return false;
        out->y-=floor;
    }
    *eligible=true;return true;
}
static inline bool marvel_original_camera_group_enum(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o,
    MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef targets={0};
    return MGT_CALL(get_targets,camera,&targets)&&marvel_original_representative_valid(targets)&&
        MGT_CALL(get_enumerator,targets,out)&&marvel_original_representative_valid(*out);
}
static inline void marvel_original_camera_group_expand(MarvelOriginalScreenVec2 p,MarvelOriginalScreenVec2 *min,
    MarvelOriginalScreenVec2 *max,bool first)
{
    if(p.x<min->x||first)min->x=p.x;
    if(p.y<min->y||first)min->y=p.y;
    if(p.x>max->x||first)max->x=p.x;
    if(p.y>max->y||first)max->y=p.y;
}
/* Original #12953 center/extrema average (not arithmetic mean). */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_average_targets(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o,MarvelOriginalScreenVec2 *out)
{
    if(!out||!marvel_original_camera_group_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 min,max,sum,result;MarvelOriginalRepresentativeRef e={0};bool complete=false,first=true;
    if(!MGT_CALL(get_center,camera,&min)||!MGT_CALL(get_center,camera,&max)||
       !marvel_original_camera_group_enum(camera,o,&e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){
        bool more,eligible;MarvelOriginalScreenVec2 p;MarvelOriginalRepresentativeRef actor={0};
        if(!MGT_CALL(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MGT_CALL(get_current,e,&actor)||!marvel_original_camera_target_projection(camera,o,actor,&eligible,&p))break;
        if(!eligible)continue;
        marvel_original_camera_group_expand(p,&min,&max,first);first=false;
    }
    if(!o->owns_camera(o->ctx,camera)||!MGT_CALL(dispose,e)||!complete||
       !MGT_CALL(vector2_add,max,min,&sum)||!MGT_CALL(vector2_divide,sum,2.0f,&result))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=result;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool marvel_original_camera_group_temp(MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o,
    MarvelOriginalGroupTempList kind,MarvelOriginalRepresentativeRef *out)
{return MGT_CALL(get_temp_list,camera,kind,out)&&marvel_original_representative_valid(*out);}
/* Original virtual override Game.exe #4107. */
static inline MarvelOriginalRepresentativeResult marvel_original_beatemup_use_legacy_camera_averaging(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o,bool *out)
{
    if(!out||!marvel_original_camera_group_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t mode;
    if(!MGT_CALL(get_projection_mode,camera,&mode))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=mode!=3;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Original #12955 group target update. No movement/physical solve;
 * actual source temp list and per-axis retained writes only. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_update_group_target_position(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraGroupTargetOps *o,float delta,bool force)
{
    (void)delta; /* original body never reads Delta */
    if(!marvel_original_camera_group_owned(camera,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool legacy;
    if(!MGT_CALL(get_use_legacy,camera,&legacy))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(legacy){
        MarvelOriginalScreenVec2 p;
        if(marvel_original_camera_average_targets(camera,o,&p)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
           !MGT_CALL(set_group_target_position,camera,p))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    MarvelOriginalScreenVec2 center,min,max;
    MarvelOriginalRepresentativeRef list={0},e={0};
    if(!MGT_CALL(get_center,camera,&center)||!MGT_CALL(source_get_floor,center,&center))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int kind=0;kind<3;++kind){
        if(!marvel_original_camera_group_temp(camera,o,(MarvelOriginalGroupTempList)kind,&list)||!MGT_CALL(clear_temp_list,list))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(force&&!MGT_CALL(set_group_direction,camera,0))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    min=max=center;
    int32_t near_count[4]={0},far_count[4]={0};unsigned seen=0;
    if(!marvel_original_camera_group_enum(camera,o,&e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more,eligible;MarvelOriginalScreenVec2 p;MarvelOriginalRepresentativeRef actor={0};
        if(!MGT_CALL(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MGT_CALL(get_current,e,&actor)||!marvel_original_camera_target_projection(camera,o,actor,&eligible,&p))break;
        if(!eligible)continue;
        if(!MGT_CALL(source_get_round,p,&p))break;
        int32_t far=0,near=0;
        if(p.x<center.x-192.0f){far|=1;++far_count[0];}
        if(p.x>center.x+192.0f){far|=2;++far_count[1];}
        if(p.y<center.y-48.0f){far|=4;++far_count[2];}
        if(p.y>center.y+48.0f){far|=8;++far_count[3];}
        if(p.x<center.x+144.0f||(far&1)){near|=1;++near_count[0];}
        if(p.x>center.x-144.0f||(far&2)){near|=2;++near_count[1];}
        if(p.y<center.y+48.0f||(far&4)){near|=4;++near_count[2];}
        if(p.y>center.y-48.0f||(far&8)){near|=8;++near_count[3];}
        if(!marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_FAR,&list)||!MGT_CALL(add_temp_flags,list,far)||
           !marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_NEAR,&list)||!MGT_CALL(add_temp_flags,list,near)||
           !marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_POSITIONS,&list)||!MGT_CALL(add_temp_position,list,p))break;
        marvel_original_camera_group_expand(p,&min,&max,seen==0);++seen;
    }
    if(!o->owns_camera(o->ctx,camera)||!MGT_CALL(dispose,e)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(seen){
        if(fabsf(max.x-min.x)>288.0f){near_count[0]=near_count[1]=far_count[0]=far_count[1]=0;}
        else if(fabsf(max.y-min.y)>144.0f){near_count[2]=near_count[3]=far_count[2]=far_count[3]=0;}
    }
    int32_t horizontal=0,vertical=0,old;
    for(unsigned i=0;i<4;++i){
        unsigned other=i^1u;bool candidate=false;
        if(near_count[i]>0){
            candidate=near_count[i]>near_count[other];
            if(!candidate&&near_count[i]==near_count[other]){
                if(!MGT_CALL(get_group_direction,camera,&old))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
                candidate=(old&(1<<(int)i))!=0;
            }
            if(candidate&&far_count[other]==0){
                if(i<2)horizontal|=1<<(int)i;
                else vertical=1<<(int)i;
            }
        }
    }
    min=max=center;
    unsigned selected_x=0,selected_y=0;
    for(int32_t i=0;;++i){
        int32_t count,far,near;MarvelOriginalScreenVec2 p;
        if(!marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_POSITIONS,&list)||
           !MGT_CALL(get_temp_count,list,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        if(!marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_POSITIONS,&list)||!MGT_CALL(get_temp_position,list,i,&p)||
           !marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_FAR,&list)||!MGT_CALL(get_temp_flags,list,i,&far)||
           !marvel_original_camera_group_temp(camera,o,MARVEL_ORIGINAL_GROUP_NEAR,&list)||!MGT_CALL(get_temp_flags,list,i,&near))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        int32_t flags=far|near;
        if(horizontal&&(flags&horizontal)){
            if(p.x<min.x||!selected_x)min.x=p.x;
            if(p.x>max.x||!selected_x)max.x=p.x;
            ++selected_x;
        }
        if(vertical&&(flags&vertical)){
            if(p.y<min.y||!selected_y)min.y=p.y;
            if(p.y>max.y||!selected_y)max.y=p.y;
            ++selected_y;
        }
    }
    MarvelOriginalScreenVec2 sum,p;
    if(!MGT_CALL(vector2_add,max,min,&sum)||!MGT_CALL(vector2_divide,sum,2.0f,&p)||
       !MGT_CALL(set_group_direction,camera,vertical|horizontal))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(((horizontal&&selected_x)||force)&&!MGT_CALL(set_group_target_x,camera,p.x))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(((vertical&&selected_y)||force)&&!MGT_CALL(set_group_target_y,camera,p.y))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MGT_CALL
#endif
