#include "marvel_original_beatemup_camera_reset.h"
#define main verify_prior_reset
#include "../round186-shared-original-camera-reset-lifecycle/verify-original-camera-reset-lifecycle.c"
#undef main
typedef struct Test {
    F base;
    Ref fields[5];
    bool has_cut,cut_active,takeover,moves,seq,block,sort_cached,forced,waypoint;
    unsigned type,active_reads,cache_reads,iter,dispose_count,setup_count,sort_count,initial_count,dest_count,cut_reads,final_count,force_reads;
    MarvelOriginalSceneTypeCacheOps cache;
} Test;
static bool gref(void *v,Ref c,MarvelOriginalBeatResetField k,Ref *out){Test*t=v;assert(owns(v,c));if(k==MBR_CURRENT_CUTSCENE)t->cut_reads++;*out=t->fields[k];return ev(v,(char)('a'+k));}
static bool sref(void*v,Ref c,MarvelOriginalBeatResetField k,Ref r){Test*t=v;assert(owns(v,c));if(!ev(v,(char)('A'+k)))return false;t->fields[k]=r;if(k==MBR_CAMERA_BLOCK)t->final_count++;return true;}
static bool cut_obj(void*v,Ref c,Ref*out){Test*t=v;assert(eq(c,ref(&t->base,13)));*out=ref(&t->base,14);return ev(v,'o');}
static bool active(void*v,Ref r,bool*out){Test*t=v;assert(eq(r,ref(&t->base,14)));*out=t->cut_active;return ev(v,'x');}
static bool wave_active(void*v,Ref r,bool*out){assert(eq(r,ref(v,5)));*out=true;return ev(v,'X');}
static bool takeover(void*v,Ref r,bool*out){Test*t=v;assert(eq(r,ref(&t->base,13)));*out=t->takeover;return ev(v,'q');}
static bool moves(void*v,Ref r,bool*out){Test*t=v;assert(eq(r,ref(&t->base,13)));*out=t->moves;return ev(v,'w');}
static bool initial(void*v,Ref c,V3*out){assert(owns(v,c));*out=(V3){1,2,3};return ev(v,'i');}
static bool setpos(void*v,Ref c,V3 p){Test*t=v;assert(owns(v,c));assert(p.x==(t->has_cut&&t->cut_active&&t->takeover&&t->moves?7:1));return ev(v,'P');}
FL(path,'r',0.0f)
FL(line,'l',-1.0f)
static bool segment(void*v,Ref c,int32_t n){assert(owns(v,c)&&n==0);return ev(v,'s');}
static bool prev(void*v,Ref c,V2 p){assert(owns(v,c)&&!p.x&&!p.y);return ev(v,'p');}
static bool scene(void*v,Ref*out){Test*t=v;t->active_reads++;*out=ref(v,6);return ev(v,'S');}
static bool cache_owns(void*v,const MarvelOriginalSceneCacheRef*r){return ((F*)v)->own&&eq(r->scene,ref(v,6))&&eq(r->dictionary,ref(v,7));}
static bool type_handle(void*v,Ref h,Ref*out){assert(eq(h,ref(v,8)));*out=ref(v,9);return true;}
static bool contains(void*v,Ref d,Ref type,bool*out){assert(eq(d,ref(v,7))&&eq(type,ref(v,9)));*out=true;return true;}
static bool getcache(void*v,Ref d,Ref type,Ref*out){assert(eq(d,ref(v,7))&&eq(type,ref(v,9)));*out=ref(v,10);return true;}
static bool updated(void*v,Ref cache,bool*out){assert(eq(cache,ref(v,10)));*out=true;return true;}
static bool cacheobjects(void*v,Ref cache,Ref*out){Test*t=v;assert(eq(cache,ref(v,10)));*out=ref(v,11+t->type);t->cache_reads++;return true;}
static bool bindcache(void*v,Ref r,MarvelOriginalBeatResetType kind,MarvelOriginalSceneCacheRef*out,Ref*h,const MarvelOriginalSceneTypeCacheOps**opsout){Test*t=v;assert(eq(r,ref(v,6)));t->type=(unsigned)kind;*out=(MarvelOriginalSceneCacheRef){r,ref(v,7)};*h=ref(v,8);*opsout=&t->cache;return ev(v,'k');}
static bool first(void*v,Ref list,Ref*out){Test*t=v;*out=(Ref){0};if(eq(list,ref(v,11))&&t->waypoint)*out=ref(v,1);if(eq(list,ref(v,12))&&t->seq)*out=ref(v,15);if(eq(list,ref(v,16))&&t->seq)*out=ref(v,17);return ev(v,'f');}
static bool cast(void*v,Ref in,MarvelOriginalBeatResetType k,Ref*out){(void)k;*out=in;return ev(v,'c');}
static bool newblocks(void*v,Ref*out){*out=ref(v,18);return ev(v,'n');}
static bool discarded(void*v,Ref*out){*out=ref(v,19);return ev(v,'d');}
static bool enumer(void*v,Ref list,Ref*out){Test*t=v;assert(eq(list,ref(v,13)));t->iter=0;*out=ref(v,4);return ev(v,'e');}
static bool next(void*v,Ref en,bool*out){Test*t=v;assert(eq(en,ref(v,4)));*out=t->block&&t->iter++==0;return ev(v,'m');}
static bool cur(void*v,Ref en,Ref*out){assert(eq(en,ref(v,4)));*out=ref(v,17);return ev(v,'u');}
static bool end(void*v,Ref en){Test*t=v;assert(eq(en,ref(v,4)));t->dispose_count++;return ev(v,'D');}
static bool add(void*v,Ref list,Ref block){assert(eq(list,ref(v,18))&&eq(block,ref(v,17)));return ev(v,'+');}
static bool trigger(void*v,Ref r,int32_t*out){assert(eq(r,ref(v,17)));*out=2;return ev(v,'t');}
static bool waves(void*v,Ref r,Ref*out){assert(eq(r,ref(v,17)));*out=ref(v,3);return ev(v,'W');}
static bool cnt(void*v,Ref r,int32_t*out){assert(eq(r,ref(v,3)));*out=1;return ev(v,'N');}
static bool itm(void*v,Ref r,int32_t n,Ref*out){assert(eq(r,ref(v,3))&&!n);*out=ref(v,5);return ev(v,'j');}
static bool setup(void*v,Ref c,Ref r){Test*t=v;assert(owns(v,c)&&eq(r,ref(v,17)));t->setup_count++;return ev(v,'J');}
static bool sd(void*v,Ref*out){Test*t=v;*out=t->sort_cached?ref(v,2):(Ref){0};return ev(v,'g');}
static bool nd(void*v,Ref*out){*out=ref(v,2);return ev(v,'G');}
static bool stdlg(void*v,Ref r){assert(eq(r,ref(v,2)));return ev(v,'h');}
static bool sort(void*v,Ref list,Ref r){Test*t=v;assert(eq(list,ref(v,18))&&eq(r,ref(v,2)));t->sort_count++;return ev(v,'H');}
static bool sb(void*v,Ref seq,Ref*out){assert(eq(seq,ref(v,15)));*out=ref(v,16);return ev(v,'b');}
static bool gp2(void*v,Ref r,V2*out){assert(eq(r,ref(v,17)));*out=(V2){3,4};return ev(v,'v');}
static bool sp2(void*v,Ref c,V2 p){assert(owns(v,c)&&p.x==3&&p.y==4);return ev(v,'V');}
static bool si(void*v,Ref c,V3 p){Test*t=v;assert(owns(v,c)&&p.x==7);t->initial_count++;return ev(v,'I');}
static bool dest(void*v,Ref c,V3 p){Test*t=v;assert(owns(v,c)&&p.x==7);t->dest_count++;return ev(v,'Z');}
static bool forced(void*v,V3*out){Test*t=v;t->force_reads++;*out=t->forced?(V3){5,0,0}:(V3){0};return ev(v,'F');}
static bool neq(void*v,V3 x,V3 y,bool*out){*out=x.x!=y.x||x.y!=y.y||x.z!=y.z;return ev(v,'!');}
static bool gscene(void*v,Ref c,Ref*out){assert(owns(v,c));*out=ref(v,6);return ev(v,'O');}
static bool sid(void*v,Ref r,int32_t*out){assert(eq(r,ref(v,6)));*out=0;return ev(v,'K');}
static MarvelOriginalBeatResetOps derived(Test*t){
 t->cache=(MarvelOriginalSceneTypeCacheOps){.ctx=t,.owns=cache_owns,.type_from_handle=type_handle,.contains_type=contains,.get_cache=getcache,.get_updated=updated,.get_cache_objects=cacheobjects};
 t->fields[MBR_CURRENT_CUTSCENE]=t->has_cut?ref(&t->base,13):(Ref){0};
 t->fields[MBR_CAMERA_BLOCK]=ref(&t->base,17);
 return (MarvelOriginalBeatResetOps){.ctx=t,.owns=owns,.get_ref=gref,.set_ref=sref,.cutscene_game_object=cut_obj,.game_object_start_active=active,.wave_info_start_active=wave_active,.takeover=takeover,.moves_on_start=moves,.get_initial_position=initial,.get_position=position,.set_position=setpos,.set_path_ratio=path,.set_line_ratio=line,.set_line_segment=segment,.vector2_zero=z2,.set_previous_path=prev,.get_active_scene=scene,.bind_scene_cache=bindcache,.first_or_default=first,.cast_instance=cast,.new_camblock_list=newblocks,.new_discarded_list=discarded,.enumerate=enumer,.move_next=next,.current=cur,.dispose=end,.add_block=add,.trigger_point=trigger,.get_waves=waves,.count=cnt,.item=itm,.setup_starting_cutscene=setup,.get_sort_delegate=sd,.new_sort_delegate=nd,.set_sort_delegate=stdlg,.sort_blocks=sort,.sequencer_blocks=sb,.get_position2d=gp2,.base_set_position2d=sp2,.set_initial_position=si,.set_dest_position=dest,.forced_spawn_position=forced,.vector3_zero=z3,.vector3_inequality=neq,.get_scene=gscene,.get_scene_id=sid};
}
static unsigned test(Test seed){
 Test t=seed;MarvelOriginalBeatResetOps d=derived(&t);MarvelOriginalCameraResetOps b=ops(&t.base);
 assert(marvel_original_beatemup_camera_reset(ref(&t.base,0),&d,&b,NULL)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 assert(t.active_reads==3&&t.cache_reads==3&&t.dispose_count==1&&t.setup_count==(unsigned)t.block&&t.sort_count==1&&t.initial_count==(unsigned)t.seq&&t.dest_count==(unsigned)t.seq&&t.final_count==1&&!t.fields[MBR_CAMERA_BLOCK].object&&t.force_reads==1);
 assert(t.base.stores==3&&t.base.updates==1);
 unsigned passes=1;
 for(unsigned i=1;i<=t.base.used;i++){
    Test f=seed;f.base.failed=i;d=derived(&f);b=ops(&f.base);
    MarvelOriginalRepresentativeResult r=marvel_original_beatemup_camera_reset(ref(&f.base,0),&d,&b,NULL);
    assert(r==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);
    assert(!f.final_count);
    passes++;
 }
 return passes;
}
int main(void){
 unsigned n=test((Test){.base={.own=true}});
 n+=test((Test){.base={.own=true},.has_cut=true,.cut_active=false,.seq=true,.block=true,.forced=true});
 n+=test((Test){.base={.own=true},.has_cut=true,.cut_active=true,.takeover=true,.moves=true,.seq=true,.block=true,.sort_cached=true});
 Test t={.base={.own=true},.waypoint=true};
 MarvelOriginalBeatResetOps d=derived(&t);MarvelOriginalCameraResetOps b=ops(&t.base);
 assert(marvel_original_beatemup_camera_reset(ref(&t.base,0),&d,&b,NULL)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);
 assert(t.sort_count==1&&t.final_count==0&&t.force_reads==0&&t.active_reads==3);n++;
 t=(Test){.base={.own=true}};d=derived(&t);b=ops(&t.base);b.ctx=NULL;
 assert(marvel_original_beatemup_camera_reset(ref(&t.base,0),&d,&b,NULL)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!t.base.used);n++;
 printf("PASS %u derived reset lifecycle abstract cases\n",n);
}
