#include "marvel_original_box_metadata.h"
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
#define AB MARVEL_FRAME_ATTACK_BOX
#define VB MARVEL_FRAME_VULNERABILITY_BOX
static int32_t wrap(uint32_t n){return n<=INT32_MAX?(int32_t)n:(int32_t)((int64_t)n-INT64_C(4294967296));}
static const MarvelOriginalAnimatorQueryOps *query(const MarvelBoxMetadataOps *o){return o->setter&&o->setter->play?o->setter->play->query:0;}
static bool data(const MarvelBoxMetadataOps *o,const MarvelOriginalAnimatorCall *a,MarvelOriginalAnimatorRef *r){const MarvelOriginalAnimatorQueryOps*q=query(o);return q&&q->animation_data&&q->animation_data(q->ctx,a,r);}
static bool frame(const MarvelBoxMetadataOps *o,const MarvelOriginalAnimatorCall *a,MarvelOriginalAnimatorRef *r){return marvel_original_animator_get_current_frame(o->setter,a,r);}
static bool getter_visit(const MarvelBoxMetadataOps *o,void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef ref,unsigned method,MarvelOriginalAnimationMetadataCall*out){
    const MarvelOriginalAnimationMetadataInitOps*m=o->metadata;
    *out=(MarvelOriginalAnimationMetadataCall){0};
    return ref&&m&&m->owns_body&&o->metadata_getter_visit&&o->metadata_getter_visit(c,a,ref,method,out)&&out->object==ref&&out->source_visit&&m->owns_body(m->ctx,out,method);
}
static bool boxes(const MarvelBoxMetadataOps*o,void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef f,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef*b){
    MarvelOriginalAnimationMetadataCall visit;
    return getter_visit(o,c,a,f,k==AB?17013u:17015u,&visit)&&o->metadata->frame_metadata_list&&o->metadata->frame_metadata_list(o->metadata->ctx,&visit,k,b);
}
static bool count(const MarvelBoxMetadataOps*o,void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef b,int32_t*n){return b&&o->box_count&&o->box_count(c,a,b,n)&&*n>=0;}
static bool anim_count(const MarvelBoxMetadataOps*o,void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalFrameMetadataKind k,int32_t*out){
    MarvelOriginalAnimatorRef f,b,d;
    if(k==AB){if(!frame(o,a,&f))return false;if(!f){*out=0;return true;}return boxes(o,c,a,f,k,&b)&&count(o,c,a,b,out);}
    if(!data(o,a,&d))return false;
    if(!d){*out=0;return true;}
    if(!frame(o,a,&f))return false;
    if(!f){*out=0;return true;}
    if(!frame(o,a,&f)||!boxes(o,c,a,f,k,&b))return false;
    if(!b){*out=0;return true;}
    return frame(o,a,&f)&&boxes(o,c,a,f,k,&b)&&count(o,c,a,b,out);
}
static bool absent(const MarvelBoxMetadataOps*o,const MarvelOriginalAnimatorCall*a,bool name,MarvelBoxMetadataResult*r){
    const MarvelOriginalAnimatorQueryOps*q=query(o);
    if(!name){r->box=0;return true;}
    return q&&q->interned_empty_string&&q->interned_empty_string(q->ctx,a,&r->name)&&r->name;
}
static bool anim_item(const MarvelBoxMetadataOps*o,void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalFrameMetadataKind k,int32_t index,bool name,MarvelBoxMetadataResult*r){
    MarvelOriginalAnimatorRef d,f,b,x;int32_t n;MarvelOriginalAnimationMetadataCall hit;
    if(!data(o,a,&d))return false;
    if(!d)return absent(o,a,name,r);
    if(!frame(o,a,&f))return false;
    if(index<0)return absent(o,a,name,r);
    if(!boxes(o,c,a,f,k,&b)||!count(o,c,a,b,&n))return false;
    if(index>=n)return absent(o,a,name,r);
    if(!boxes(o,c,a,f,k,&b)||!b||!o->box_item||!o->box_item(c,a,b,index,&x))return false;
    if(name)return getter_visit(o,c,a,x,16998u,&hit)&&o->metadata->metadata_name&&o->metadata->metadata_name(o->metadata->ctx,&hit,k,x,&r->name);
    r->box=x;return true;
}
MarvelDamageRecordStatus marvel_original_animator_box_metadata(const MarvelBoxMetadataOps*o,void*c,const MarvelOriginalAnimatorCall*a,MarvelBoxMetadataMethod m,int32_t index,MarvelBoxMetadataResult*out){
    MarvelBoxMetadataResult r={0};bool ok;
    if(!o||!a||!a->animator||!a->source_visit||!out||!o->owns_animator_query||!o->owns_animator_query(c,a,m))return NS;
    switch(m){
    case MARVEL_BOX_ANIM_ATTACK_COUNT:ok=anim_count(o,c,a,AB,&r.count);break;
    case MARVEL_BOX_ANIM_VULN_COUNT:ok=anim_count(o,c,a,VB,&r.count);break;
    case MARVEL_BOX_ANIM_ATTACK_INFO:ok=anim_item(o,c,a,AB,index,false,&r);break;
    case MARVEL_BOX_ANIM_VULN_INFO:ok=anim_item(o,c,a,VB,index,false,&r);break;
    case MARVEL_BOX_ANIM_ATTACK_NAME:ok=anim_item(o,c,a,AB,index,true,&r);break;
    case MARVEL_BOX_ANIM_VULN_NAME:ok=anim_item(o,c,a,VB,index,true,&r);break;
    default:return NS;
    }
    if(!ok)return INC;
    *out=r;return DONE;
}
static bool through_wrapper(const MarvelBoxMetadataOps*o,void*c,MarvelArmorCharacter*a,MarvelOriginalAnimatorRef overlay,unsigned wrapper,MarvelBoxMetadataMethod method,int32_t index,MarvelBoxMetadataResult*r){
    MarvelOriginalAnimatorRef anim;MarvelOriginalAnimatorCall visit={0};
    if(overlay){if(!o->overlay_animator||!o->overlay_animator(c,overlay,&anim))return false;}
    else if(!o->character_animator||!o->character_animator(c,a,&anim))return false;
    return anim&&o->animator_visit&&o->animator_visit(c,a,overlay,anim,wrapper,method,&visit)&&visit.animator==anim&&visit.source_visit&&marvel_original_animator_box_metadata(o,c,&visit,method,index,r)==DONE;
}
static bool base_count(const MarvelBoxMetadataOps*o,void*c,MarvelArmorCharacter*a,MarvelOriginalFrameMetadataKind k,int32_t*n){
    MarvelBoxMetadataResult r;
    if(!through_wrapper(o,c,a,0,k==AB?17778u:17781u,k==AB?MARVEL_BOX_ANIM_ATTACK_COUNT:MARVEL_BOX_ANIM_VULN_COUNT,0,&r))return false;
    *n=r.count;return true;
}
static bool character_count(const MarvelBoxMetadataOps*o,void*c,MarvelArmorCharacter*a,MarvelOriginalFrameMetadataKind k,int32_t*out){
    MarvelOriginalAnimatorRef overlay;int32_t base;bool v;MarvelBoxMetadataResult extra;
    if(!base_count(o,c,a,k,&base)||!o->equipment_overlay_field||!o->equipment_overlay_field(c,a,&overlay))return false;
    if(overlay){
        if(!o->equipment_overlay_field(c,a,&overlay)||!overlay||!o->overlay_visible||!o->overlay_visible(c,overlay,&v))return false;
        if(v&&k==VB){if(!o->equipment_vulnerable||!o->equipment_vulnerable(c,a,&v))return false;}
        if(v){
            if(!o->equipment_overlay_field(c,a,&overlay)||!overlay||!through_wrapper(o,c,a,overlay,k==AB?1254u:1258u,k==AB?MARVEL_BOX_ANIM_ATTACK_COUNT:MARVEL_BOX_ANIM_VULN_COUNT,0,&extra))return false;
            base=wrap((uint32_t)base+(uint32_t)extra.count);
        }
    }
    *out=base;return true;
}
static bool character_item(const MarvelBoxMetadataOps*o,void*c,MarvelArmorCharacter*a,MarvelOriginalFrameMetadataKind k,int32_t index,bool name,MarvelBoxMetadataResult*r){
    MarvelOriginalAnimatorRef overlay;int32_t base;unsigned wrapper;MarvelBoxMetadataMethod anim_method;
    if(!base_count(o,c,a,k,&base))return false;
    anim_method=k==AB?(name?MARVEL_BOX_ANIM_ATTACK_NAME:MARVEL_BOX_ANIM_ATTACK_INFO):(name?MARVEL_BOX_ANIM_VULN_NAME:MARVEL_BOX_ANIM_VULN_INFO);
    if(index<base){wrapper=k==AB?(name?17784u:17779u):(name?17787u:17780u);return through_wrapper(o,c,a,0,wrapper,anim_method,index,r);}
    if(!o->equipment_overlay_field||!o->equipment_overlay_field(c,a,&overlay))return false;
    if(!overlay){if(!name){r->box=0;return true;}return o->static_empty_string&&o->static_empty_string(c,a,&r->name)&&r->name;}
    if(!o->equipment_overlay_field(c,a,&overlay)||!base_count(o,c,a,k,&base)||!overlay)return false;
    wrapper=k==AB?(name?1256u:1257u):(name?1261u:1260u);
    return through_wrapper(o,c,a,overlay,wrapper,anim_method,wrap((uint32_t)index-(uint32_t)base),r);
}
MarvelDamageRecordStatus marvel_original_character_box_metadata(const MarvelBoxMetadataOps*o,void*c,MarvelArmorCharacter*a,MarvelBoxMetadataMethod m,int32_t index,MarvelBoxMetadataResult*out){
    MarvelBoxMetadataResult r={0};bool ok;
    if(!o||!a||!out||!o->qualify_character||!o->qualify_character(c,a,m,index))return NS;
    switch(m){
    case MARVEL_BOX_CHAR_ATTACK_COUNT:ok=character_count(o,c,a,AB,&r.count);break;
    case MARVEL_BOX_CHAR_VULN_COUNT:ok=character_count(o,c,a,VB,&r.count);break;
    case MARVEL_BOX_CHAR_ATTACK_INFO:ok=character_item(o,c,a,AB,index,false,&r);break;
    case MARVEL_BOX_CHAR_VULN_INFO:ok=character_item(o,c,a,VB,index,false,&r);break;
    case MARVEL_BOX_CHAR_ATTACK_NAME:ok=character_item(o,c,a,AB,index,true,&r);break;
    case MARVEL_BOX_CHAR_VULN_NAME:ok=character_item(o,c,a,VB,index,true,&r);break;
    default:return NS;
    }
    if(!ok)return INC;
    *out=r;return DONE;
}
