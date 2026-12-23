/* UNIT HARNESS ONLY: tests native admission/identity/placement ordering
 * with explicit fixture source callbacks. These do not implement actual
 * CharacterInfo/PlayerInfo/ActorTemplate/Player runtime services and must
 * never be linked into product. Takes the privately generated real
 * Stage01 six-plane terrain section; does not mount a genuine Stage. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "marvel_stage01_native_placement.h"
#include "marvel_stage01_native_membership.h"
#include "marvel_stage01_selected_template_provider.h"
#include "marvel_tstg_terrain_receipt.h"

enum { FIXTURE_SCENE=103, FIXTURE_SEAT=201, TEMPLATE_A=501, TEMPLATE_B=502 };
typedef struct {
    Scene scene;
    Stage stage;
    CollisionMap map;
    SceneNativeMembership membership;
    MarvelSceneIdentityOwner ids;
    MarvelSceneIdentitySlot slots[32];
    MarvelSceneParticipants participants;
    MarvelStage01PreparedRoom prepared;
    uint64_t native_serial,id_serial,generation;
    SceneObject marker,intro;
    MarvelSceneIdentity marker_id;
    Player a_late,a_old,b;
    SceneObject *pool_a[2],*pool_b[1];
    ScenePool pools[2];
    MarvelStage01NativePlacement placement;
    MarvelStage01SelectedTemplateOwner selection;
    MarvelStage01PlacementOps ops;
    MarvelSpawnInOps typed;
    MarvelSpawnPostBodyOps post;
    MarvelSpawnNoticeOps notice;
    unsigned lock_depth,attach_calls,base_scene_calls,disposed_calls,init_calls,reset_calls,postreset_calls,load_calls,
        justspawn_calls,info_calls,state_calls,bodyreset_calls,active_calls,notices,
        playerid_reads,info_reads,default_reads;
    bool low_ready,empty_selected;
} Harness;

static bool room(void *ctx,MarvelStage01PlacementRoom *r)
{
    Harness *h=ctx;
    *r=(MarvelStage01PlacementRoom){
        .scene_id=FIXTURE_SCENE,.player0spawn=h->marker_id,.generation=h->generation,
        .scene=&h->scene,.stage=&h->stage,.stage_extent=sizeof h->stage,
        .prepared=&h->prepared,.ids=&h->ids,.participants=&h->participants
    };
    return true;
}
static bool marker(void *ctx,const MarvelStage01PlacementRoom *r,const SceneObject *o)
{
    Harness *h=ctx; return r->scene==&h->scene && o==&h->marker;
}
static bool earlier_view(void *ctx,MarvelSceneIdentity scene,MarvelSceneIdentity participant,
                         MarvelStage01EarlierSpawnView *out)
{
    (void)ctx;
    *out=(MarvelStage01EarlierSpawnView){.scene=scene,.participant=participant,
        .scene_initialized=true,.joining_network=false,.spawner_enabled=false,
        .local=true,.hero_limit=2};
    return scene==FIXTURE_SCENE && participant==FIXTURE_SEAT;
}
static bool shape(void *ctx,MarvelSceneIdentity participant,MarvelStage01RosterShape *out)
{
    (void)ctx; *out=(MarvelStage01RosterShape){participant,2,2};
    return participant==FIXTURE_SEAT;
}
static bool retains(void *ctx,const MarvelStage01RosterShape *roster)
{
    (void)ctx;
    return roster->participant==FIXTURE_SEAT && roster->hero_count==2 && roster->hero_limit==2;
}
static bool slot(void *ctx,MarvelSceneIdentity participant,size_t fixed,MarvelStage01RosterSlot *out)
{
    Harness *h=ctx;
    if (participant!=FIXTURE_SEAT || fixed>1) return false;
    *out=(MarvelStage01RosterSlot){.participant=participant,.hero_info=300+fixed,
        .character_index=fixed==0 ? 7 : 4,.palette_index=1,
        .slot_used=fixed==0 || !h->low_ready};
    return true;
}
static bool charinfo(void *ctx,const MarvelStage01RosterSlot *s,MarvelStage01SelectedCharacter *out)
{
    Harness *h=ctx; ++h->info_reads;
    static const uint8_t a[]="Fixture\\SelectedA",b[]="Fixture\\SelectedB";
    const bool first=s->hero_info==300;
    *out=(MarvelStage01SelectedCharacter){.hero_info=s->hero_info,
        .character_info=h->empty_selected&&first ? 0 : s->hero_info+100,
        .character_index=s->character_index,
        .actor_template=first?(MarvelCookedBytes){a,sizeof a-1}:
                            (MarvelCookedBytes){b,sizeof b-1}};
    return true;
}
static bool default_template(void *ctx,MarvelCookedBytes *out)
{
    Harness *h=ctx; ++h->default_reads;
    static const uint8_t key[]="Fixture\\Default";
    *out=(MarvelCookedBytes){key,sizeof key-1}; return true;
}
static bool resolve_template(void *ctx,MarvelSceneIdentity character,MarvelCookedBytes key,
                             bool beyond,MarvelSceneIdentity *out)
{
    (void)ctx;
    if (beyond && !character && marvel_cooked_string_equals(key,"Fixture\\Default")) *out=503;
    else if (character==400 && marvel_cooked_string_equals(key,"Fixture\\SelectedA")) *out=TEMPLATE_A;
    else if (character==401 && marvel_cooked_string_equals(key,"Fixture\\SelectedB")) *out=TEMPLATE_B;
    else return false;
    return true;
}
static MarvelSpawnOuterResult gates(void *ctx,MarvelStage01Id scene,
    MarvelSceneIdentity participant,bool at_spawn,bool force)
{
    Harness *h=ctx;
    return marvel_stage01_selected_earlier_gates(&h->selection,scene,participant,at_spawn,force);
}
static bool template_at(void *ctx,MarvelSceneIdentity seat,unsigned fixed,MarvelSceneIdentity *out)
{
    Harness *h=ctx;
    return marvel_stage01_selected_template_identity(&h->selection,seat,fixed,out);
}
static bool can_spawn(void *ctx,MarvelStage01Id scene,MarvelSceneIdentity seat,bool *out)
{
    (void)ctx; *out=true;
    return scene==FIXTURE_SCENE && seat==FIXTURE_SEAT;
}
static bool player_id(void *ctx,MarvelSceneIdentity seat,int32_t *out)
{
    Harness *h=ctx; ++h->playerid_reads; *out=17; return seat==FIXTURE_SEAT;
}
static bool hero_current(void *ctx,MarvelSceneIdentity seat,unsigned *out)
{
    (void)ctx; *out=1; return seat==FIXTURE_SEAT;
}
static bool pool(void *ctx,MarvelSceneIdentity id,MarvelStage01PlacementPool *out)
{
    Harness *h=ctx;
    if (id!=TEMPLATE_A && id!=TEMPLATE_B) return false;
    *out=(MarvelStage01PlacementPool){id,&h->pools[id==TEMPLATE_A?0:1],id+20};
    return true;
}
static bool lock_pool(void *ctx) { ++((Harness *)ctx)->lock_depth; return true; }
static void unlock_pool(void *ctx) { Harness *h=ctx; assert(h->lock_depth); --h->lock_depth; }
static bool retired_time(void *ctx,const Player *body,int64_t *out)
{
    Harness *h=ctx; assert(h->lock_depth);
    if (body==&h->a_late) *out=100;
    else if (body==&h->a_old) *out=10;
    else if (body==&h->b) *out=25;
    else return false;
    return true;
}
static bool owns_body(void *ctx,const MarvelStage01PlacementPool *pool_view,const Player *body)
{
    Harness *h=ctx;
    return h->lock_depth && (pool_view->template_id==TEMPLATE_A
        ? body==&h->a_old || body==&h->a_late : body==&h->b);
}
static bool attach(void *ctx,Player *body,Scene *scene)
{
    Harness *h=ctx; assert(h->lock_depth && scene==&h->scene);
    ++h->attach_calls; body->c.scene=scene; return true;
}
static bool base_scene(void *ctx,Player *body,bool value)
{
    Harness *h=ctx; assert(h->lock_depth && !value && body->c.obj.disposed);
    ++h->base_scene_calls; return true;
}
static bool disposed(void *ctx,Player *body,bool value)
{
    Harness *h=ctx; assert(h->lock_depth && !value && body->c.obj.disposed);
    ++h->disposed_calls; body->c.obj.disposed=value; return true;
}
static bool clear_creator(void *ctx,Player *body)
{
    Harness *h=ctx; assert(h->lock_depth && !body->c.obj.disposed); return true;
}
static bool init(void *ctx,Player *body)
{
    Harness *h=ctx; assert(h->lock_depth); ++h->init_calls;
    body->c.obj.initialized=true; return true;
}
static bool reset(void *ctx,Player *body)
{
    Harness *h=ctx; assert(h->lock_depth); ++h->reset_calls;
    body->c.obj.pos=body->c.obj.initialPos;
    body->c.obj.active=body->c.obj.startActive;
    body->currentCutscene=&h->intro; return true;
}
static bool postreset(void *ctx,Player *body)
{
    Harness *h=ctx; assert(h->lock_depth && body->c.obj.initialized);
    ++h->postreset_calls; return true;
}
static bool load(void *ctx,Player *body)
{
    Harness *h=ctx; assert(h->lock_depth && body->c.scene==&h->scene);
    ++h->load_calls; return true;
}
static bool justspawn(void *ctx,Player *body)
{
    Harness *h=ctx; assert(h->lock_depth && body->c.scene==&h->scene);
    ++h->justspawn_calls; return true;
}
static Player *resolve(Harness *h,MarvelSceneIdentity actor)
{
    SceneObject *object=NULL;
    assert(marvel_scene_identity_resolve(&h->ids,actor,&object));
    assert(object->kind==OBJ_PLAYER);
    return (Player *)object;
}
static bool ordinary(void *ctx,const Player *body,MarvelSceneIdentity template_id)
{
    Harness *h=ctx; return (body==&h->a_old && template_id==TEMPLATE_A) ||
                             (body==&h->b && template_id==TEMPLATE_B);
}
static bool set_info(void *ctx,MarvelSceneIdentity actor,MarvelSceneIdentity seat)
{
    Harness *h=ctx; Player *body=resolve(h,actor); unsigned fixed; float floor=999;
    assert(seat==FIXTURE_SEAT);
    assert(marvel_stage01_native_fixed_index(&h->placement,actor,&fixed));
    assert(marvel_scene_actor_at(&h->participants,seat,fixed)==actor);
    assert(marvel_stage01_native_spawn_height(&h->placement,actor,&floor)&&floor==0);
    assert(body->c.obj.pos.x==h->marker.pos.x && body->c.obj.pos.y==h->marker.pos.y);
    assert(!body->spawnDroppingIn);
    ++h->info_calls;
    marvel_native_player_project_pool_retention(body,false,seat);
    return true;
}
static bool cached_character(void *ctx,MarvelSceneIdentity actor,MarvelSceneIdentity *out)
{
    Harness *h=ctx; *out=resolve(h,actor)==&h->a_old?400:401; return true;
}
static bool not_editor(void *ctx,bool *out) { (void)ctx; *out=false; return true; }
static bool has_info(void *ctx,MarvelSceneIdentity actor,bool *out)
{
    *out=resolve(ctx,actor)->c.obj.keepFromPoolRemoval; return true;
}
static bool enter_state(void *ctx,MarvelSceneIdentity actor,MarvelSpawnInEntry state)
{
    Harness *h=ctx; assert(resolve(h,actor)->currentCutscene==&h->intro);
    assert(state==MARVEL_SPAWN_IN_EXISTING_CUTSCENE); ++h->state_calls; return true;
}
static bool observe_post_body(void *ctx,MarvelSceneIdentity actor,bool *out)
{
    assert(resolve(ctx,actor)); *out=true; return true;
}
static bool reset_post_body(void *ctx,MarvelSceneIdentity actor)
{
    Harness *h=ctx; assert(resolve(h,actor)); ++h->bodyreset_calls; return true;
}
static bool active(void *ctx,Player *body,bool value)
{
    Harness *h=ctx;
    assert(h->info_calls==2 && h->bodyreset_calls==2);
    ++h->active_calls; body->c.obj.active=value; return true;
}
static bool notice(void *ctx,MarvelSceneIdentity scene,MarvelSceneIdentity participant,
                   bool send,bool reliable)
{
    Harness *h=ctx; assert(scene==FIXTURE_SCENE && participant==FIXTURE_SEAT &&
         !send && !reliable && h->active_calls==2 && !h->a_old.c.obj.active && h->b.c.obj.active);
    ++h->notices; return true;
}

int main(int argc,char **argv)
{
    if (argc!=2) { fprintf(stderr,"usage: %s private-terrain-section\n",argv[0]); return 2; }
    FILE *f=fopen(argv[1],"rb"); assert(f);
    uint8_t *terrain=malloc(1024*1024); assert(terrain);
    size_t n=fread(terrain,1,1024*1024,f); assert(feof(f)); fclose(f);
    MarvelTstgTerrainReceipt receipt;
    assert(marvel_tstg_terrain_receipt(terrain,n,702,102,8,&receipt));
    Harness *h=calloc(1,sizeof *h); assert(h);
    /* This is a test-only Stage owner shell over the private original
     * terrain section, not an admitted Level/Stage artifact or draw proof. */
    h->stage.blob=terrain; h->stage.hdr=(const TstgHeader *)terrain;
    assert(physicsReadMap(&h->stage.map,702,102,8,terrain)==terrain+n);
    h->map=h->stage.map;
    h->prepared.native_stage=&h->stage;
    h->prepared.native_scene=&h->scene;
    assert(marvel_tstg_terrain_bind_floor(&receipt,&h->map,&h->prepared.floor));
    sceneInit(&h->scene,NULL,&h->map,NULL);
    assert(marvel_stage01_install_native_membership(&h->scene,&h->membership,&h->ids,h->slots,
        32,&h->native_serial,&h->id_serial));
    h->generation=1;
    const ObjectVT vt={0};
    h->marker=(SceneObject){.vt=&vt,.kind=OBJ_OTHER,.name="Player0Spawn",.pos={272,744,0}};
    h->intro=(SceneObject){.vt=&vt,.kind=OBJ_CUTSCENE,.name="FixtureIntro"};
    sceneAdd(&h->scene,&h->marker); sceneAdd(&h->scene,&h->intro);
    assert(marvel_scene_identity_bind(&h->ids,&h->marker,&h->marker_id));
    h->a_late.c.obj=(SceneObject){.vt=&vt,.kind=OBJ_PLAYER,.pooled=true,.disposed=true,.initialized=true};
    h->a_old.c.obj=h->a_late.c.obj;
    h->b.c.obj=(SceneObject){.vt=&vt,.kind=OBJ_PLAYER,.pooled=true,.disposed=true};
    h->pool_a[0]=&h->a_late.c.obj; h->pool_a[1]=&h->a_old.c.obj;
    h->pool_b[0]=&h->b.c.obj;
    h->pools[0]=(ScenePool){.key="Fixture\\SelectedA",.objects=h->pool_a,.count=2};
    h->pools[1]=(ScenePool){.key="Fixture\\SelectedB",.objects=h->pool_b,.count=1};
    h->selection=(MarvelStage01SelectedTemplateOwner){
        .ctx=h,.read_earlier_spawn_view=earlier_view,.read_roster_shape=shape,
        .read_fixed_hero=slot,.read_fixed_character_info=charinfo,
        .read_default_template=default_template,.resolve_template_identity=resolve_template,
        .retains_roster=retains
    };
    MarvelSceneIdentity t=99;
    h->low_ready=true;
    assert(template_at(h,FIXTURE_SEAT,0,&t)&&!t&&!h->info_reads&&!h->default_reads);
    h->low_ready=false; h->empty_selected=true;
    assert(template_at(h,FIXTURE_SEAT,0,&t)&&!t&&h->info_reads==1&&!h->default_reads);
    h->empty_selected=false;
    assert(template_at(h,FIXTURE_SEAT,2,&t)&&t==503&&h->default_reads==1);
    h->info_reads=h->default_reads=0;
    h->typed=(MarvelSpawnInOps){.ctx=h,.set_player_info=set_info,
        .read_cached_character_info=cached_character,.read_editor_mode=not_editor,
        .read_has_player_info=has_info,.enter_existing_player_state=enter_state};
    h->post=(MarvelSpawnPostBodyOps){.ctx=h,.observe_original_body_component=observe_post_body,
        .reset_original_displacement=reset_post_body};
    h->notice=(MarvelSpawnNoticeOps){.ctx=h,.visit_original_spawn_notice=notice};
    h->ops=(MarvelStage01PlacementOps){.ctx=h,.active_room=room,.owns_authored_player0spawn=marker,
        .earlier_outer_gates=gates,.can_currently_spawn=can_spawn,.read_template=template_at,
        .read_original_player_id=player_id,.read_current_hero_index=hero_current,
        .read_template_pool=pool,.read_disposed_time=retired_time,.owns_template_body=owns_body,
        .enter_original_pool_lock=lock_pool,.leave_original_pool_lock=unlock_pool,
        .attach_scene=attach,.set_original_base_scene_object=base_scene,
        .set_original_disposed=disposed,.clear_original_creator=clear_creator,.init_original_if_needed=init,
        .reset_original=reset,.post_reset_original=postreset,.load_original=load,
        .just_spawned_original=justspawn,.owns_ordinary_spawn_in=ordinary,
        .typed_spawn_in=&h->typed,.post_spawn=&h->post,.set_original_virtual_active=active,
        .notice=&h->notice};
    h->placement.ops=&h->ops;
    assert(marvel_stage01_native_visit_spawn_player(&h->placement,FIXTURE_SCENE,FIXTURE_SEAT,
        (MarvelNYPosition){272,746,0},true,true)==MARVEL_NY_CUT_SPAWN_UNAVAILABLE);
    assert(h->scene.objectCount==2 && !h->attach_calls && !h->notices);
    assert(marvel_stage01_native_visit_spawn_player(&h->placement,FIXTURE_SCENE,FIXTURE_SEAT,
        (MarvelNYPosition){272,744,0},true,true)==MARVEL_NY_CUT_SPAWN_ORIGINAL_RETURNED);
    assert(h->scene.objectCount==4 && h->scene.levelCount==2 && !h->scene.playerCount);
    assert(h->a_late.c.obj.disposed && !h->a_old.c.obj.disposed && !h->b.c.obj.disposed);
    assert(h->attach_calls==6 && h->base_scene_calls==2 && h->disposed_calls==2 && h->init_calls==1 && h->reset_calls==2 &&
        h->postreset_calls==2 && h->load_calls==2 && h->justspawn_calls==2);
    assert(h->playerid_reads==1 && h->info_reads==3 && !h->default_reads &&
        h->info_calls==2 && h->state_calls==2 && h->bodyreset_calls==2 &&
        h->active_calls==2 && h->notices==1 && !h->lock_depth);
    assert(h->participants.count==1 && h->participants.seats[0].count==2);
    MarvelSceneIdentity old_id=marvel_scene_actor_at(&h->participants,FIXTURE_SEAT,0);
    assert(resolve(h,old_id)==&h->a_old);
    assert(marvel_stage01_native_visit_spawn_player(&h->placement,FIXTURE_SCENE,FIXTURE_SEAT,
        (MarvelNYPosition){272,744,0},true,true)==MARVEL_NY_CUT_SPAWN_ORIGINAL_REFUSED);
    assert(h->notices==1 && h->scene.objectCount==4);
    sceneFree(&h->scene);
    float stale=99;
    assert(!marvel_stage01_native_spawn_height(&h->placement,old_id,&stale)&&stale==99);
    assert(marvel_stage01_revoke_native_membership(&h->scene,&h->membership,&h->ids));
    printf("unit-only native placement: exact marker, dynamic template, oldest pool, native membership, fixed slots, real terrain point, dual activation, single notice, stale floor rejection PASS\n");
    free(terrain); free(h);
}
