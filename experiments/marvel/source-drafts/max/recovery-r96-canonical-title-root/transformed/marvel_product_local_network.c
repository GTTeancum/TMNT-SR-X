#include "marvel_product_local_network.h"
#include <string.h>
#include <math.h>
/* Exact original ParisEngine.PacketManager.Init newobj order plus actual
 * GamePacketData.GAMEPACKETS append. Original Game first reuses engine
 * PacketSwitchToStage class (distinct source instance/index20). */
#define E(x) "Paris.Engine.Networking." #x
#define G(x) "Paris.Game.Network.Packets." #x
static const char*const names[MARVEL_ORIGINAL_PACKET_COUNT]={
 E(PacketKeepAlive),E(PacketPing),E(PacketPlayerReady),E(PacketPrepareJoinGame),E(PacketRequestSyncGame),E(PacketSyncGame),
 E(PacketGameObject),E(PacketObjectSpawned),E(PacketMessage),E(PacketSavegame),E(PacketPlayerInfo),E(PacketSyncNetworkIDs),
 E(PacketKickPlayer),E(PacketVoiceChat),E(PacketContextMessage),E(PacketRequestGuestJoin),E(PacketRefreshGameInfo),
 E(PacketSwitchToStage),E(PacketFailSafeSpawnerDisabled),E(PacketGameObjectAuthorityHandoff),
 E(PacketSwitchToStage),G(PacketUpdatePlayerInfo)};
#undef E
#undef G
static bool fail(MarvelProductLocalNetwork*n){if(n)n->failed=true;return false;}
static bool native_absent(const MarvelProductLocalNetwork*n){
 bool provider;
 return n&&n->ops&&n->ops->read_actual_native_provider(n->ops->ctx,&provider)&&!provider;
}
static bool live(const MarvelProductLocalNetwork*n){
 return n&&n->prepared&&!n->failed&&n->initialized&&n->source_online&&n->manager&&n->serial&&native_absent(n)&&
    !n->eos_initialized&&!n->eos_logged_in&&n->current_state==0&&n->ops->owns_source_settings(n->ops->ctx,n->engine,n->game,n->generation);
}
static bool packet_data(MarvelProductPacketData*p,bool reliable){
 if(!p||p->live||!(p->in_use=SDL_CreateMutex()))return false;
 /* Original PacketData new MemoryStream/ParisBinaryWriter, initially
  * empty stream, user=null, distinct reusable stream lists. */
 p->reliable=reliable;p->live=true;return true;
}
static bool append(MarvelProductLocalNetwork*n,unsigned end){
 if(!n||end>MARVEL_ORIGINAL_PACKET_COUNT||n->packet_count>end||*n->serial>UINT64_MAX-(end-n->packet_count))return false;
 while(n->packet_count<end){
    unsigned i=(unsigned)n->packet_count;
    n->read_writers[i]=(MarvelProductPacketReaderWriter){names[i],++*n->serial,(uint8_t)i,0};
    ++n->packet_count;
 }return true;
}
bool marvel_product_local_network_prepare(MarvelProductLocalNetwork*n,const MarvelProductLocalNetworkOps*o,
 MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen,uint64_t manager,uint64_t*serial)
{
 if(!n||n->prepared||n->failed||!o||!gen||!manager||!serial||!o->owns_source_settings||
    !o->read_actual_native_provider||!o->owns_singleton_constructor||!o->owns_game_packet_append||!o->owns_channels_assignment||
    !o->owns_login_visit||!o->owns_channel_visit||!o->owns_outer_network_tick||!o->read_actual_local_players||
    !o->read_context_loading||!o->owns_packet_request||!o->owns_source_settings(o->ctx,e,g,gen)||
    !o->owns_singleton_constructor(o->ctx,manager))return false;
 bool online=false;MarvelCookedBytes raw={0};
 if(!marvel_cooked_boot_engine_has_online_multiplayer(e,&online,&raw)||!online||raw.size!=1)return false;
 n->ops=o;n->engine=e;n->game=g;n->generation=gen;n->manager=manager;n->serial=serial;n->source_online=online;
 if(!native_absent(n))return fail(n);
 /* Actual original unavailable-platform branch of EpicHelper.Init:
  * PlatformInterface.Initialize unsuccessful => return before setting
  * initialized or creating interface. No Steam/EOS call is made by this
  * product when its actual native platform lacks compatible provider.
  * Concrete NetworkManager.Init still assigns original socket/bucket. */
 /* Original NetworkManagerBase static ctor sets both true; original
  * PlatformsExtraInfo.CurrentPlatformSupportsCrossPlay returns true. */
 n->crossplay_enabled=n->lobby_codes_enabled=n->platform_crossplay_supported=true;
 n->bucket_attribute="bucket";n->socket_name="GAME";n->channel=255;n->game_type=2;
 n->member_lock=SDL_CreateMutex();n->friend_lock=SDL_CreateMutex();
 if(!n->member_lock||!n->friend_lock||!packet_data(&n->regular,false)||!packet_data(&n->reliable,true)||
    !append(n,MARVEL_ORIGINAL_PACKET_BASE_COUNT))return fail(n);
 n->singleton_receipt=manager;n->prepared=true;n->initialized=true;return true;
}
bool marvel_product_local_network_add_game_packets(MarvelProductLocalNetwork*n){
 if(!live(n)||n->game_packets_added||n->packet_count!=MARVEL_ORIGINAL_PACKET_BASE_COUNT||
    !n->ops->owns_game_packet_append(n->ops->ctx,n->manager)||!append(n,MARVEL_ORIGINAL_PACKET_COUNT))return fail(n);
 n->game_packets_added=true;return true;
}
static bool channels_field(void*u,const MarvelCookedGlobalField*f){
 MarvelProductLocalNetwork*n=u;
 if(!f->list&&!strcmp(f->name,"NetworkChannels")){
    if(f->kind!=MARVEL_GLOBAL_LIST_COUNT||!f->u.count||f->u.count>MARVEL_ORIGINAL_CHANNEL_MAX||n->channel_count)return false;
    n->channel_count=f->u.count;return true;
 }
 if(!f->list||strcmp(f->list,"NetworkChannels")||strcmp(f->owner,"NetworkChannelInfo"))return true;
 if(f->index>=n->channel_count||f->width!=1)return false;
 MarvelProductNetworkChannel*r=n->channels+f->index;
 if(!strcmp(f->name,"Channel")){
    if(f->kind!=MARVEL_GLOBAL_U8||(r->fields&1))return false;
    r->channel=f->u.u8;r->fields|=1;
 }else if(!strcmp(f->name,"Name")){
    if(f->kind!=MARVEL_GLOBAL_STRING||(r->fields&2))return false;
    r->source_name=f->u.text[0];r->fields|=2;
 }else return false;
 return true;
}
bool marvel_product_local_network_assign_channels(MarvelProductLocalNetwork*n){
 if(!live(n)||!n->game_packets_added||n->channels_assigned||!n->ops->owns_channels_assignment(n->ops->ctx,n->manager))return fail(n);
 MarvelCookedStage01Globals g={0};MarvelCookedGameSettingsOps o={.ctx=n,.field=channels_field};
 if(marvel_cooked_game_settings_read(n->game,&o,&g,NULL)!=MARVEL_GAME_SETTINGS_OK||!n->channel_count)return fail(n);
 for(size_t i=0;i<n->channel_count;i++)if(n->channels[i].fields!=3)return fail(n);
 n->channels_assigned=true;return true;
}
bool marvel_product_local_network_login(MarvelProductLocalNetwork*n,bool user){
 if(!live(n)||!n->ops->owns_login_visit(n->ops->ctx,n->manager,user))return fail(n);
 /* Original NetworkManagerBase.LogIn clears LastNetworkError. Derived
  * calls EpicHelper.Login(user); genuine absent interface returns after
  * the source _loggingIn flag became true. No account credentials read. */
 n->last_error=0;if(user)n->eos_cancelled=false;
 if(!n->eos_logged_in&&!n->eos_logging_in&&!n->eos_cancelled)n->eos_logging_in=true;
 return native_absent(n)||fail(n);
}
bool marvel_product_local_network_set_channel(MarvelProductLocalNetwork*n,unsigned c){
 if(!live(n)||c>255||!n->ops->owns_channel_visit(n->ops->ctx,n->manager,c))return fail(n);
 /* Source setter plain byte field, not a network request. */n->channel=(uint8_t)c;return true;
}
bool marvel_product_local_network_read_menu_settings(const MarvelProductLocalNetwork*n,bool*supported,bool*crossplay,bool*lobby,bool*platform,char*start){
 if(!live(n)||!supported||!crossplay||!lobby||!platform||!start)return false;
 /* Original NetworkManagerBase.IsSupported and PlatformLobbyCodeRangeStart
  * literal true and 'A'. Source backend availability is independent. */
 *supported=true;*crossplay=n->crossplay_enabled;*lobby=n->lobby_codes_enabled;*platform=n->platform_crossplay_supported;*start='A';return true;
}
bool marvel_product_local_network_set_received_sync(MarvelProductLocalNetwork*n,bool v)
{
 bool connected=true;
 if(!live(n)||!marvel_product_local_network_connected(n,&connected)||connected||v||SDL_LockMutex(n->member_lock))return fail(n);
 n->received_game_sync=v;return SDL_UnlockMutex(n->member_lock)==0;
}
bool marvel_product_local_network_delay_context_validation(MarvelProductLocalNetwork*n)
{
 bool connected=true;
 if(!live(n)||!marvel_product_local_network_connected(n,&connected)||connected||SDL_LockMutex(n->member_lock))return fail(n);
 n->delay_context_validation=5.f;++n->validate_delay_visits;return SDL_UnlockMutex(n->member_lock)==0;
}
bool marvel_product_local_network_source_channel(const MarvelProductLocalNetwork*n,const char*name,unsigned*out)
{
 if(!live(n)||!n->channels_assigned||!name||!*name||!out)return false;
 /* Original NetworkChannelID ctor channel255, GetChannel scans source
  * NetworkChannels list and stores first exact matching name. */
 const size_t len=strlen(name);*out=255;
 for(size_t i=0;i<n->channel_count;++i){const MarvelProductNetworkChannel*r=n->channels+i;
    if(r->fields!=3||!r->source_name.data)return false;
    if(r->source_name.size==len&&!memcmp(r->source_name.data,name,len)){*out=r->channel;break;}
 }
 return true;
}
bool marvel_product_local_network_connected(const MarvelProductLocalNetwork*n,bool*out){
 if(!live(n)||!out)return false;*out=n->current_state==5&&n->eos_logged_in;return true;
}
bool marvel_product_local_network_read_member_count(const MarvelProductLocalNetwork*n,size_t*out){
 if(!live(n)||!out||!n->member_lock||SDL_LockMutex(n->member_lock))return false;
 *out=n->members;return SDL_UnlockMutex(n->member_lock)==0;
}
bool marvel_product_local_network_read_is_host(const MarvelProductLocalNetwork*n,bool*out){
 bool connected=true;
 if(!out||!marvel_product_local_network_connected(n,&connected)||connected)return false;
 /* Original concrete NetworkManager.get_IsHost #10926 calls IsConnected
    and returns true on the actual disconnected branch. */
 *out=true;return true;
}
bool marvel_product_local_network_write(MarvelProductLocalNetwork*n,uint64_t visit,unsigned packet,const void*payload,bool reliable,const void*recipient){
 if(!live(n)||!visit||packet>=n->packet_count||n->read_writers[packet].source_index!=packet||
    !n->ops->owns_packet_request(n->ops->ctx,n->manager,visit,packet,payload,reliable,recipient))return fail(n);
 bool connected;if(!marvel_product_local_network_connected(n,&connected))return fail(n);
 ++n->packet_requests;
 /* Exact original PacketManager.Write: verify index then CanSend
  * (actual PacketBase delay), then actual IsConnected. No writer access
  * on false. Actual connected path remains unavailable in this port. */
 if(n->read_writers[packet].delay_next_request>0||!connected)return true;
 return fail(n);
}
bool marvel_product_local_network_tick(MarvelProductLocalNetwork*n,uint64_t visit,float dt){
 if(!live(n)||!visit||visit<=n->last_tick||!isfinite(dt)||dt<0||
    !n->ops->owns_outer_network_tick(n->ops->ctx,n->manager,visit,dt)||n->members||n->remote_users||n->invites||
    n->friends||n->friend_lobbies||n->lobbies||n->guest_requests||n->delayed_disconnect||n->auto_join)return fail(n);
 bool network_players,loading;size_t players;
 if(!n->ops->read_actual_local_players(n->ops->ctx,&players,&network_players)||network_players||
    !n->ops->read_context_loading(n->ops->ctx,&loading))return fail(n);
 n->host_just_changed=false;
 if(SDL_LockMutex(n->member_lock))return fail(n);
 bool empty_members=!n->members&&!n->remote_users;
 if(SDL_UnlockMutex(n->member_lock)||!empty_members)return fail(n);
 /* Actual empty member/expired-invite source visits, all registered
  * PacketBase.Tick (none override Tick), UpdateDebugPackets source ret. */
 for(size_t i=0;i<n->packet_count;i++)if(n->read_writers[i].delay_next_request>0)n->read_writers[i].delay_next_request-=dt;
 /* Original ValidateChannels #11400 before late TryAutoConnect:
  * positive timer decrements and returns. Otherwise actual local source
  * state is disconnected (not3/5), so source validation has no effect. */
 if(SDL_LockMutex(n->member_lock))return fail(n);
 if(n->delay_context_validation>0)n->delay_context_validation-=dt;
 bool local_channel_state=n->current_state!=3&&n->current_state!=5;
 if(SDL_UnlockMutex(n->member_lock)||!local_channel_state)return fail(n);
 if(!loading&&players)++n->auto_connect_visits; /* actual inherited TryAutoConnect literal false */
 if(n->friend_refresh_timer>0)n->friend_refresh_timer-=dt;
 if(SDL_LockMutex(n->friend_lock))return fail(n);
 bool empty_friends=!n->friends&&!n->friend_lobbies;
 if(SDL_UnlockMutex(n->friend_lock)||!empty_friends)return fail(n);
 /* Original RefreshFriendsLobbies on empty retained source lists makes
  * no EnqueueFetchFriendLobby or rate limiter increment. */
 n->last_tick=visit;return true;
}
bool marvel_product_local_network_boot_ready(const MarvelProductLocalNetwork*n){
 return live(n)&&n->game_packets_added&&n->channels_assigned&&n->packet_count==MARVEL_ORIGINAL_PACKET_COUNT&&
    n->regular.live&&n->reliable.live&&n->member_lock&&n->friend_lock&&!n->packet_writes;
}
