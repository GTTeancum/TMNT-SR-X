#ifndef MARVEL_PRODUCT_LOCAL_NETWORK_H
#define MARVEL_PRODUCT_LOCAL_NETWORK_H
#include "cooked_boot_settings.h"
#include "cooked_game_settings.h"
#include <SDL_mutex.h>
/* Original authored online=true requires actual source packet registration
 * even on this native Xbox port with no connected EOS provider. Native
 * source object supports original genuinely-disconnected branch only.
 * It never contacts a network service or fabricates remote users. */
enum {MARVEL_ORIGINAL_PACKET_BASE_COUNT=20,MARVEL_ORIGINAL_PACKET_COUNT=22,MARVEL_ORIGINAL_CHANNEL_MAX=256};
typedef struct MarvelProductPacketReaderWriter {
    const char *original_type;
    uint64_t identity;
    uint8_t source_index;
    float delay_next_request;
} MarvelProductPacketReaderWriter;
typedef struct MarvelProductPacketData {
    SDL_mutex *in_use;
    uint8_t *bytes;
    size_t count,capacity,free_streams,used_streams;
    bool reliable,live;
} MarvelProductPacketData;
typedef struct MarvelProductNetworkChannel {MarvelCookedBytes source_name;uint8_t channel,fields;} MarvelProductNetworkChannel;
typedef struct MarvelProductLocalNetworkOps {
    void *ctx;
    bool (*owns_source_settings)(void*,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t generation);
    /* Actual native platform registration says no compatible EOS transport
     * interface exists. If present do not use this local-only owner. */
    bool (*read_actual_native_provider)(void*,bool *interface_present);
    bool (*owns_singleton_constructor)(void*,uint64_t source_manager);
    bool (*owns_game_packet_append)(void*,uint64_t source_manager);
    bool (*owns_channels_assignment)(void*,uint64_t source_manager);
    bool (*owns_login_visit)(void*,uint64_t source_manager,bool user_request);
    bool (*owns_channel_visit)(void*,uint64_t source_manager,unsigned source_channel);
    bool (*owns_outer_network_tick)(void*,uint64_t source_manager,uint64_t visit,float);
    bool (*read_actual_local_players)(void*,size_t *players,bool *has_network_players);
    bool (*read_context_loading)(void*,bool *);
    /* Real original synchronous PacketManager.Write caller, same source
     * packet argument/recipient/reliable. No network send here. */
    bool (*owns_packet_request)(void*,uint64_t source_manager,uint64_t source_visit,unsigned source_packet,
        const void *payload,bool reliable,const void *recipient);
} MarvelProductLocalNetworkOps;
typedef struct MarvelProductLocalNetwork {
    const MarvelProductLocalNetworkOps *ops;
    MarvelCookedBytes engine,game;
    uint64_t generation,manager,*serial,singleton_receipt,last_tick;
    MarvelProductPacketData regular,reliable;
    MarvelProductPacketReaderWriter read_writers[MARVEL_ORIGINAL_PACKET_COUNT];
    MarvelProductNetworkChannel channels[MARVEL_ORIGINAL_CHANNEL_MAX];
    size_t packet_count,channel_count,packet_requests,packet_writes,auto_connect_visits;
    size_t members,remote_users,invites,friends,friend_lobbies,lobbies,guest_requests;
    SDL_mutex *member_lock,*friend_lock;
    float lobby_search_timer,friend_refresh_timer,delay_context_validation;
 size_t validate_delay_visits;
 bool received_game_sync;
    uint8_t channel,current_state,last_error,game_type;
    const char *bucket_attribute,*socket_name;
    bool source_online,prepared,initialized,game_packets_added,channels_assigned,
         eos_initialized,eos_logging_in,eos_logged_in,eos_cancelled,host_just_changed,
         auto_join,allow_join,delayed_disconnect,failed;
    bool crossplay_enabled,lobby_codes_enabled,platform_crossplay_supported;
} MarvelProductLocalNetwork;
/* Actual source NetworkManager constructor + Init: authorizes only actual
 * native unavailable EOS interface. Base Init registers 20 packet classes
 * on authored HasOnlineMultiplayer true. No remote API or auth token. */
bool marvel_product_local_network_prepare(MarvelProductLocalNetwork*,const MarvelProductLocalNetworkOps*,
    MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t generation,uint64_t actual_manager,uint64_t*);
bool marvel_product_local_network_add_game_packets(MarvelProductLocalNetwork*);
bool marvel_product_local_network_assign_channels(MarvelProductLocalNetwork*);
bool marvel_product_local_network_login(MarvelProductLocalNetwork*,bool source_user_request);
bool marvel_product_local_network_set_channel(MarvelProductLocalNetwork*,unsigned);
bool marvel_product_local_network_read_menu_settings(const MarvelProductLocalNetwork*,bool*,bool*,bool*,bool*,char*);
/* Original source loader reached setters, caller owns actual Context.Load.
 * Same physical network manager, disconnected branch. */
bool marvel_product_local_network_set_received_sync(MarvelProductLocalNetwork*,bool);
bool marvel_product_local_network_delay_context_validation(MarvelProductLocalNetwork*);
bool marvel_product_local_network_source_channel(const MarvelProductLocalNetwork*,const char*,unsigned*);
/* Original #11378 member count under the actual source member lock;
 * #10926 disconnected source IsHost returns true. */
bool marvel_product_local_network_read_member_count(const MarvelProductLocalNetwork*,size_t*);
bool marvel_product_local_network_read_is_host(const MarvelProductLocalNetwork*,bool*);
bool marvel_product_local_network_connected(const MarvelProductLocalNetwork*,bool*);
bool marvel_product_local_network_write(MarvelProductLocalNetwork*,uint64_t source_visit,unsigned packet,
    const void *actual_payload,bool reliable,const void *actual_recipient);
bool marvel_product_local_network_tick(MarvelProductLocalNetwork*,uint64_t source_outer_visit,float);
bool marvel_product_local_network_boot_ready(const MarvelProductLocalNetwork*);
#endif
