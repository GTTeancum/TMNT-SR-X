/* Host-only real logical native source event instance construction +
 * actual native scalar endpoint fixture. No actual original boot worker,
 * legal input, guest playback or unimplemented graph playback claim. */
#include "marvel_original_frontend_audio_owner.h"
#define main prior_frontend_fixture
#include "verify_marvel_original_frontend_audio_owner.c"
#undef main
#include "marvel_original_audio_init_owner.h"
typedef struct {
    Host base;
    uint8_t identity[32],description[32];
    MarvelOriginalAudioInitOwner *owner;
    MarvelOriginalAudioCatalog *catalog;
    MarvelOriginalAudioScalarMix *mix;
    MarvelOriginalLayerCatalog *layers;
    MarvelOriginalVoiceCurves *curves;
    MarvelOriginalFrontendAudioOps frontend_ops;
    MarvelCookedBytes engine;
    size_t writes,volume_visits,song_writes,music_global_writes;
    bool early_music;
} InitFixture;
static bool idauth(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){return c&&c->accepted&&hashed(b,((InitFixture*)u)->identity);}
static bool dpauth(void*u,const MarvelOriginalAudioIdentityOrder*i,MarvelCookedBytes b){return i&&i->accepted&&hashed(b,((InitFixture*)u)->description);}
static bool actual_manager(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t g,MarvelCookedBytes e)
{InitFixture*f=u;return f->owner==o&&g==1&&f->engine.data==e.data&&f->engine.size==e.size;}
static bool actual_init(void*u,const MarvelOriginalAudioInitOwner*o){return ((InitFixture*)u)->owner==o;}
static bool actual_endpoint(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalFrontendAudio*a)
{InitFixture*f=u;return f->owner==o&&a==o->frontend&&a->prepared&&a->backend&&logical_live;}
static bool actual_prepare(void*u,MarvelOriginalAudioInitOwner*o,MarvelOriginalFrontendAudio*a)
{InitFixture*f=u;return f->owner==o&&marvel_original_frontend_audio_prepare(a,f->catalog,f->mix,f->layers,f->curves,f->base.menu,&f->frontend_ops);}
static bool global(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceParameter*p,float v,bool initial)
{
    InitFixture*f=u;if(f->owner!=o||!initial||f->writes>=3)return false;
    if(marvel_cooked_string_equals(p->name,"Vol_MUS")){
        if(!f->early_music||f->writes!=1||f->music_global_writes||v!=o->volumes.music)return false;
        ++f->music_global_writes;return true;
    }
    const char*names[]={"Vol_Master","Vol_SFX","Vol_VO"};float values[]={1,o->volumes.sfx,o->volumes.vo};
    bool ok=marvel_cooked_string_equals(p->name,names[f->writes])&&v==values[f->writes];if(ok)f->writes++;return ok;
}
static bool load_settings(void*u,const MarvelOriginalAudioInitOwner*owner,MarvelCookedBytes settings){
    InitFixture*f=u;
    if(f->owner!=owner||!settings.data||!settings.size)return false;
    if(!f->early_music)return true;
    /* Explicit HOST fixture simulates the source menu occurrence between
     * actual source category append and original final Init volume visits.
     * It starts actual scalar PCM from the user-owned source file, not an
     * assertion that authentic product Logo/Video/Main occurred. */
    bool initialized=true,active=false;int32_t music_index=-1;
    MarvelCookedBytes music={0};bool is_music=false;
    return marvel_original_audio_init_read_manager(f->owner,&initialized,&active)&&!initialized&&active&&
        marvel_original_frontend_audio_setting_source(f->base.menu,"PressAnyButtonMusic",&is_music,&music)&&is_music&&
        marvel_original_audio_init_find_current_music(f->owner,music,&music_index)&&music_index>=0&&
        marvel_original_frontend_audio_menu_music(owner->frontend,"PressAnyButtonMusic");
}
static bool initial_music_volume(void*u,const MarvelOriginalAudioInitOwner*owner){
    InitFixture*f=u;
    if(f->owner!=owner||f->writes!=1||f->volume_visits||!owner->initialized||!owner->initializing)return false;
    ++f->volume_visits;
    MarvelOriginalScopedMusic*m=owner->frontend->current_music;
    if(!f->early_music)return m==NULL;
    if(!m||!m->active||!marvel_original_audio_init_write_music_volume(f->owner,owner->volumes.music,true)||!marvel_original_scoped_music_update_volume(m))return false;
    ++f->song_writes;
    MarvelOriginalScopedMusicRecord q;
    return marvel_original_scoped_music_query(m,&q)&&q.actual_native_playing&&q.scalar_only;
}
static bool state(void*u,const MarvelOriginalAudioInitOwner*o,const MarvelOriginalAudioSourceInstance*x,uint32_t*out)
{(void)u;(void)o;(void)x;(void)out;return false; /* no actual source play in fixture */}
static bool context_visit(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t visit)
{return ((InitFixture*)u)->owner==o&&visit>=1&&visit<=3;}
int main(int argc,char**argv)
{
    assert(argc==17||argc==18);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mly=load(argv[5]),mcv=load(argv[6]);
    InitFixture f={.base={.menu=load(argv[7]),.active=true},.engine=load(argv[8])};for(size_t i=0;i<4;i++)digest(argv[9+i],f.base.h[i]);
    MarvelCookedBytes maio=load(argv[13]),madp=load(argv[14]);digest(argv[15],f.identity);digest(argv[16],f.description);
    static uint32_t offsets[65536];static MarvelOriginalAudioCatalog c;static MarvelOriginalAudioScalarMix m;static MarvelOriginalLayerCatalog l;static MarvelOriginalVoiceCurves curves;
    static MarvelOriginalAudioIdentityOrder identity_order;static MarvelOriginalAudioDescriptionSource descriptions;
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&f.base)&&marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&f.base)&&
       marvel_original_layer_catalog_admit(&l,&c,mly,layer,&f.base)&&marvel_original_voice_curves_admit(&curves,&c,mcv,voice_authority,&f.base)&&
       marvel_original_audio_identity_order_admit(&identity_order,&c,maio,&f,idauth)&&marvel_original_audio_description_source_admit(&descriptions,&identity_order,madp,&f,dpauth));
    static MarvelOriginalFrontendAudio frontend;static MarvelOriginalAudioInitOwner owner;static MarvelOriginalAudioSourceInstance instances[2790];
    f.early_music=argc==18;f.owner=&owner;f.catalog=&c;f.mix=&m;f.layers=&l;f.curves=&curves;
    f.frontend_ops=(MarvelOriginalFrontendAudioOps){.ctx=&f.base,.owns_audio_session=owns,.owns_menu_source=menu_source,.owns_native_endpoint=owns,.read_actual_source_volumes=volumes,
       .reached_menu_request=menu,.reached_cinematic_request=cinematic,.before_source_sound=before,.after_source_sound=after,.qualify_music_replacement=replacement,
       .before_source_music=music_before,.after_source_music=music_after};
    MarvelOriginalAudioInitOps ops={.ctx=&f,.owns_actual_source_manager=actual_manager,.owns_actual_init_visit=actual_init,.prepare_actual_endpoint=actual_prepare,
       .owns_actual_endpoint=actual_endpoint,.load_actual_sound_settings=load_settings,.owns_actual_global_write=global,.update_actual_initial_music_volume=initial_music_volume,.read_actual_playback_state=state};
    assert(marvel_original_audio_init_prepare(&owner,&descriptions,&frontend,f.engine,instances,2790,&ops));
    int32_t logo=-2,music_index=-2,known_handle=-2;bool initialized=true,active=false,source_music=false;
    MarvelCookedBytes menu_music={0};
    assert(marvel_original_frontend_audio_setting_source(f.base.menu,"PressAnyButtonMusic",&source_music,&menu_music)&&
        source_music&&marvel_cooked_string_equals(menu_music,"MUS/Menus/MainMenu")&&
        marvel_original_scoped_music_resolve_name(&c,menu_music,&known_handle)&&known_handle>0&&
        marvel_original_audio_init_find_current_music(&owner,menu_music,&music_index)&&music_index==-1);
    MarvelOriginalAudioContextSoundProperties sound={.audio=&owner,.ctx=&f,.owns_actual_visit=context_visit};
    assert(marvel_original_audio_context_sound_properties_tick(&sound,1)&&!sound.initialized_sound_properties&&!sound.inspected&&!sound.writes);
    assert(marvel_original_audio_init_read_manager(&owner,&initialized,&active)&&!initialized&&active&&
       marvel_original_audio_init_find_current_sfx(&owner,"LogoScreen/DotemuLogoSFX",&logo)&&logo==-1&&
       !marvel_original_audio_init_prefix_endpoint(&owner));
    assert(marvel_original_audio_init_worker(&owner)&&
       marvel_original_audio_init_owns(&owner)&&marvel_original_audio_init_worker(&owner));
    assert(marvel_original_audio_init_read_manager(&owner,&initialized,&active)&&initialized&&active&&
       marvel_original_audio_init_find_current_sfx(&owner,"LogoScreen/DotemuLogoSFX",&logo)&&logo==2&&
       marvel_original_audio_init_prefix_endpoint(&owner));
    assert(marvel_original_audio_context_sound_properties_tick(&sound,2)&&sound.initialized_sound_properties&&sound.inspected==2746&&!sound.writes&&
       marvel_original_audio_context_sound_properties_tick(&sound,3)&&sound.inspected==2746&&!sound.writes);
    assert(marvel_original_audio_init_write_game_active(&owner,false)&&
       marvel_original_audio_init_read_manager(&owner,&initialized,&active)&&initialized&&!active&&
       marvel_original_audio_init_write_game_active(&owner,true));
    const MarvelOriginalAudioSourceInstance*x;bool playing=true;
    assert(marvel_original_audio_init_find_current_music(&owner,menu_music,&music_index)&&music_index>=0&&
        marvel_original_audio_init_current_music(&owner,music_index,&x)&&x->native_handle==known_handle&&x->is_music&&
        marvel_cooked_string_equals(x->source_name,"MUS/Menus/MainMenu")&&!x->physical_requested);
    MarvelCookedBytes short_name={(const uint8_t*)"Menus/MainMenu",strlen("Menus/MainMenu")};
    int32_t short_index=-1;
    assert(marvel_original_audio_init_find_current_music(&owner,short_name,&short_index)&&short_index==music_index);
    MarvelCookedBytes missing={(const uint8_t*)"NoSuchOriginalMusic",strlen("NoSuchOriginalMusic")};
    assert(marvel_original_audio_init_find_current_music(&owner,missing,&short_index)&&short_index==-1);
    assert(marvel_original_audio_init_sfx(&owner,2,&x)&&x->ordinal==2&&x->duration==0&&!x->is_loop&&x->callback_mask==2080&&
       marvel_original_audio_init_is_playing(&owner,2,&playing)&&!playing);
    assert(marvel_original_audio_init_sfx(&owner,2301,&x)&&x->ordinal==2344&&x->is_loop&&!x->physical_requested&&
       marvel_original_audio_init_is_playing(&owner,2301,&playing)&&!playing);
    assert(owner.created==2790&&owner.settings_rows==2709&&owner.callbacks==2746&&f.writes==3&&f.volume_visits==1&&f.song_writes==(size_t)f.early_music&&owner.music_volume_writes==(size_t)f.early_music&&f.music_global_writes==(size_t)f.early_music);
    printf("Actual original MainMenu source current music prefix before Init absent, after Init exact category identity %d, opaque physical plan %d. ",music_index,known_handle);
    printf("Actual source logical native audio Init fixture %zu event instances, %zu source SoundSettings writes over %zu rows, %zu nonmusic callbacks, %zu global writes, actual endpoint initialized; source initial music volume visits=%zu current song writes=%zu (HOST fixture; no product occurrence).\n",owner.created,owner.settings_writes,owner.settings_rows,owner.callbacks,f.writes,f.volume_visits,f.song_writes);
    assert(marvel_original_frontend_audio_retire(&frontend));return 0;
}
