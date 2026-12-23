#include "marvel_stage01_attack_fx_input.h"
#include <string.h>
static bool animation(MarvelCookedReader*r,MarvelCookedBytes*out){
 MarvelCookedBytes type;
 return marvel_cooked_string(r,&type)&&marvel_cooked_string_equals(type,"ParisSerializer.AnimationIDReadWriter")&&marvel_cooked_string(r,out);
}
bool marvel_stage01_attack_fx_input_read(MarvelCookedBytes source,MarvelCookedBytes key,MarvelStage01AttackFXInput*out){
 if(!out||!key.size)return false;
 MarvelStage01AttackFXInput f={.source=source,.actor_key=key};
 MarvelCookedReader r={.bytes=source},tail={0};MarvelCookedBytes color;
 if(!marvel_cooked_flat_object_open(&r,&f.prefix,&tail)||r.at!=r.bytes.size||
    !marvel_cooked_string_equals(f.prefix.reader_name,"ParisSerializer.FXReadWriter")||
    !marvel_cooked_read_bytes(&tail,4,&color)||!marvel_cooked_string(&tail,&f.animator_key)||
    !marvel_cooked_i32(&tail,&f.orientation))return false;
 memcpy(f.animation_color,color.data,4);
 for(size_t i=0;i<4;i++)if(!marvel_cooked_i32(&tail,&f.audibility_zone[i]))return false;
 if(!marvel_cooked_flag(&tail,&f.enable_messages)||!marvel_cooked_flag(&tail,&f.face_right)||
    !marvel_cooked_flag(&tail,&f.reenable_messages)||!marvel_cooked_flag(&tail,&f.die_animation)||
    !marvel_cooked_flag(&tail,&f.die_timer)||!animation(&tail,&f.end_animation)||
    !marvel_cooked_f32(&tail,&f.parallax[0])||!marvel_cooked_f32(&tail,&f.parallax[1])||
    !marvel_cooked_flag(&tail,&f.persistent)||!animation(&tail,&f.start_animation)||
    !marvel_cooked_f32(&tail,&f.time_max)||!marvel_cooked_f32(&tail,&f.time_min)||tail.at!=tail.bytes.size)return false;
 *out=f;return true;
}
