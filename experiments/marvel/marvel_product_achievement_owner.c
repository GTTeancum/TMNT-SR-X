#include "marvel_product_achievement_owner.h"
#include <stdio.h>
#include <string.h>
#include <SDL_timer.h>
typedef struct Spec {const char*name,*stage;MarvelProductAchievementKind type;int32_t stat,need;bool hidden;} Spec;
#define B(name,h) {#name,0,MARVEL_ACH_BASE,0,0,h}
#define T(name,stage,h) {#name,stage,MARVEL_ACH_STORY,0,0,h}
#define S(name,id,n,h) {#name,0,MARVEL_ACH_STAT,id,n,h}
static const Spec specs[]={
 T(ReadyForBattle,"Prologue",false),T(SavedPhoenix,"Stage06",true),T(SavedVenom,"Stage08",true),
 T(SavedPhylaVell,"Stage10",true),T(StoppedThanos,"Stage11",true),T(SavedSilverSurfer,"Stage12",true),T(StoppedAnnihilus,"Stage15",true),
 S(Collector,6,-1,false),{"UltimateTeam",0,MARVEL_ACH_TEAM,4,56,false},S(MaxedOutHero,3,1,false),
 S(CaptainAmericaDeflect,9,50,false),S(PhylaVellTeleport,10,50,false),S(CosmicGhostRiderGuns,11,50,false),
 B(SilverSurferTackle,false),S(NovaBlast,12,50,false),S(BetaRayBillHammer,13,50,false),S(RocketRaccoonGrenades,14,50,false),S(PhoenixFireDash,15,15,false),
 B(VenomSmashingGround,false),B(SheHulkThrowing,false),S(StormElectricAbsorbed,16,10,false),S(BlackPantherParries,17,50,false),
 B(WolverineHitsCombo,false),S(IronManChargedTrap,18,50,false),B(SpidermanSwingingKick,false),S(TeamAssist,2,50,false),
 {"GalacticChallenger",0,MARVEL_ACH_CHALLENGES,0,0,false},S(HitsCombo,5,200,false),
 {"CompleteCast",0,MARVEL_ACH_CAST,8,15,false},S(CosmicCubes,7,16,true),B(Variant,true),B(MutantUnited,true),
 B(SpecialAttackAssemble,true),B(CompleteStageMulti,false),B(CompleteGameMulti,false)};
#undef B
#undef T
#undef S
static bool fail(MarvelProductAchievementOwner*a){if(a)a->failed=true;return false;}
static bool live(const MarvelProductAchievementOwner*a){return a&&a->prepared&&!a->failed&&a->ops&&a->globals&&a->local&&a->manager&&a->epoch&&
 a->globals->generation==a->epoch&&a->local->epoch==a->epoch&&a->ops->owns_native_manager(a->ops->ctx,a->manager,a->epoch);}
static bool no_steam(const MarvelProductAchievementOwner*a){bool v;return a->ops->read_actual_steam_initialized(a->ops->ctx,&v)&&!v;}
static bool vault(void*u,const MarvelCookedGlobalField*f){size_t*n=u;if(!f->list&&!strcmp(f->name,"CosmicVaultItems")){if(f->kind!=MARVEL_GLOBAL_LIST_COUNT||*n!=SIZE_MAX)return false;*n=f->u.count;}return true;}
static bool collector_requirement(MarvelProductAchievementOwner*a,int32_t*out){size_t n=SIZE_MAX;MarvelCookedGameSettingsOps o={.ctx=&n,.field=vault};MarvelCookedStage01Globals g={0};
 if(marvel_cooked_game_settings_read(a->game,&o,&g,0)!=MARVEL_GAME_SETTINGS_OK||n==SIZE_MAX||n>INT32_MAX)return false;*out=(int32_t)n;return true;}
bool marvel_product_achievement_prepare(MarvelProductAchievementOwner*a,const MarvelProductAchievementOps*o,MarvelProductGlobalServices*g,MarvelProductLocalServices*l,MarvelCookedBytes game,uint64_t manager,uint64_t epoch,uint64_t*serial){
 if(!a||a->prepared||a->failed||!o||!g||!l||!manager||!epoch||!serial||!o->owns_native_manager||!o->read_actual_steam_initialized||!o->read_actual_cpu_count||
    !o->initialize_actual_existing_saves||!o->owns_existing_save_initialization||!o->read_actual_character_dlc||!o->register_local_callback||!o->owns_local_callback||
    !o->owns_native_manager(o->ctx,manager,epoch)||game.data!=g->game.data||game.size!=g->game.size)return false;
 a->ops=o;a->globals=g;a->local=l;a->game=game;a->manager=manager;a->epoch=epoch;a->serial=serial;
 a->lock=SDL_CreateMutex();if(!a->lock)return false;a->can_unlock=true;a->prepared=true;return live(a);
}
static bool add(MarvelProductAchievementOwner*a){
 int32_t vault_count;if(!collector_requirement(a,&vault_count)||!marvel_product_global_services_identity_begin(a->globals))return false;
 bool ok=*a->serial<=UINT64_MAX-MARVEL_ORIGINAL_ACHIEVEMENTS;
 for(size_t i=0;i<MARVEL_ORIGINAL_ACHIEVEMENTS&&ok;i++){
    const Spec*s=specs+i;MarvelProductAchievementRow*r=a->rows+i;
    *r=(MarvelProductAchievementRow){.name=s->name,.stage=s->stage,.kind=s->type,.stat=s->stat,.requirement=s->need<0?vault_count:s->need,.hidden=s->hidden,.id=++*a->serial};
    int t=snprintf(r->title,sizeof r->title,"achvTitle%s",r->name),d=snprintf(r->description,sizeof r->description,"achvDesc%s",r->name);
    if(t<=0||(size_t)t>=sizeof r->title||d<=0||(size_t)d>=sizeof r->description)ok=false;else ++a->count;
 }
 return marvel_product_global_services_identity_end(a->globals)&&ok;
}
static bool cast(MarvelProductAchievementOwner*a,MarvelProductAchievementRow*r){
 /* Original CompleteCast.Init getter can construct the actual source
  * CharacterManager prior to the explicit global CharacterManager.Init. */
 if(!marvel_product_global_services_character_singleton(a->globals))return false;
 const MarvelSourceCharacterCatalog*c=&a->globals->data->catalog;
 if(!c->sealed||c->failed||c->count!=15)return false;
 r->requirement=0;
 for(size_t i=0;i<c->count;i++){const MarvelStage01CharacterInfo*q=c->rows[i];bool unlocked;
    if(!q||!a->ops->read_actual_character_dlc(a->ops->ctx,q,&unlocked))return false;
    /* Exact catalog constructor already omitted Disabled rows. */
    if(unlocked)++r->requirement;}
 return true;
}
static int background(void*u){
 MarvelProductAchievementOwner*a=u;a->thread_id=SDL_ThreadID();unsigned cpu=0;
 if(!live(a)||!a->ops->read_actual_cpu_count(a->ops->ctx,&cpu)||cpu!=1){SDL_AtomicSet(&a->thread_failed,1);return 1;}
 /* Original Threading.SetThreadType(5) single CPU source return. Source
  * derived AchievementManager.Ready requires actual StatsManager.Ready,
  * absent Steam leaves that false; no achievement check/unlock occurs. */
 SDL_AtomicSet(&a->started,1);
 while(!SDL_AtomicGet(&a->stop)){
    SDL_Delay(500);if(SDL_AtomicGet(&a->stop))break;
    if(!live(a)||!no_steam(a)||!a->local->stats_initialized||a->local->stats_ready){SDL_AtomicSet(&a->thread_failed,1);return 1;}
    SDL_AtomicAdd(&a->wait_visits,1);
 }return 0;
}
static bool init(MarvelProductAchievementOwner*a){
 if(!a->added||a->count!=35||!no_steam(a)||!a->local->stats_initialized||a->local->stats_ready||
    !a->ops->initialize_actual_existing_saves(a->ops->ctx,a->rows,a->count,&a->save_count)||
    !a->ops->owns_existing_save_initialization(a->ops->ctx,a->save_count))return false;
 for(size_t i=0;i<a->count;i++){
    MarvelProductAchievementRow*r=a->rows+i;
    if(r->kind==MARVEL_ACH_CAST&&!cast(a,r))return false;
    /* All other reached source AchievementInfo.Init / explicit Challenges
     * override are literal no-op against this actual initialized object. */
    r->initialized=true;++a->initialized;
 }
 a->thread=SDL_CreateThread(background,"Achievement Thread",a);if(!a->thread)return false;
 for(unsigned i=0;i<2;i++)if(!a->ops->register_local_callback(a->ops->ctx,a->manager,i,&a->callbacks[i])||
    !a->callbacks[i]||!a->ops->owns_local_callback(a->ops->ctx,a->manager,i,a->callbacks[i]))return false;
 a->ready=true;return true;
}
static int step_index(MarvelSourceGlobalBootStep s){return s==MARVEL_GLOBAL_VALIDATE_ACHIEVEMENTS?0:s==MARVEL_GLOBAL_ADD_ACHIEVEMENT_ROWS?1:s==MARVEL_GLOBAL_ACHIEVEMENTS_INIT?2:-1;}
bool marvel_product_achievement_visit(void*u,MarvelSourceGlobalBootStep s,uint64_t*out){
 MarvelProductAchievementOwner*a=u;int i=step_index(s);
 if(!live(a)||!out||i<0||a->receipt[i]||!marvel_product_global_services_step_current(a->globals,s))return fail(a);
 if(i==0)a->validated=true; /* actual source literal ValidateAchievements ret */
 else if(i==1){if(!a->validated||!add(a))return fail(a);a->added=true;}
 else if(!init(a))return fail(a);
 *out=a->receipt[i]=a->manager;return true;
}
bool marvel_product_achievement_owns(void*u,MarvelSourceGlobalBootStep s,uint64_t id){
 MarvelProductAchievementOwner*a=u;int i=step_index(s);
 if(!live(a)||i<0||!id||id!=a->receipt[i]||id!=a->manager)return false;
 if(i==0)return a->validated;if(i==1)return a->added&&a->count==35;
 return a->ready&&a->initialized==35&&a->thread&&!SDL_AtomicGet(&a->thread_failed)&&no_steam(a)&&!a->local->stats_ready&&
    a->ops->owns_existing_save_initialization(a->ops->ctx,a->save_count)&&a->ops->owns_local_callback(a->ops->ctx,a->manager,0,a->callbacks[0])&&
    a->ops->owns_local_callback(a->ops->ctx,a->manager,1,a->callbacks[1]);
}
bool marvel_product_achievement_shutdown(MarvelProductAchievementOwner*a){
 if(!a||!a->thread)return false;SDL_AtomicSet(&a->stop,1);int status=0;SDL_WaitThread(a->thread,&status);a->thread=0;return !status;
}
