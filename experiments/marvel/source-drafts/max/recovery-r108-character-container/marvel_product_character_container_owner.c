#include "marvel_product_character_container_owner.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelProductCharacterContainerOwner*r){if(r)r->failed=true;return false;}
static MarvelProductGlobalServices*globals(const MarvelProductCharacterContainerOwner*r){return r->init->frontend->menu.globals;}
static bool live(const MarvelProductCharacterContainerOwner*r)
{return r&&r->prepared&&!r->failed&&r->init&&r->ops&&r->ops->owns_actual_owner(r->ops->ctx,r);}
static bool building(const MarvelProductCharacterContainerOwner*r)
{return live(r)&&!r->constructed&&marvel_product_character_init_owns_occurrence(r->init,MARVEL_CHARACTER_INIT_CONTAINER);}
bool marvel_product_character_container_owns_phase(const MarvelProductCharacterContainerOwner*r,MarvelCharacterContainerPhase p)
{return building(r)&&p&&r->phase==p;}
static bool next(MarvelProductCharacterContainerOwner*r,uint64_t*out)
{
 MarvelProductGlobalServices*g=globals(r);
 if(!out||*out||!g||!g->serial||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
bool marvel_product_character_container_prepare(MarvelProductCharacterContainerOwner*r,MarvelProductCharacterInitOwner*i,const MarvelProductCharacterContainerOps*h)
{
 if(!r||r->prepared||!i||!h||!h->ctx||!h->owns_actual_owner||!h->construct_actual_panel||!h->owns_actual_panel_ctor||
    !h->set_actual_panel_delegate||!h->init_actual_panel||!h->owns_actual_panel_init||!h->read_actual_zone||
    !h->owns_actual_persisted_host||!h->read_actual_cheat52||!h->new_actual_grid_object||!h->set_actual_grid_name||
    !h->set_actual_grid_path||!h->read_actual_grid_position||!h->set_actual_grid_position||!h->init_actual_grid_control||!h->set_actual_grid_animation||
    !h->append_actual_grid_child||!h->set_actual_grid_visible||!h->set_actual_item_disabled||!h->set_actual_item_tag||
    !h->append_actual_panel_item||!h->read_actual_panel_items_count||!h->owns_actual_grid_row)return false;
 *r=(MarvelProductCharacterContainerOwner){.ops=h,.init=i,.prepared=true};return live(r)||fail(r);
}
#define STEP(n,call) do{r->phase=MARVEL_CHARACTER_CONTAINER_##n;bool source_ok=(call);r->phase=0;if(!source_ok)return false;}while(0)
static bool characters(MarvelProductCharacterContainerOwner*r,MarvelCharacterContainerPhase p,size_t*out)
{
 MarvelProductGlobalServices*g=globals(r);r->phase=p;
 bool ok=marvel_product_global_services_character_singleton(g);r->phase=0;
 if(!ok||!g->data||g->data->character_count!=15||!marvel_stage01_product_global_owns_catalog(g->data,&g->data->catalog))return false;
 if(out)*out=g->data->character_count;return true;
}
static bool game(MarvelProductCharacterContainerOwner*r,MarvelCharacterContainerPhase p,MarvelProductSourceSingletons**out)
{
 MarvelProductSourceSingletons*s=globals(r)->source_singletons;uint64_t id=0;r->phase=p;
 bool ok=s&&marvel_product_source_game_info_get(s,&id)&&id==s->game_info;r->phase=0;
 if(ok)*out=s;return ok;
}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool comparable(MarvelCookedBytes a,MarvelCookedBytes b)
{
 if(a.size!=b.size||!a.data||!b.data)return false;
 for(size_t i=0;i<a.size;i++){unsigned x=a.data[i],y=b.data[i];if(x>=128||y>=128)return false;
    if(x>='A'&&x<='Z')x+='a'-'A';if(y>='A'&&y<='Z')y+='a'-'A';if(x!=y)return false;}
 return true;
}
static MarvelCookedBytes str(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool host(MarvelProductCharacterContainerOwner*r)
{
 MarvelProductGlobalServices*g=globals(r);const MarvelProductMissionCharacterReceipt*c=r->init->receipt;
 STEP(HOST,marvel_product_global_services_player_singleton(g));
 if(c->manager!=&g->data->players||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 const MarvelSourcePlayer*p=NULL;
 for(size_t i=0;i<c->manager->count;i++)if(c->manager->rows[i].local){p=c->manager->rows+i;break;}
 bool ok=p&&p==c->player&&marvel_product_native_title_input_owns_process_row(c->title,c->manager,p);
 if(SDL_UnlockMutex(c->manager->source_player_lock))ok=false;if(!ok)return false;
 r->host=p;r->profile=marvel_product_player_saves_find(g->data->player_saves,p->save);
 STEP(HOST_SAVE,r->profile&&r->profile==&g->data->save&&r->ops->owns_actual_persisted_host(r->ops->ctx,r,p,r->profile));
 return true;
}
static bool recommendation(MarvelProductCharacterContainerOwner*r)
{
 MarvelProductSourceSingletons*s=NULL;MarvelProductGlobalServices*g=globals(r);
 if(!game(r,MARVEL_CHARACTER_CONTAINER_STAGE,&s)||g->data->current_stage!=r->init->receipt->stage)return false;
 r->stage=g->data->current_stage;
 if(!r->stage||!game(r,MARVEL_CHARACTER_CONTAINER_MODE,&s)||s->game_mode!=0)return false;
 MarvelCookedBytes x=r->stage->occurrence.row.recommended_hero_internal_names;
 if(!x.data||!next(r,&r->recommendation_array))return false;
 /* Original String.Split(',') keeps empty entries and exact case. */
 size_t start=0;
 for(size_t i=0;i<=x.size;i++)if(i==x.size||x.data[i]==','){
    if(r->recommendation_count>=32)return false;
    r->recommendations[r->recommendation_count++]=(MarvelCookedBytes){x.data+start,i-start};start=i+1;
 }
 return true;
}
static bool is_locked(MarvelProductCharacterContainerOwner*r,const MarvelStage01CharacterInfo*c,bool*out)
{
 const MarvelProductCharacterContainerOps*h=r->ops;bool cheat=false;
 STEP(CHEAT52,h->read_actual_cheat52(h->ctx,r,&cheat));
 if(cheat){*out=false;return true;}
 const MarvelCookedRoleField*d=marvel_stage01_character_info_field(c,"DLCRequirement");
 /* All 15 actual source DLCRequirement strings empty. Nonempty actual
    branch requires source DLC.IsUnlocked, not fabricated availability. */
 if(!d||d->kind!=MARVEL_ROLE_STRING||d->width!=1||d->value.text[0].size)return false;
 if(!characters(r,MARVEL_CHARACTER_CONTAINER_LOCK_CHARACTER_GETTER,NULL))return false;
 MarvelProductGlobalServices*g=globals(r);size_t i=0;
 /* Original #1105 InvariantCultureIgnoreCase (3). Canonical retained
    unique actual source row names are exact ASCII; same-row match. */
 for(;i<g->data->catalog.count;i++)if(comparable(c->internal_name,g->data->catalog.rows[i]->internal_name))break;
 if(i>=g->data->catalog.count||g->data->catalog.rows[i]!=c)return false;
 const MarvelProductParisRuntimeOwner*p=r->init->receipt->runtime;
 MarvelProductInitialSaveOwner*w=p&&p->save?p->save->system:NULL;
 if(!w||!w->lock||SDL_LockMutex(w->lock))return false;
 const MarvelSourceSaveGame*s=&r->profile->save;
 bool ok=w->player_rows[0]==s&&s->id==r->host->save&&s->owner==r->host->id&&s->accepted_eula&&s->loaded&&
    i<s->hero_count&&s->heroes[i].character==c->character_info;
 if(ok)*out=s->heroes[i].lock_state==0;
 return SDL_UnlockMutex(w->lock)==0&&ok;
}
static bool unique(const MarvelProductCharacterContainerOwner*r,const void*v)
{
 if(!v||v==r||v==r->zone)return false;
 for(unsigned i=0;i<r->panel_count;i++)if(v==r->panel[i])return false;
 for(size_t i=0;i<=r->grid_count&&i<15;i++){const MarvelProductCharacterGridRow*q=r->rows+i;if(v==q->bg||v==q->hero||v==q->lock||v==q->item)return false;}
 return true;
}
static bool make(MarvelProductCharacterContainerOwner*r,MarvelCharacterContainerPhase p,const void**out)
{
 r->phase=p;const void*v=NULL;bool ok=r->ops->new_actual_grid_object(r->ops->ctx,r,&v)&&unique(r,v);r->phase=0;
 if(ok)*out=v;return ok;
}
static bool grid(MarvelProductCharacterContainerOwner*r,const MarvelStage01CharacterInfo*c,const float pos[2])
{
 const MarvelProductCharacterContainerOps*h=r->ops;
 if(r->grid_count>=15||r->pending||!c||!c->internal_name.size)return false;
 MarvelProductCharacterGridRow*q=r->rows+r->grid_count;
 q->character=c;q->pos[0]=pos[0];q->pos[1]=pos[1];r->pending=q;
 for(size_t i=0;i<r->recommendation_count;i++)if(eq(c->internal_name,r->recommendations[i]))q->recommended=true;
 static const char path[]="Animations\\Menu\\CharacterSelect\\HeroGrid\\HeroGrid";
 if(!make(r,MARVEL_CHARACTER_CONTAINER_BG_NEW,&q->bg))return false;
 STEP(BG_NAME,h->set_actual_grid_name(h->ctx,r,q->bg,str("BG")));
 STEP(BG_PATH,h->set_actual_grid_path(h->ctx,r,q->bg,path));
 STEP(BG_POSITION,h->set_actual_grid_position(h->ctx,r,q->bg,pos));
 STEP(BG_INIT,h->init_actual_grid_control(h->ctx,r,q->bg));
 STEP(BG_ANIM,h->set_actual_grid_animation(h->ctx,r,q->bg,str(q->recommended?"RecommendedShadow":"DropShadow")));
 if(!make(r,MARVEL_CHARACTER_CONTAINER_HERO_NEW,&q->hero))return false;
 STEP(HERO_NAME,h->set_actual_grid_name(h->ctx,r,q->hero,c->internal_name));
 STEP(HERO_PATH,h->set_actual_grid_path(h->ctx,r,q->hero,path));
 STEP(HERO_PLAY,h->set_actual_grid_animation(h->ctx,r,q->hero,c->internal_name));
 STEP(HERO_POSITION,h->set_actual_grid_position(h->ctx,r,q->hero,pos));
 STEP(BG_APPEND,h->append_actual_grid_child(h->ctx,r,r->zone,q->bg,-1));
 STEP(HERO_APPEND,h->append_actual_grid_child(h->ctx,r,q->bg,q->hero,-1));
 if(!is_locked(r,c,&q->locked))return false;
 if(q->locked){
    STEP(HERO_LOCK_ANIM,h->set_actual_grid_animation(h->ctx,r,q->hero,str("Locked")));
    if(!make(r,MARVEL_CHARACTER_CONTAINER_LOCK_NEW,&q->lock))return false;
    STEP(LOCK_NAME,h->set_actual_grid_name(h->ctx,r,q->lock,str("Locked")));
    STEP(LOCK_PATH,h->set_actual_grid_path(h->ctx,r,q->lock,"Menu\\Icons\\Locked"));
    float lp[2];
    STEP(LOCK_POSITION,h->read_actual_grid_position(h->ctx,r,q->hero,lp)&&isfinite(lp[0])&&isfinite(lp[1])&&
       (lp[0]-=1.0f,lp[1]+=20.0f,h->set_actual_grid_position(h->ctx,r,q->lock,lp)));
    STEP(LOCK_INIT,h->init_actual_grid_control(h->ctx,r,q->lock));
    STEP(LOCK_VISIBLE,h->set_actual_grid_visible(h->ctx,r,q->lock,false));
    STEP(LOCK_APPEND,h->append_actual_grid_child(h->ctx,r,q->hero,q->lock,-1));
 }
 if(!make(r,MARVEL_CHARACTER_CONTAINER_ITEM_NEW,&q->item))return false;
 STEP(ITEM_POSITION,h->set_actual_grid_position(h->ctx,r,q->item,pos));
 STEP(ITEM_DISABLED,h->set_actual_item_disabled(h->ctx,r,q->item,q->locked));
 STEP(ITEM_TAG,h->set_actual_item_tag(h->ctx,r,q->item,q->hero));
 for(unsigned i=0;i<r->panel_count;i++){r->panel_ordinal=i;STEP(ITEM_APPEND,h->append_actual_panel_item(h->ctx,r,r->panel[i],q->item));}
 if(!h->owns_actual_grid_row(h->ctx,r,q,r->grid_count))return false;
 r->grid_count++;r->pending=NULL;return true;
}
static bool construct(MarvelProductCharacterContainerOwner*r)
{
 const MarvelProductCharacterContainerOps*h=r->ops;MarvelProductGlobalServices*g=globals(r);
 if(!building(r)||r->identity||r->panel_count||r->grid_count||!g||!g->data||!g->data->settings_ready)return false;
 /* Four original Queue<T> ctor fields before Object.ctor, mode0,
    messageFromHUD=false (zero fields), then MaxPlayers-size panel array. */
 if(!next(r,&r->identity))return false;
 for(unsigned i=0;i<4;i++)if(!next(r,&r->queue[i]))return false;
 r->mode=0;r->message_from_hud=false;
 if(g->data->engine.max_players!=4||!next(r,&r->panel_array))return false;
 static const unsigned delegate[]={2107,2108,2109,2120,2121,2122};
 for(unsigned i=0;i<4;i++){
    r->panel_ordinal=i;const MarvelProductCharacterPanelMenu*m=r->init->panels->panel+i;
    const void*v=NULL;
    STEP(PANEL_CTOR,h->construct_actual_panel(h->ctx,r,i,m,&v)&&unique(r,v)&&h->owns_actual_panel_ctor(h->ctx,r,i,v));
    r->panel[i]=v;r->panel_count++;
    for(unsigned j=0;j<6;j++){STEP(PANEL_DELEGATE,h->set_actual_panel_delegate(h->ctx,r,v,delegate[j]));r->delegates[i][j]=delegate[j];}
    STEP(PANEL_INIT,h->init_actual_panel(h->ctx,r,v)&&h->owns_actual_panel_init(h->ctx,r,i,v));
 }
 int32_t z[4];STEP(ZONE,h->read_actual_zone(h->ctx,r,&r->zone,z)&&r->zone==r->init->frontend->tree.node+2);
 for(unsigned i=0;i<4;i++)r->zone_rect[i]=z[i];
 if(z[2]<28||z[3]<=0||!characters(r,MARVEL_CHARACTER_CONTAINER_COUNT1,&r->source_count))return false;
 int columns=(int)ceil((double)((float)r->source_count/2.0f));if(columns>z[2]/28)columns=z[2]/28;
 size_t count=0;if(columns<=0||!characters(r,MARVEL_CHARACTER_CONTAINER_COUNT2,&count)||count!=r->source_count)return false;
 int lines=(int)ceil((double)((float)count/(float)columns));r->columns=columns;r->lines=lines;
 int height=lines*28+4*(lines-1),width=columns*28+4*(columns-1),left=columns;
 float pos[2]={(float)(int)((float)z[0]+(float)(z[2]-width)*0.5f),(float)((int)((float)(z[3]-height)*0.5f)+z[1])};
 if(!host(r)||!recommendation(r)||!characters(r,MARVEL_CHARACTER_CONTAINER_CHARACTERS,NULL))return false;
 for(size_t i=0;i<count;i++){
    left--;if(!grid(r,g->data->catalog.rows[i],pos))return false;pos[0]+=32.0f;
    if(left<=0){size_t n=0;r->panel_ordinal=0;STEP(ITEMS_COUNT,h->read_actual_panel_items_count(h->ctx,r,r->panel[0],&n)&&n==r->grid_count&&n<=count);
       int remaining=(int)(count-n);left=remaining<columns?remaining:columns;width=left*28+(left-1)*4;
       pos[0]=(float)(int)((float)z[0]+(float)(z[2]-width)*0.5f);pos[1]+=32.0f;}
 }
 r->constructed=true;return true;
}
#undef STEP
bool marvel_product_character_container_construct(void*u,const MarvelProductCharacterInitOwner*i,const MarvelNativeMenuTree*t,unsigned mode,const void**out)
{
 MarvelProductCharacterContainerOwner*r=u;if(!r||i!=r->init||!t||t!=&i->frontend->tree||mode||!out||!construct(r))return fail(r);
 *out=r;return marvel_product_character_container_owns(r,i,r)||fail(r);
}
bool marvel_product_character_container_owns(void*u,const MarvelProductCharacterInitOwner*i,const void*object)
{
 const MarvelProductCharacterContainerOwner*r=u;
 if(!live(r)||i!=r->init||object!=r||!r->constructed||r->phase||r->pending||!r->identity||!r->panel_array||
    !r->recommendation_array||r->mode||r->message_from_hud||r->panel_count!=4||r->grid_count!=15)return false;
 for(unsigned n=0;n<4;n++)if(!r->queue[n]||!r->ops->owns_actual_panel_init(r->ops->ctx,r,n,r->panel[n]))return false;
 for(size_t n=0;n<r->grid_count;n++)if(!r->ops->owns_actual_grid_row(r->ops->ctx,r,r->rows+n,n))return false;
 return true;
}
