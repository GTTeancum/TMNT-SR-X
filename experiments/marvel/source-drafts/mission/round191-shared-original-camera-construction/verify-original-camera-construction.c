#include "marvel_original_camera_construction.h"
#define main verify_prior_base
#include "../round186-shared-original-camera-reset-lifecycle/verify-original-camera-reset-lifecycle.c"
#undef main
typedef struct T {
 F f;bool editor,renderer_present,blocks_present,cache_hit;unsigned debug_alloc,debug_stores,zoom_writes,editor_reads,render_reads,types,sizes,fade_writes,clear_count,cache_reads;
 Ref fields[5];MarvelOriginalSceneTypeCacheOps cache;
} T;
static bool zoom_field(void*v,Ref c,float x){T*t=v;assert(owns(v,c)&&x==1);if(!ev(v,'z'))return false;t->zoom_writes++;return true;}
static bool targets_new(void*v,Ref*out){*out=ref(v,2);return ev(v,'T');}
static bool targets_store(void*v,Ref c,Ref r){assert(owns(v,c)&&eq(r,ref(v,2)));return ev(v,'t');}
SIMPLE(base_ctor,'C')
SIMPLE(must_null,'M')
static bool size_set(void*v,Ref c,V2 p){T*t=v;assert(owns(v,c));assert(t->sizes==0?!p.x&&!p.y:p.x==640&&p.y==480);if(!ev(v,'S'))return false;t->sizes++;return true;}
static bool context(void*v,Ref*out){*out=ref(v,1);return ev(v,'c');}
static bool editor_read(void*v,Ref r,bool*out){T*t=v;assert(eq(r,ref(v,1)));*out=t->editor;t->editor_reads++;return ev(v,'e');}
static bool new_fade(void*v,Ref*out){*out=ref(v,10);return ev(v,'F');}
static bool fader_set(void*v,Ref c,Ref r){assert(owns(v,c)&&eq(r,ref(v,10)));return ev(v,'f');}
static bool fading(void*v,Ref c,bool b){T*t=v;assert(owns(v,c)&&b!=t->editor);if(!ev(v,'Y'))return false;t->fade_writes++;return true;}
static bool matrix(void*v,Ref*out){*out=ref(v,6);return ev(v,'I');}
static bool proj(void*v,Ref c,Ref r){assert(owns(v,c)&&eq(r,ref(v,6)));return ev(v,'i');}
static bool camera_type(void*v,Ref c,int32_t n){T*t=v;assert(owns(v,c)&&n==0);if(!ev(v,'K'))return false;t->types++;return true;}
static bool renderer(void*v,Ref*out){T*t=v;*out=t->renderer_present?ref(v,7+t->render_reads):(Ref){0};t->render_reads++;return ev(v,'R');}
static bool screen(void*v,Ref r,V2*out){assert(eq(r,ref(v,8)));*out=(V2){640,480};return ev(v,'s');}
static bool logger(void*v,Ref*out){*out=ref(v,9);return ev(v,'L');}
static bool warn(void*v,Ref r){assert(eq(r,ref(v,9)));return ev(v,'w');}
static bool dvec(void*v,Ref c,MarvelOriginalBeatCameraCtorVec2Field k,V2 z){assert(owns(v,c)&&!z.x&&!z.y&&k>=0&&k<6);return ev(v,(char)('a'+k));}
static bool debug_new(void*v,Ref*out){T*t=v;assert(t->debug_alloc<2);*out=ref(v,15+t->debug_alloc++);return ev(v,'N');}
static bool debug_store(void*v,Ref c,MarvelOriginalBeatCameraCtorListField k,Ref r){T*t=v;assert(owns(v,c)&&(unsigned)k==t->debug_stores&&eq(r,ref(v,15+k)));if(!ev(v,'n'))return false;t->debug_stores++;return true;}
FL(line_drag,'j',-1.0f)
FL(navigate,'q',1.0f)
static bool permit(void*v,Ref c,bool b){assert(owns(v,c)&&b);return ev(v,'P');}
static bool clear_blocks(void*v,Ref r){T*t=v;assert(eq(r,ref(v,18)));if(!ev(v,'B'))return false;t->clear_count++;return true;}
static bool field_get(void*v,Ref c,MarvelOriginalBeatResetField k,Ref*out){T*t=v;assert(owns(v,c));*out=t->fields[k];return ev(v,(char)('a'+k));}
static bool field_set(void*v,Ref c,MarvelOriginalBeatResetField k,Ref r){T*t=v;assert(owns(v,c));if(!ev(v,(char)('A'+k)))return false;t->fields[k]=r;return true;}
static bool active_scene(void*v,Ref*out){*out=ref(v,11);return ev(v,'Q');}
static bool cache_owns(void*v,const MarvelOriginalSceneCacheRef*r){return ((F*)v)->own&&eq(r->scene,ref(v,11))&&eq(r->dictionary,ref(v,12));}
static bool handle(void*v,Ref h,Ref*out){assert(eq(h,ref(v,13)));*out=ref(v,14);return ev(v,'h');}
static bool contains(void*v,Ref d,Ref ty,bool*out){assert(eq(d,ref(v,12))&&eq(ty,ref(v,14)));*out=true;return ev(v,'t');}
static bool cache_get(void*v,Ref d,Ref ty,Ref*out){assert(eq(d,ref(v,12))&&eq(ty,ref(v,14)));*out=ref(v,15);return ev(v,'g');}
static bool updated(void*v,Ref c,bool*out){assert(eq(c,ref(v,15)));*out=true;return ev(v,'u');}
static bool cache_objects(void*v,Ref c,Ref*out){T*t=v;assert(eq(c,ref(v,15)));*out=ref(v,16);t->cache_reads++;return ev(v,'l');}
static bool bind_cache(void*v,Ref s,MarvelOriginalBeatResetType k,MarvelOriginalSceneCacheRef*out,Ref*h,const MarvelOriginalSceneTypeCacheOps**p){T*t=v;assert(eq(s,ref(v,11))&&k==MBR_TYPE_WAYPOINT_CONTAINER_20);*out=(MarvelOriginalSceneCacheRef){s,ref(v,12)};*h=ref(v,13);*p=&t->cache;return ev(v,'b');}
static bool first(void*v,Ref l,Ref*out){T*t=v;assert(eq(l,ref(v,16)));*out=t->cache_hit?ref(v,17):(Ref){0};return ev(v,'f');}
static bool cast(void*v,Ref in,MarvelOriginalBeatResetType k,Ref*out){assert(k==MBR_TYPE_WAYPOINT_CONTAINER_20);*out=in;return ev(v,'a');}
static MarvelOriginalCameraConstructorOps ctor(T*t){return (MarvelOriginalCameraConstructorOps){t,owns,zoom_field,targets_new,targets_store,base_ctor,must_null,new_fade,fader_set,context,editor_read,matrix,proj,camera_type,renderer,screen,logger,warn};}
static MarvelOriginalCameraResetOps resetops(T*t){MarvelOriginalCameraResetOps r=ops(&t->f);r.set_size=size_set;r.set_start_faded_out=fading;return r;}
static MarvelOriginalCameraViewOps viewops(T*t){return (MarvelOriginalCameraViewOps){.ctx=t,.owns_camera=owns,.get_context_manager=context,.get_editor_mode=editor_read,.store_zoom=zoom_field};}
static MarvelOriginalBeatCameraConstructorOps dctor(T*t){return (MarvelOriginalBeatCameraConstructorOps){t,owns,z2,dvec,debug_new,debug_store,line_drag,navigate,permit,clear_blocks};}
static MarvelOriginalBeatResetOps dreset(T*t){
 t->cache=(MarvelOriginalSceneTypeCacheOps){.ctx=t,.owns=cache_owns,.type_from_handle=handle,.contains_type=contains,.get_cache=cache_get,.get_updated=updated,.get_cache_objects=cache_objects};
 return (MarvelOriginalBeatResetOps){.ctx=t,.owns=owns,.get_ref=field_get,.set_ref=field_set,.get_active_scene=active_scene,.bind_scene_cache=bind_cache,.first_or_default=first,.cast_instance=cast};
}
static unsigned check_ctor(T seed,bool derived){
 T t=seed;MarvelOriginalCameraConstructorOps c=ctor(&t);MarvelOriginalCameraResetOps r=resetops(&t);MarvelOriginalCameraViewOps v=viewops(&t);MarvelOriginalBeatCameraConstructorOps d=dctor(&t);
 MarvelOriginalRepresentativeResult result=derived?marvel_original_beatemup_camera_construct(ref(&t.f,0),&d,&c,&r,&v):marvel_original_camera_construct(ref(&t.f,0),&c,&r,&v);
 assert(result==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&t.f.stores==3&&t.zoom_writes==2&&t.editor_reads==2&&t.types==(derived?2u:1u)&&t.fade_writes==1&&t.sizes==(t.renderer_present?2u:1u)&&t.render_reads==(t.renderer_present?2u:1u)&&t.debug_stores==(derived?2u:0u));
 unsigned n=1;
 for(unsigned i=1;i<=t.f.used;++i){T x=seed;x.f.failed=i;c=ctor(&x);r=resetops(&x);v=viewops(&x);d=dctor(&x);result=derived?marvel_original_beatemup_camera_construct(ref(&x.f,0),&d,&c,&r,&v):marvel_original_camera_construct(ref(&x.f,0),&c,&r,&v);assert(result==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.f.used==i&&!strncmp(x.f.trace,t.f.trace,i));n++;}
 return n;
}
int main(void){
 unsigned n=check_ctor((T){.f={.own=true},.renderer_present=true},false);
 n+=check_ctor((T){.f={.own=true},.editor=true},true);
 n+=check_ctor((T){.f={.own=true},.renderer_present=true},true);
 T t={.f={.own=true},.cache_hit=true};MarvelOriginalCameraConstructorOps c=ctor(&t);MarvelOriginalCameraResetOps r=resetops(&t);MarvelOriginalBeatResetOps d=dreset(&t);
 assert(marvel_original_beatemup_camera_init(ref(&t.f,0),&c,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(t.fields[MBR_WAYPOINTS],ref(&t.f,17))&&t.cache_reads==1&&!strcmp(t.f.trace,"ceQbhtgulfaB2pI"));n++;
 unsigned init_calls=t.f.used;
 for(unsigned i=1;i<=init_calls;++i){T x={.f={.own=true,.failed=i},.cache_hit=true};c=ctor(&x);r=resetops(&x);d=dreset(&x);
    assert(marvel_original_beatemup_camera_init(ref(&x.f,0),&c,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.f.used==i);n++;}
 t=(T){.f={.own=true}};c=ctor(&t);r=resetops(&t);d=dreset(&t);
 assert(marvel_original_beatemup_camera_init(ref(&t.f,0),&c,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!t.fields[MBR_WAYPOINTS].object&&t.cache_reads==1);n++;
 t=(T){.f={.own=true},.editor=true};c=ctor(&t);r=resetops(&t);d=dreset(&t);
 assert(marvel_original_beatemup_camera_init(ref(&t.f,0),&c,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!t.cache_reads&&!strcmp(t.f.trace,"ce2pI"));n++;
 t=(T){.f={.own=true}};r=resetops(&t);d=dreset(&t);MarvelOriginalBeatCameraConstructorOps dc=dctor(&t);
 t.fields[MBR_CAMBLOCKS]=ref(&t.f,18);t.fields[MBR_WAYPOINTS]=ref(&t.f,17);t.fields[MBR_CURRENT_CUTSCENE]=ref(&t.f,19);
 assert(marvel_original_beatemup_camera_uninit(ref(&t.f,0),&dc,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&t.clear_count==1&&eq(t.fields[MBR_CAMBLOCKS],ref(&t.f,18))&&!t.fields[MBR_CURRENT_CUTSCENE].object&&!t.fields[MBR_WAYPOINTS].object);n++;
 unsigned uninit_calls=t.f.used;
 for(unsigned i=1;i<=uninit_calls;++i){T x={.f={.own=true,.failed=i}};r=resetops(&x);d=dreset(&x);dc=dctor(&x);
    x.fields[MBR_CAMBLOCKS]=ref(&x.f,18);x.fields[MBR_WAYPOINTS]=ref(&x.f,17);x.fields[MBR_CURRENT_CUTSCENE]=ref(&x.f,19);
    assert(marvel_original_beatemup_camera_uninit(ref(&x.f,0),&dc,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.f.used==i);n++;}
 t=(T){.f={.own=true}};r=resetops(&t);d=dreset(&t);dc=dctor(&t);
 assert(marvel_original_beatemup_camera_uninit(ref(&t.f,0),&dc,&d,&r)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!t.clear_count);n++;
 printf("PASS %u original shared camera construction and lifecycle cases\n",n);
}
