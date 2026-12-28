#!/usr/bin/env python3
"""Compile exact staged source engine+source-owner diagnostic into native XBE.
Requires independently verified private staged source and already compiled
platform SDK objects from build_copied_marvel_resource_gate.sh. No asset
fetch, generated substitute, or Git write. Artifacts stay private."""
from pathlib import Path
import argparse,concurrent.futures,hashlib,os,subprocess
def main():
 a=argparse.ArgumentParser()
 a.add_argument('--source-root',required=True);a.add_argument('--stage',required=True);a.add_argument('--objects',required=True);a.add_argument('--output',required=True)
 a.add_argument('--mvis-sha',required=True);a.add_argument('--mart-sha',required=True);a.add_argument('--joint',action='store_true');a.add_argument('--audio-catalog-sha');a.add_argument('--joint-draw',action='store_true');a.add_argument('--joint-expanded',choices=['102','187']);a.add_argument('--wave17',action='store_true');a.add_argument('--wave17-enemy-postreset',action='store_true');a.add_argument('--shared-master',action='store_true');a.add_argument('--boss',action='store_true');a.add_argument('--camera',action='store_true');a.add_argument('--camera-hero',action='store_true');a.add_argument('--remaining',action='store_true');a.add_argument('--dumpster',action='store_true');a.add_argument('--full-room',action='store_true');a.add_argument('--full-postreset',action='store_true');a.add_argument('--full-visibility',action='store_true');a.add_argument('--full-hero',action='store_true');a.add_argument('--full-collision-reset',action='store_true');a.add_argument('--full-hero-collision',action='store_true');a.add_argument('--full-room-draw',action='store_true');a.add_argument('--product-shell-compile',action='store_true');a.add_argument('--product-boot-compile',action='store_true');a.add_argument('--camera-draw',action='store_true');a.add_argument('--all-enemy-postreset',action='store_true')
 a.add_argument('--original-ctor',action='store_true');a.add_argument('--original-renderer-prefix',action='store_true');a.add_argument('--original-context-prefix',action='store_true')
 a.add_argument('--original-normal-continuation',action='store_true',help='same real original normal root continues through natural Video EOF to actual Main title')
 a.add_argument('--native-sdl-atomics',action='store_true',help='opt in to actual pinned SDL Clang/i386 native atomics instead of emulated CAS hash locks')
 a.add_argument('--original-stage-save-progress-join',action='store_true',help='actual original same-4-save source progress root attachment regression only')
 a.add_argument('--original-main-only-handoff',action='store_true',help='actual same retained Main-only native ownership handoff; no source input or native save writer')
 a.add_argument('--original-title-native-producer',action='store_true',help='actual independently serviced source title PCM and strict producer receipt')
 a.add_argument('--original-passive-main-lifetime',action='store_true',help='actual bounded source lifetime after strict retained Main; no physical input')
 a.add_argument('--original-saving-source-prefix-regression',action='store_true',help='real source constructor/Renderer/Saving through unsupported Popup, no input/write')
 a.add_argument('--original-popup-warning-prefix-regression',action='store_true',help='distinct true Popup Warning through unsupported Info source only, no input/write')
 a.add_argument('--future-original-physical-title-source-compile-only',action='store_true',help='compile actual future scoped original retained Title source owners only; no executable, link, guest or physical input')
 a.add_argument('--future-prologue-source-compile-only',action='store_true',help='explicit Prologue source owner compile projection only; never link or launch')
 a.add_argument('--future-prologue-roster-source-compile-only',action='store_true',help='original #184 source owner and direct #123/#616 compile only, no activation')
 a.add_argument('--future-prologue-transport-source-compile-only',action='store_true',help='original Message39 and Packet10 source transport compile only, no activation')
 a.add_argument('--future-prologue-physical-owners-compile-only',action='store_true',help='actual Prologue source role, native class, camera/texture, collision/map ABI compile only; no complete Scene root')
 a.add_argument('--future-prologue-scene-owners-compile-only',action='store_true',help='actual Prologue Scene2d constructor/list/registry and CameraBlock source owners ABI only, no root')
 a.add_argument('--future-prologue-content-lifecycle-compile-only',action='store_true',help='actual Prologue content reader/lifecycle and EnemyRusher source ABI only, no root')
 a.add_argument('--future-prologue-diagnostic-constructor-compile-only',action='store_true',help='actual distinct Prologue diagnostic constructor and room CutscenePlayer source ABI only')
 a.add_argument('--future-prologue-object-cache-compile-only',action='store_true',help='actual first EngineSettings ObjectCacheItem/loadingStack source ABI only')
 a.add_argument('--future-prologue-diagnostic-reader-compile-only',action='store_true',help='actual diagnostic physical reader and Tutorial01 source ABI only')
 a.add_argument('--future-prologue-texture-cache-compile-only',action='store_true',help='actual nested ReloadableTexture and Texture2D source cache ABI only')
 a.add_argument('--future-prologue-first-static-camera-compile-only',action='store_true',help='actual first-static physical backing/draw and diagnostic camera source ABI only')
 a.add_argument('--future-prologue-cinematic-receivers-compile-only',action='store_true',help='actual selected Prologue cinematic receiver source ABI only')
 a.add_argument('--future-prologue-raw-texture-source-compile-only',action='store_true',help='actual nested Texture2D raw source and physical backing bridge ABI only')
 a.add_argument('--future-prologue-process-manifest-compile-only',action='store_true',help='actual first EngineSettings process static manifest source ABI only')
 a.add_argument('--future-prologue-game-settings-compile-only',action='store_true',help='actual source GameSettings typed owner and GameLoaded death FX ABI only')
 a.add_argument('--future-prologue-process-scene-root-compile-only',action='store_true',help='actual process Scene static root partial and diagnostic CamBlock source ABI only')
 a.add_argument('--future-prologue-global-pixel-row6-compile-only',action='store_true',help='actual source global Texture2D and diagnostic CamBlock row6 ABI only')
 a.add_argument('--future-prologue-binary-readers-row7-compile-only',action='store_true',help='actual process reflection source and diagnostic row7 source ABI only')
 a.add_argument('--future-prologue-priority-list-source-compile-only',action='store_true',help='actual typed original RenderPriorityList and selected render-list/manager source ABI')
 p=a.parse_args()
 if p.future_prologue_diagnostic_constructor_compile_only and not p.future_prologue_content_lifecycle_compile_only:a.error('diagnostic constructor ABI requires prior actual content/lifecycle source compile-only scope')
 if p.future_prologue_object_cache_compile_only and not p.future_prologue_diagnostic_constructor_compile_only:a.error('typed source object cache requires actual diagnostic source ABI predecessor')
 if p.future_prologue_diagnostic_reader_compile_only and not p.future_prologue_object_cache_compile_only:a.error('physical reader source ABI requires typed source object cache predecessor')
 if p.future_prologue_texture_cache_compile_only and not p.future_prologue_diagnostic_reader_compile_only:a.error('texture cache source ABI requires exact physical reader predecessor')
 if p.future_prologue_first_static_camera_compile_only and not p.future_prologue_texture_cache_compile_only:a.error('first-static and camera ABI requires exact texture source cache predecessor')
 if p.future_prologue_cinematic_receivers_compile_only and not p.future_prologue_first_static_camera_compile_only:a.error('cinematic source ABI requires exact first-static/camera predecessor')
 if p.future_prologue_raw_texture_source_compile_only and not p.future_prologue_cinematic_receivers_compile_only:a.error('real nested raw texture ABI requires preceding actual source owners')
 if p.future_prologue_process_manifest_compile_only and not p.future_prologue_raw_texture_source_compile_only:a.error('process manifest source ABI requires exact raw source predecessor')
 if p.future_prologue_game_settings_compile_only and not p.future_prologue_process_manifest_compile_only:a.error('GameSettings source ABI requires exact process manifest predecessor')
 if p.future_prologue_priority_list_source_compile_only and not p.future_prologue_binary_readers_row7_compile_only:a.error('actual priority source requires preceding process reader/source ABI')
 if p.future_prologue_binary_readers_row7_compile_only and not p.future_prologue_global_pixel_row6_compile_only:a.error('actual binary reader source requires preceding process/texture source ABI')
 if p.future_prologue_global_pixel_row6_compile_only and not p.future_prologue_process_scene_root_compile_only:a.error('actual global pixel source requires prior process Scene source ABI')
 if p.future_prologue_process_scene_root_compile_only and not p.future_prologue_game_settings_compile_only:a.error('process Scene source ABI requires exact early Settings predecessor')
 if p.future_prologue_content_lifecycle_compile_only and not p.future_prologue_scene_owners_compile_only:a.error('Prologue content/lifecycle ABI requires preceding Scene owner compile-only scope')
 if p.future_prologue_scene_owners_compile_only and not p.future_prologue_physical_owners_compile_only:a.error('Prologue Scene owner ABI compile requires preceding physical owner source compile-only scope')
 if p.future_prologue_physical_owners_compile_only and not p.future_prologue_transport_source_compile_only:a.error('Prologue physical owner ABI compile requires prior original transport compile-only scope')
 if p.future_prologue_transport_source_compile_only and not p.future_prologue_roster_source_compile_only:a.error('original Prologue transport source requires actual roster compile-only scope')
 if p.future_prologue_roster_source_compile_only and not p.future_prologue_source_compile_only:a.error('original scripted roster source requires actual prior compile-only Prologue scope')
 if p.future_prologue_source_compile_only and not (p.future_original_physical_title_source_compile_only or p.original_saving_source_prefix_regression):a.error('Prologue source scope requires hard-blocked future input compile or distinct Saving prefix diagnostic')
 if p.original_popup_warning_prefix_regression and not p.original_saving_source_prefix_regression:a.error("Popup prefix requires actual prior Saving source path")
 if p.original_saving_source_prefix_regression:
  if p.future_original_physical_title_source_compile_only or p.original_main_only_handoff or p.original_title_native_producer or p.original_passive_main_lifetime or p.original_stage_save_progress_join:a.error('Saving prefix cannot select physical, writer, passive or Main Progress scope')
  if not (p.original_normal_continuation and p.native_sdl_atomics and p.product_boot_compile and p.original_context_prefix and p.future_prologue_priority_list_source_compile_only):a.error('Saving prefix needs exact original source ABI')
  if any(Path(p.output).with_suffix(ext).exists() for ext in ('.exe','.xbe','.iso','.map')):a.error('Saving prefix requires clean separate native output')
 if p.future_original_physical_title_source_compile_only:
  if not (p.original_normal_continuation and p.original_stage_save_progress_join and p.native_sdl_atomics and p.product_boot_compile and p.original_context_prefix):a.error('future physical Title source compile needs exact native original source dependencies')
  if p.original_main_only_handoff or p.original_title_native_producer or p.original_passive_main_lifetime:a.error('future physical Title source is distinct from strict664 and passive708 no-input proofs')
  if any(Path(p.output).with_suffix(ext).exists() for ext in ('.exe','.xbe','.iso','.map')):a.error('future physical compile-only refuses existing executable/disc/map output')
 if p.original_passive_main_lifetime and not p.original_title_native_producer:a.error('passive retained Main lifetime requires strict original self-owned title producer and handoff')
 if p.original_title_native_producer and not p.original_main_only_handoff:a.error('title native producer proof requires same original Main-only handoff')
 if p.original_main_only_handoff and not p.original_stage_save_progress_join:a.error('Main-only handoff requires strict actual source Progress attachment mode')
 if p.original_stage_save_progress_join and not p.original_normal_continuation:a.error('progress attachment requires original normal continuation')
 if p.native_sdl_atomics and not p.original_normal_continuation:a.error('native SDL atomics require original normal startup continuation')
 if p.original_normal_continuation and not (p.original_ctor and p.original_context_prefix and p.product_boot_compile):a.error('normal continuation requires original native context root and product boot')
 root=Path(p.source_root);s=Path(p.stage);obj=Path(p.objects);out=Path(p.output);x=root/'xbox';n=Path(os.environ['NXDK_DIR']);exp=root/'experiments/marvel/owned-load-local';prod=s/'experiments/marvel'
 flags=['-std=gnu11','-ffunction-sections','-fdata-sections','-fno-fast-math','-O1','-D__3DS__','-DTMNX_XBOX','-DTMNX_LOCAL_COOP','-DZ_SOLO','-Werror=implicit-function-declaration'] 
 if p.future_prologue_source_compile_only:flags+=['-DTMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT']
 if p.original_saving_source_prefix_regression:flags+=['-DTMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE']
 if p.original_popup_warning_prefix_regression:flags+=['-DTMNX_MARVEL_POPUP_WARNING_PREFIX_REGRESSION']
 if p.future_prologue_binary_readers_row7_compile_only:flags+=['-DTMNX_MARVEL_BINARY_READER_SOURCE']
 if p.future_prologue_priority_list_source_compile_only:flags+=['-DTMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE']
 if p.future_prologue_priority_list_source_compile_only:flags+=['-DTMNX_MARVEL_MAIN_GAMEMENU_SOURCE']
 flags+=['-D'+x for x in ('MARVEL_PRODUCT_GATE_BUILD','MARVEL_RESOURCE_GATE_BUILD','MARVEL_ROOM_RESOURCE_GATE_BUILD','MARVEL_ATTACK_GATE_BUILD','MARVEL_STAGE_ART_GATE_BUILD','MARVEL_FX_INIT_GATE_BUILD','MARVEL_STATIC_ART_DRAW_GATE_BUILD','MARVEL_PRODUCT_LEVEL_METADATA_GATE_BUILD','MARVEL_CHARACTER_FX_GATE_BUILD','MARVEL_PARTICLE_POOL_GATE_BUILD','MARVEL_VISUAL_PACKAGE_GATE_BUILD','MARVEL_DIRECT_PARTICLE_GATE_BUILD','MARVEL_BASIC_SHELL_GATE_BUILD','MARVEL_EAGER_ONE_GATE_BUILD','MARVEL_EAGER_MULTI_GATE_BUILD','MARVEL_IMMUTABLE_ORIGINAL_FX_SOURCE_BUILD')]
 if p.joint:
  flags=[f for f in flags if f not in ('-DMARVEL_EAGER_ONE_GATE_BUILD','-DMARVEL_EAGER_MULTI_GATE_BUILD')]
  if not p.audio_catalog_sha:raise ValueError('actual independently verified original Audio catalog hash required')
  flags+=['-DMARVEL_COMBINED_CLASS_GATE_BUILD','-DMARVEL_JOINT_HERO_CLASS_FRAME_BUILD','-DMARVEL_AUDIO_CATALOG_SHA256_HEX="'+p.audio_catalog_sha+'"']
 if p.wave17:
  if not p.joint:raise ValueError('Wave17 PostReset requires actual joint source class scope')
  flags+=['-DMARVEL_WAVE17_POSTRESET_GATE_BUILD','-DMARVEL_JOINT_EAGER_EXPANDED_BUILD']
 if p.wave17_enemy_postreset:
  if not p.wave17:raise ValueError('Enemy PostReset requires actual Wave17 scope')
  flags+=['-DMARVEL_WAVE17_ENEMY_POSTRESET_BUILD']
 if p.joint_expanded:
  if not p.joint:raise ValueError('expanded scope requires joint source class lifecycle')
  flags+=['-DMARVEL_JOINT_EAGER_EXPANDED_BUILD']+(['-DMARVEL_JOINT_EAGER_ALL_BUILD'] if p.joint_expanded=='187' else [])
 if p.shared_master:
  if p.joint_expanded!='187' and not p.boss and not p.remaining:raise ValueError('shared master requires actual scoped source')
  flags+=['-DMARVEL_JOINT_SHARED_MASTER_BUILD']
 if p.boss:
  if not p.joint or not p.shared_master:raise ValueError('Boss scope requires joint and shared master')
  flags+=['-DMARVEL_JOINT_BOSS_GATE_BUILD','-DMARVEL_JOINT_EAGER_EXPANDED_BUILD']
 if p.camera:
  if not p.boss:raise ValueError('Camera175 requires genuine Boss/class owner')
  flags+=['-DMARVEL_JOINT_CAMERA_GATE_BUILD']
 if p.camera_hero:
  if not p.camera:raise ValueError('same-source hero requires completed camera/CP30 scope')
  flags+=['-DMARVEL_JOINT_CAMERA_HERO_BUILD','-DMARVEL_JOINT_HERO_PEER_BUILD']
 if p.remaining:
  if not p.joint or not p.shared_master or p.boss:raise ValueError('remaining scope is independent of Boss')
  flags+=['-DMARVEL_JOINT_REMAINING_GATE_BUILD','-DMARVEL_JOINT_EAGER_EXPANDED_BUILD']
 if p.dumpster:
  if not p.remaining:raise ValueError('actual four source dumpster events require Remaining scope')
  flags+=['-DMARVEL_JOINT_DUMPSTER_GATE_BUILD']
 if p.full_room:
  if not p.dumpster or not p.remaining:raise ValueError('fullroom source requires real 4 Dumpster births and actual remaining roles')
  flags+=['-DMARVEL_JOINT_FULLROOM_GATE_BUILD','-DMARVEL_JOINT_BOSS_GATE_BUILD','-DMARVEL_JOINT_CAMERA_GATE_BUILD']
 if p.full_postreset:
  if not p.full_room:raise ValueError('PostReset requires genuine complete original source room scope')
  flags+=['-DMARVEL_JOINT_FULL_POSTRESET_BUILD']
 if p.full_visibility:
  if not p.full_postreset:raise ValueError('full visibility requires independently actual source full PostReset')
  flags+=['-DMARVEL_AUTHORED_SCENE_REFRESH_BUILD','-DMARVEL_FULL_LAYER_VISIBILITY_BUILD','-DMARVEL_AUTHORED_TEXTURE_INIT_BUILD']
 if p.full_hero:
  if not p.full_visibility:raise ValueError('full hero requires actual full source class/visibility scope')
  flags+=['-DMARVEL_JOINT_FULL_HERO_BUILD','-DMARVEL_JOINT_CAMERA_HERO_BUILD','-DMARVEL_JOINT_HERO_PEER_BUILD']
 if p.full_collision_reset:
  if not p.full_visibility or (p.full_hero and not p.full_hero_collision):raise ValueError('full original collision Reset requires actual full visibility; use explicit combined mode for attached source hero')
  flags+=['-DMARVEL_JOINT_FULL_COLLISION_BUILD','-DTMNX_MARVEL_BASIC_SOURCE_INVALIDATION']
 if p.full_hero_collision:
  if not p.full_hero or not p.full_collision_reset:raise ValueError('combined hero collision requires real full hero and full collision reset modes')
  flags+=['-DMARVEL_JOINT_FULL_HERO_COLLISION_BUILD']
 if p.full_room_draw:
  if not p.full_hero:raise ValueError('full raw native draw requires actual full room and source Hero attachment')
  flags+=['-DMARVEL_JOINT_FULL_DRAW_BUILD','-DMARVEL_JOINT_BOSS_DRAW_BUILD','-DMARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD']
 if p.product_boot_compile:flags+=['-DTMNX_MARVEL_PRODUCT_BOOT_INPUT_CTOR','-DTMNX_MARVEL_SOURCE_LOADING_ATOMIC']
 if p.product_shell_compile:flags+=['-DTMNX_MARVEL_BASIC_SOURCE_INVALIDATION']
 if p.camera_draw:
  if not p.camera_hero:raise ValueError('actual camera draw requires source attached Hero scope')
  flags+=['-DMARVEL_JOINT_BOSS_DRAW_BUILD','-DMARVEL_JOINT_CAMERA_DRAW_BUILD']
 if p.all_enemy_postreset:
  if p.joint_expanded!='187' or not p.shared_master:raise ValueError('requires actual shared187 Enemy source scope')
  flags+=['-DMARVEL_JOINT_ALL_ENEMY_POSTRESET_BUILD']
 if p.joint_draw:
  if not p.joint:raise ValueError('joint draw requires joint source class lifecycle')
  flags+=['-DMARVEL_JOINT_EAGER_DRAW_BUILD']
 flags+=['-DMARVEL_VISUAL_MVIS_SHA256_HEX="'+p.mvis_sha+'"','-DMARVEL_VISUAL_MART_SHA256_HEX="'+p.mart_sha+'"']
 flags+=['-I'+str(v) for v in [x/'compat',s/'marvel-paths',x/'include',s/'include',s/'source',exp,prod,n/'lib/zlib/zlib',x/'sound',x/'render',n/'lib/sdl/SDL2/include']]
 names={z.stem for z in obj.glob('*.obj')}
 work={}
 # Exactly actual stock engine source from patched staged tree. Engine
 # compatibility wrapping is the same as the recovered copied build.
 for f in (s/'source').glob('*.c'):
  k=f.stem
  if k in {'libctru_apt','crash','drawcall','pal'}:continue
  extra=['-include',str(x/'compat/posix.h'),'-include',str(x/'compat/fs-wrap.h')]
  if k=='main':extra+=['-Dmain=tmnx_copied_original_main']
  work[k]=(f,extra)
 extra_names=set('''
 camera_handoff cooked_player_input_catalog cooked_stage01_character_info cooked_stage01_frontend_menu
 marvel_stage01_class_admission_proof marvel_stage01_class_local_scope marvel_stage01_source_registry
 marvel_stage01_native_scene_roles marvel_stage01_native_sound_trigger marvel_stage01_native_curve
 marvel_stage01_native_room_cinematic marvel_stage01_native_cinematic_effects marvel_stage01_native_camera_effects
 marvel_stage01_native_vo marvel_stage01_native_gameplay_roles marvel_stage01_native_enemy_spawner
 marvel_stage01_live_actor_dispatch marvel_stage01_live_factory marvel_stage01_live_pickup marvel_stage01_live_spawner marvel_stage01_live_subtype
 marvel_stage01_native_enemy_carrier marvel_stage01_native_charclass marvel_stage01_native_common_actor marvel_stage01_native_common_character
 marvel_stage01_common_runtime marvel_stage01_common_runtime_settings marvel_stage01_common_message_links
 marvel_stage01_product_common_owner marvel_source_collision_cache marvel_source_collision_frame marvel_source_identity_time
 marvel_stage01_source_hero_plan marvel_stage01_source_context_flags
 marvel_level01_source_class_rng marvel_stage01_source_class_owner marvel_stage01_source_players
 marvel_stage01_instanced_group_pool marvel_stage01_instanced_pool_registry_bridge
 marvel_stage01_eager_class_effectivity marvel_stage01_eager_enemy_runtime marvel_stage01_eager_one_preflight marvel_stage01_eager_session marvel_stage01_eager_subtype_bridge
 marvel_stage01_enemy_eager_reach marvel_stage01_enemy_initial_state marvel_stage01_enemy_input marvel_stage01_enemy_local_attacks marvel_stage01_enemy_post_reset_owner marvel_stage01_enemy_reset_owner marvel_stage01_enemy_sequence_runtime marvel_stage01_enemy_spawn_sequence_input
 marvel_cooked_spawn_sequences marvel_native_spawn_sequence_owner
 marvel_stage01_spawn_sequence_preflight marvel_stage01_eager_one_resource_preflight
 marvel_retained_anim_owner marvel_stage01_body_native_resources marvel_stage01_body_owner marvel_body_retained_anim_bridge
 marvel_stage01_first_live_settings marvel_stage01_native_first_live marvel_stage01_native_body_materializer marvel_stage01_native_body_spawn_services
 marvel_stage01_body_template_input marvel_stage01_body_named_attack_lease marvel_stage01_hero_initial_components marvel_stage01_hero_roster_bridge marvel_stage01_hero_trail marvel_stage01_hero_web_components
 marvel_stage01_source_backbuffers marvel_stage01_native_player_move_controller marvel_stage01_native_player_states
 marvel_stage01_source_hero_runtime marvel_stage01_source_hero_pool
 marvel_grab_detection_damage_info marvel_grab_menu_runtime marvel_stage01_character_info
 marvel_stage01_native_cinematic_sections marvel_stage01_product_cast_owner marvel_stage01_product_cinematic_owner marvel_stage01_cinematic_message_bus
 marvel_native_artifact_manifest marvel_original_audio_event_catalog marvel_original_audio_manager marvel_original_pcm_stream marvel_source_sha256
 marvel_stage01_grab_reaction_menu marvel_stage01_grab_menu_native_candidate marvel_source_flat_playfield marvel_stage01_intro_roster
 player_direction player_ground_move player_stock_pad
 '''.split())
 # Preserve the archived actual product/terrain/visual modules that compiled
 # before the old ABI error, plus the rest of its declared product list.
 extra_names.update('''
 marvel_scene_identity marvel_scene_participants marvel_native_player_pool marvel_spawn_owner marvel_spawn_in_policy cooked_stage01_actions cooked_cutscene_actions_live cooked_stage01_cinematic_bridge cooked_story_stage01 stage01_roster stage01_boot cooked_stage01_content stock_actor_pool marvel_stage01_room_intro_source marvel_tstg_v5_structural_extent marvel_stage01_native_cutscene_node marvel_stage01_native_intro_casts marvel_stage01_native_placement marvel_stage01_native_placement_owner marvel_stage01_native_pool_registry marvel_stage01_room_owner marvel_stage01_native_level_writer marvel_stage_data_catalog_owner marvel_stage01_product_story_join marvel_ny_native_context_owner cooked_attack_list marvel_attack_lineage_verify marvel_stage01_guid_attack_lease marvel_native_attack_owner marvel_stage01_product_attack_join marvel_native_anim_backing marvel_attack_fx_runtime marvel_attack_fx_assets marvel_source_sha256 marvel_stage01_attack_fx_pool marvel_stage01_attack_fx_input marvel_stage01_native_animated_base marvel_stage01_product_level_format marvel_stage01_common_settings marvel_product_sha256 marvel_stage01_engine_shared_settings marvel_stage01_product_settings_join marvel_particle_assets marvel_particle_fx_native marvel_particle_project_native marvel_particle_runtime_owner marvel_level01_visual_package marvel_stage01_native_basic_writer marvel_stage01_paired_stage_metadata_gate marvel_stage01_product_read_receipts cooked_content_source cooked_deflate_nxdk cooked_scene_read cooked_stage_list cooked_boot_settings cooked_game_settings cooked_stage01_roles cooked_scene_role_bind cooked_stage01_catalog cooked_playfield_read marvel_owned_files marvel_stage01_source_admission marvel_stage01_product_preflight marvel_stage01_native_resource_preflight marvel_data_load marvel_stage01_attack_preflight marvel_stage01_native_stage_preflight marvel_stage01_fx_init_preflight marvel_stage01_native_static_art_draw marvel_stage01_native_level_metadata_preflight marvel_stage01_particle_pool_preflight marvel_stage01_visual_package_preflight marvel_stage01_direct_particle_preflight marvel_stage01_basic_shell_preflight
 '''.split())
 if p.joint:
  extra_names.update('''marvel_stage01_joint_eager_scope marvel_stage01_eager_batch_adapter marvel_stage01_class_camblocks marvel_stage01_class_marker marvel_stage01_native_class_batch marvel_stage01_basic_class_frame_preflight marvel_stage01_newspaper_resource_preflight marvel_stage01_audio_catalog_preflight marvel_level01_class_basic_owner marvel_level01_class_draw_receipts marvel_level01_class_hero_draw marvel_level01_scoped_basic_draw marvel_level01_basic_spawn_receiver marvel_level01_newspaper_receiver_bridge marvel_stage01_class_hero_session marvel_stage01_class_hero_spawn marvel_stage01_class_hero_render marvel_stage01_class_scope_cutscene_query marvel_stage01_newspaper_product_owner marvel_stage01_newspaper_spawn_owner marvel_newspaper_particle_owner marvel_original_global_pool_runtime marvel_original_global_pool_owner marvel_source_body_collisions marvel_level01_original_draw_owner marvel_level01_basic_typed_message_owner'''.split())
 if p.joint_expanded or p.wave17 or p.boss or p.remaining:extra_names.add('marvel_native_memory_snapshot')
 if p.joint:extra_names.update(('marvel_level01_shared_material_owner','marvel_retained_visual_view','marvel_level01_class_renderer_lease'))
 if p.wave17:extra_names.update(('marvel_stage01_joint_wave17_scope','marvel_stage01_class_wave17_owner','marvel_stage01_class_cinematic_assets','marvel_stage01_class_cinematic_runtime','marvel_stage01_class_cinematic_batch','marvel_stage01_native_cinematic_writer','marvel_stage01_hero_class_load_preflight','marvel_stage01_hero_class_inputs','marvel_stage01_hero_class_proof'))
 if p.boss:extra_names.update(('marvel_stage01_joint_boss_scope','marvel_stage01_boss_eager_runtime','marvel_stage01_instanced_pool_runtime','marvel_stage01_class_cinematic_actual_owners','marvel_stage01_boss_audio_parameter_bridge','marvel_original_audio_parameter_owner','marvel_stage01_hero_class_load_preflight','marvel_stage01_hero_class_inputs','marvel_stage01_hero_class_proof'))
 if p.camera:extra_names.update(('marvel_stage01_joint_camera_cinematic_scope','marvel_stage01_class_camera','marvel_stage01_class_camera_base','marvel_stage01_class_camera_messages','marvel_stage01_class_camera_targets','marvel_stage01_class_camera_runtime','marvel_stage01_camera_source_bounds','marvel_level01_class_renderer_lease'))
 if p.camera_hero or p.full_hero:extra_names.update(('marvel_stage01_joint_camera_hero_attach','marvel_level01_actual_camera_frame'))
 if p.remaining:extra_names.update(('marvel_stage01_joint_remaining_scope','marvel_stage01_breakable_eager_runtime','marvel_stage01_pickup_eager_runtime','marvel_stage01_spawner_eager_runtime','marvel_stage01_noncharacter_animated_owner','marvel_stage01_class_cinematic_actual_owners','marvel_stage01_hero_class_load_preflight','marvel_stage01_hero_class_inputs','marvel_stage01_hero_class_proof'))
 if p.dumpster:extra_names.update(('marvel_stage01_joint_dumpster_scope','marvel_stage01_dumpster_scene_owner','marvel_stage01_loose_scene_attachment','marvel_loose_particle_pool_owner','marvel_original_actor_spawn','marvel_level01_actual_camera_frame'))
 if p.full_room:extra_names.update(('marvel_stage01_native_cinematic_writer','marvel_stage01_native_hero_class','marvel_stage01_native_hero_subclass','marvel_stage01_native_hero_rocket_bridge','marvel_rocket_particle_pool_owner','marvel_cooked_animator_palette_source','marvel_character_palette_owner','marvel_source_gameobject_collision_cache','marvel_source_axis_playfield','marvel_source_stationary_playfield','marvel_source_body_contact_solver','marvel_stage01_collision_domain','marvel_stage01_logical_invalidation_owner','marvel_stage01_sound_trigger_body_owner','marvel_stage01_class_cinematic_assets','marvel_stage01_class_cinematic_batch','marvel_stage01_class_cinematic_runtime','marvel_stage01_ordinary_fx_scene_owner','marvel_loose_fx_pool_owner','marvel_stage01_loose_fx_animated_owner','marvel_stage01_joint_room_scope','marvel_stage01_actor_particle_sources','marvel_stage01_particle_child_links','marvel_stage01_joint_boss_scope','marvel_stage01_boss_eager_runtime','marvel_stage01_instanced_pool_runtime','marvel_stage01_boss_audio_parameter_bridge','marvel_original_audio_parameter_owner','marvel_stage01_joint_camera_cinematic_scope','marvel_stage01_class_camera','marvel_stage01_class_camera_base','marvel_stage01_class_camera_messages','marvel_stage01_class_camera_targets','marvel_stage01_class_camera_runtime','marvel_stage01_camera_source_bounds','marvel_level01_class_renderer_lease'))
 if p.camera_draw:extra_names.update(('marvel_level01_joint_camera_draw','marvel_level01_joint_eager_draw','marvel_stage01_class_enemy_render'))
 if p.full_room_draw:extra_names.update(('marvel_level01_joint_full_room_draw','marvel_level01_joint_camera_draw','marvel_level01_joint_eager_draw','marvel_stage01_class_enemy_render','marvel_level01_noncharacter_draw','marvel_cooked_animator_palette_source'))
 if p.full_postreset:extra_names.add('marvel_stage01_full_post_reset')
 if p.full_visibility:extra_names.update(('marvel_level01_full_visibility','marvel_original_animated_visibility','marvel_stage01_source_reset_registry','marvel_stage01_authored_scene_refresh'))
 if p.full_collision_reset:extra_names.update(('marvel_stage01_class_collision_session','marvel_stage01_collision_domain','marvel_source_body_contact_solver','marvel_source_axis_playfield','marvel_source_stationary_playfield','marvel_source_gameobject_collision_cache','marvel_stage01_logical_invalidation_owner','marvel_stage01_sound_trigger_body_owner'))
 if p.product_shell_compile:extra_names.update(('marvel_stage01_collision_reset_owner','marvel_stage01_logical_overlay_registry','marvel_stage01_original_room_lifecycle','marvel_stage01_product_room_phase_owner','marvel_stage01_original_frame_owner','marvel_stage01_original_starting_wave','marvel_stage01_original_wave_owner','marvel_stage01_product_actor_frame_router','marvel_stage01_product_room_actors','marvel_stage01_product_camera_lifecycle','marvel_stage01_product_camera_owner','marvel_stage01_product_camera_runtime','marvel_stage01_product_camera_base','marvel_stage01_product_camera_messages','marvel_stage01_product_camera_targets','marvel_stage01_product_cinematic_frame','marvel_stage01_sound_trigger_body_owner','marvel_stage01_collision_domain','marvel_source_body_contact_solver','marvel_source_axis_playfield','marvel_source_stationary_playfield','marvel_source_gameobject_collision_cache','marvel_stage01_logical_invalidation_owner'))
 if p.product_shell_compile:extra_names.update(('marvel_stage01_product_story_launch_owner','marvel_stage01_product_room_session','marvel_stage01_product_room_visuals','marvel_level01_product_texture_owner','marvel_stage01_product_global_data','marvel_stage01_source_global_boot_order','marvel_stage01_source_boot_frontend','marvel_stage01_source_input_registry','marvel_stage01_source_save_owner','marvel_level01_live_draw_bridge','marvel_stage01_source_menu','marvel_stage01_product_collision_session','marvel_stage01_product_runtime_authority','marvel_stage01_product_remaining_services','marvel_stage01_product_room_resources','marvel_stage01_product_stage_context','marvel_level01_product_frame_owner'))
 if p.product_boot_compile:
  flags+=['-D__XBOX__','-Wno-pragma-pack','-DTMNX_MARVEL_ORIGINAL_FORCED_SAMPLER'] # actual Xbox SDL lock ABI now shared by all retained source consumers
  if not p.product_shell_compile:raise ValueError('BootRuntime source link requires real product shell modules')
  extra_names.update('''marvel_product_engine_initialize marvel_product_native_local_services marvel_product_native_boot_router marvel_product_native_outer_frame marvel_original_product_audio_app_root marvel_product_character_worker_service marvel_product_character_attach_players marvel_product_collision_flags marvel_product_common_precontext marvel_product_attack_allocation_flags marvel_product_frontend_disc_provider marvel_product_native_core_services marvel_product_context_state marvel_product_core_ctor_registration marvel_product_debug_epic_ctor marvel_product_early_settings_services marvel_product_initial_save_owner marvel_product_input_ctor marvel_product_original_type_registry marvel_stage01_product_scene_info marvel_original_product_message_system marvel_original_product_message_tails marvel_product_process_ctor marvel_product_settings_ctor marvel_product_native_platform_ctor marvel_product_boot_render_registration marvel_product_effect_disc_owner marvel_original_effect_program marvel_original_effect_owner marvel_original_boot_composition marvel_original_effect_source_operands marvel_product_multidash_owner marvel_product_debug_owner marvel_product_animation_message_owner marvel_product_settings_display marvel_product_attack_load_owner marvel_product_menu_context marvel_product_main_boot_owner marvel_product_player_save_registry marvel_product_source_singletons marvel_product_global_provider marvel_product_character_preload_runtime marvel_stage01_product_attach_particle marvel_original_product_audio marvel_original_game_sound_instance marvel_original_boot_audio_messages marvel_original_product_audio_app marvel_stage01_product_paris_tick marvel_stage01_native_boot_runtime marvel_stage01_native_boot_registry marvel_stage01_native_boot_load_worker marvel_stage01_native_boot_input marvel_stage01_native_boot_audio_bridge marvel_stage01_native_boot_session marvel_stage01_native_logo_content marvel_stage01_native_logo_visual marvel_stage01_native_opening_video marvel_stage01_opening_video_proof_owner marvel_stage01_source_boot_context_manager marvel_stage01_product_global_services marvel_stage01_source_preload_worker marvel_stage01_product_title_input marvel_stage01_product_boot_renderer marvel_native_boot_texture_owner marvel_boot_raw_texture_content marvel_stage01_product_hero_preload_session marvel_product_character_pool_bridge marvel_product_character_setup marvel_product_boot_source_owner marvel_product_boot_worker_owner marvel_product_boot_overlays marvel_product_main_menu_init marvel_product_achievement_owner marvel_product_preload_leaves marvel_product_source_reflection_cache marvel_gameinfo_preload_plan marvel_gameinfo_hit_pool_owner marvel_fallen_hero_pool_owner marvel_stage01_native_menu_owner marvel_stage01_product_application_owner marvel_stage01_product_stage_frame marvel_stage01_source_story_frontend marvel_stage01_source_selection_panel marvel_stage01_source_selection_gate marvel_character_palette_owner marvel_cooked_animator_palette_source marvel_stage01_native_hero_class marvel_stage01_native_hero_rocket_bridge marvel_stage01_native_hero_subclass marvel_rocket_particle_pool_owner marvel_original_audio_product_preload marvel_stage01_repeat_reset_registry marvel_product_local_network marvel_product_local_services marvel_product_platform_controllers marvel_product_frontend_content_owner marvel_frontend_font_stream_owner marvel_frontend_raw_content_owner marvel_frontend_retained_anim_owner marvel_native_logo_texture marvel_native_paged_font marvel_native_paged_font_draw marvel_native_font_manager marvel_native_font_text_line marvel_original_localization marvel_native_controller_owner marvel_controller_source_paths marvel_native_menu_texture_owner marvel_original_audio_init_owner marvel_original_audio_description_source marvel_original_audio_identity_order marvel_original_audio_outer_tick marvel_original_audio_curve marvel_original_audio_layers marvel_original_audio_manager marvel_original_audio_parameter_owner marvel_original_audio_scalar_mix marvel_original_audio_scoped_music marvel_original_audio_scoped_sfx marvel_original_audio_smart_random marvel_original_audio_voice_curve marvel_original_frontend_audio_owner marvel_original_frontend_occurrence marvel_original_logo_order marvel_original_pcm_stream marvel_original_video_audio marvel_original_encounter_audio_runtime marvel_original_audio_encounter_projection marvel_stage01_source_frontend_flow marvel_stage01_source_controller_owner marvel_grab_menu_font_input marvel_paged_font_geometry marvel_native_original_ui_blend marvel_stage01_xbox_menu_input marvel_stage01_native_title_join marvel_stage01_source_gameplay_controller marvel_stage01_source_frontend_visual'''.split())
 if p.joint_draw:extra_names.update(('marvel_level01_joint_eager_draw','marvel_stage01_class_enemy_render'))
 if p.original_ctor:
  if not p.product_boot_compile:raise ValueError('original source constructor requires product native owners')
  if (obj/'marvel_data_load.obj').exists():raise ValueError('remove old diagnostic main object from the explicit constructor seed')
  extra_names.discard('marvel_data_load');names.discard('marvel_data_load')
  if p.original_context_prefix:
   extra_names.update('marvel_product_menu_dialog_owner marvel_product_menu_selection_owner marvel_product_menu_control_runtime marvel_product_menu_context_binding marvel_product_boot_overlay_runtime marvel_product_menu_presenter_owner marvel_original_boot_composition_root marvel_product_boot_render_root marvel_product_native_overlay_boot marvel_stage01_native_frontend_presenter marvel_native_ninepatch marvel_native_dialog_ordinary marvel_native_frontend_text marvel_native_action_markup marvel_product_native_preload_bindings marvel_product_preload_assembly marvel_product_boot_occurrence_root marvel_product_boot_context_tail_owner marvel_product_native_startinit_services marvel_product_native_main_state marvel_product_native_main_services marvel_product_native_achievement marvel_product_native_platform_input marvel_product_stage_data_runtime marvel_stage01_product_stage_challenges marvel_product_stage_save_read_owner marvel_source_save_progress_owner marvel_port_save_codec marvel_port_save_storage marvel_native_initial_player marvel_product_late_save_worker marvel_product_paris_runtime_owner'.split())
  if p.original_renderer_prefix or p.original_context_prefix:
   if (obj/'marvel_product_native_ctor_scope_main.obj').exists():raise ValueError('remove prior constructor-only main object from the explicit renderer prefix seed')
   names.discard('marvel_product_native_ctor_scope_main');names.discard('marvel_product_native_startup_main');names.discard('marvel_product_native_context_main');extra_names.add('marvel_product_native_context_main' if p.original_context_prefix else 'marvel_product_native_startup_main')
  else:extra_names.add('marvel_product_native_ctor_scope_main')
 if p.original_saving_source_prefix_regression:
  # Actual link dependency closure of existing common/runtime functions;
  # no future input or writer macro, no source writer module selected.
  extra_names.update(('marvel_original_title_producer','marvel_product_postboot_loader','marvel_product_postboot_registry','marvel_product_native_title_input','marvel_product_eula_popup_owner','marvel_product_eula_popup_native','marvel_stage01_product_stage_info_owner','cooked_animation_read'))
 if p.original_title_native_producer or p.future_original_physical_title_source_compile_only:
  extra_names.add('marvel_original_title_producer')
 if p.original_main_only_handoff or p.future_original_physical_title_source_compile_only:
  extra_names.update('marvel_product_postboot_root_binding marvel_product_postboot_loader marvel_product_postboot_registry marvel_product_native_title_input marvel_product_context_modal_owner marvel_product_eula_popup_owner marvel_product_eula_popup_native marvel_product_eula_popup_runtime marvel_product_popup_button_display'.split())
 if p.future_original_physical_title_source_compile_only:
  required_future=('marvel_product_retained_main_input_scope','marvel_product_retained_main_title_route','marvel_product_port_save_owner','marvel_original_title_producer','marvel_product_native_title_input','marvel_product_eula_popup_runtime','marvel_product_postboot_root_binding')
  extra_names.update(required_future)
  missing=[k for k in required_future if not (prod/(k+'.c')).exists() and not (exp/(k+'.c')).exists()]
  if missing:raise ValueError('missing exact selected future source modules '+','.join(missing))
 if p.future_prologue_source_compile_only:
  own=('marvel_product_main_story_switch','marvel_product_main_prologue_stage_lookup','marvel_product_stage_selection_store','marvel_product_prologue_switch_owner','marvel_product_prologue_cutscene_source','marvel_product_prologue_stage_request','marvel_product_prologue_stage_source')
  if any(not (prod/(k+'.c')).exists() for k in own):a.error('exact staged Prologue source owner required')
  extra_names.update(own)
 if p.future_prologue_roster_source_compile_only:
  own=('marvel_product_prologue_roster','marvel_product_prologue_player_start')
  if any(not (prod/(k+'.c')).exists() for k in own):a.error('exact original #184/#123/#616 source owners required')
  extra_names.update(own)
 if p.future_prologue_transport_source_compile_only:
  own=('marvel_product_prologue_packet10',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original Prologue Packet10 transport source owner required')
  extra_names.update(own)
 if p.future_prologue_physical_owners_compile_only:
  own=('marvel_product_enemy_grabber_source','marvel_breakable_spawner_source','marvel_product_prologue_distinct_actor',
       'marvel_product_prologue_layer','marvel_product_prologue_character_factory','marvel_product_prologue_texture',
       'marvel_product_prologue_camera','marvel_product_prologue_waypoint_spawn','marvel_original_gamecamera_movement',
       'marvel_prologue_collision_source','marvel_prologue_playfield_runtime','marvel_prologue_collision_manager',
       'marvel_prologue_character_body_domain','marvel_prologue_native_map_owner')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original Prologue physical owner ABI source dependencies required')
  extra_names.update(own)
 if p.future_prologue_scene_owners_compile_only:
  own=('marvel_product_scene_open_owner','marvel_prologue_scene_owner','marvel_product_prologue_camblock')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original Scene2d and CameraBlock source owner ABI dependencies required')
  extra_names.update(own)
 if p.future_prologue_content_lifecycle_compile_only:
  own=('marvel_prologue_named_content_file','marvel_prologue_scene_content_load','marvel_prologue_scene_lifecycle','marvel_product_prologue_rusher')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original Prologue content/lifecycle/EnemyRusher source ABI dependencies required')
  extra_names.update(own)
 if p.future_prologue_diagnostic_constructor_compile_only:
  own=('marvel_product_prologue_room_cutscene',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original Prologue room CutscenePlayer source ABI required')
  extra_names.update(own)
 if p.future_prologue_object_cache_compile_only:
  own=('marvel_source_object_cache',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact source typed ObjectCacheItem required')
  extra_names.update(own)
 if p.future_prologue_diagnostic_reader_compile_only:
  own=('marvel_prologue_diagnostic_reader','marvel_product_prologue_tutorial01')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact physical reader and Tutorial01 typed source required')
  extra_names.update(own)
 if p.future_prologue_texture_cache_compile_only:
  own=('marvel_prologue_texture_cache',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact nested source texture cache owner required')
  extra_names.update(own)
 if p.future_prologue_first_static_camera_compile_only:
  own=('marvel_prologue_first_static_backing','marvel_prologue_static_draw')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact first-static native backing and draw source required')
  extra_names.update(own)
 if p.future_prologue_cinematic_receivers_compile_only:
  own=('marvel_product_prologue_camera_cinematic','marvel_product_prologue_cinematic_receivers')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact actual cinematic source receivers required')
  extra_names.update(own)
 if p.future_prologue_raw_texture_source_compile_only:
  own=('marvel_prologue_raw_texture_source',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact actual nested raw texture source required')
  extra_names.update(own)
 if p.future_prologue_process_manifest_compile_only:
  own=('marvel_original_manifest_files',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original manifest static source required')
  extra_names.update(own)
 if p.future_prologue_game_settings_compile_only:
  own=('marvel_game_loaded_death_animation',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact original GameLoaded death source required')
  extra_names.update(own)
 if p.future_prologue_process_scene_root_compile_only:
  own=('marvel_prologue_process_scene_root',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('exact actual process Scene source owner required')
  extra_names.update(own)
 if p.future_prologue_global_pixel_row6_compile_only:
  own=('marvel_boot_global_texture2d','marvel_product_button_texture_source')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('actual global Texture2D source required')
  extra_names.update(own)
 if p.future_prologue_binary_readers_row7_compile_only:
  own=('marvel_original_binary_readers',)
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('actual original binary reader source required')
  extra_names.update(own)
 if p.future_prologue_priority_list_source_compile_only:
  own=('marvel_product_render_priority_source','marvel_prologue_camera_pass','marvel_source_fna_cache','marvel_original_main_gamemenu','marvel_original_effect_parameters','marvel_source_renderer_init_tail','marvel_source_graphics_resources','marvel_original_alpha_test_effect','marvel_recursive_menu_reader','marvel_prologue_diagnostic_rusher','marvel_enemy_ctor_settings','marvel_prologue_diagnostic_enemy_ctor','marvel_original_sprite_effect','marvel_source_sprite_batch','marvel_original_sprite_programs','marvel_original_alpha_programs','marvel_source_context_targets','marvel_saving_source_owner','marvel_warning_nine_source_owner','marvel_popup_warning_prefix_owner')
  if any(not (prod/(k+'.c')).exists() or not (prod/(k+'.h')).exists() for k in own):a.error('actual source priority manager/render list required')
  extra_names.update(own)
 for k in sorted(extra_names|names):
  if k in work:continue
  f=prod/(k+'.c')
  if (exp/(k+'.c')).exists():f=exp/(k+'.c')
  if f.exists():work[k]=(f,['-include',str(x/'compat/fs-wrap.h')] if k=='marvel_original_pcm_stream' else [])
 if p.camera_hero or p.full_room_draw or p.product_boot_compile:subprocess.run(['nxdk-cc',*flags,'-DXBOX','-DTMNX_TD_TARGET','-DTMNX_A8_DEPTH_EXPERIMENT','-DTMNX_RASTER_LANES','-DTMNX_SHADER_TABLE','-DTMNX_DEPTH_LANES','-c',str(x/'render/render.c'),'-o',str(obj/'render.obj')],check=True)
 if p.product_boot_compile:
  for k in (k for k in work if k.startswith(('marvel_stage01_native_boot','marvel_stage01_source_boot_context_manager','marvel_stage01_source_preload','marvel_product_local_network','marvel_product_','marvel_original_audio','marvel_original_frontend','marvel_original_pcm','marvel_original_logo','marvel_original_video','marvel_original_boot','marvel_original_product','marvel_original_game_sound','marvel_original_effect'))):
   f,extra=work[k];work[k]=(f,[*extra,'-D__XBOX__','-Wno-pragma-pack'])
  platform=[f for f in flags if f!='-D__3DS__']+['-O2','-DXBOX','-D__XBOX__','-Wno-pragma-pack']
  subprocess.run(['nxdk-cc',*platform,'-c',str(x/'sound/ndsp_xbox.c'),'-o',str(obj/'ndsp_xbox.obj')],check=True)
 if p.product_shell_compile:
  for k in (k for k in work if k.startswith(('marvel_stage01_product_','marvel_level01_product_'))):
   f,extra=work[k];work[k]=(f,[*extra,'-D__XBOX__','-Wno-pragma-pack'])
  platform=[f for f in flags if f!='-D__3DS__']+['-O2','-DXBOX','-D__XBOX__','-Wno-pragma-pack']
  for source,k,more in [(x/'src/xbox_fs.c','xbox_fs',[]),(x/'src/runtime.c','runtime',['-I'+str(n/'lib/usb/libusbohci/inc'),'-I'+str(n/'lib/usb/libusbohci_xbox'),'-DUSBH_USE_EXTERNAL_CONFIG="usbh_config_xbox.h"','-O1','-DTMNX_ADAPTIVE_SCANOUT'])]:
   subprocess.run(['nxdk-cc',*platform,*more,'-c',str(source),'-o',str(obj/(k+'.obj'))],check=True)
 obj.mkdir(parents=True,exist_ok=True)
 # Actual pinned SDK implementation, compiled separately with its existing
 # native compiler-atomic branch. Never modify the shared SDK or archive.
 sdk_atomic_obj=obj/'marvel_native_sdl_atomic_sdk.obj'
 if p.native_sdl_atomics:
  sdk_sdl=n/'lib/sdl/SDL2'; sdk_atomic_src=sdk_sdl/'src/atomic/SDL_atomic.c'
  if hashlib.sha256(sdk_atomic_src.read_bytes()).hexdigest()!='6f54a70806f6b565d726a048d4e247b7e21e8c5b841d65b9cd1a749e4cf52ac1':raise ValueError('unexpected original pinned SDK atomics source')
  subprocess.run(['nxdk-cc','-std=gnu11','-O2','-DXBOX','-D__XBOX__','-DHAVE_GCC_ATOMICS=1','-I'+str(sdk_sdl/'include'),'-c',str(sdk_atomic_src),'-o',str(sdk_atomic_obj)],check=True)
  # This explicit object defines the whole original SDL_atomic.c API;
  # archive resolution must not extract its fallback SDL_atomic.obj.
 elif sdk_atomic_obj.exists():raise ValueError('native atomics object from opt-in build in default object directory; use a clean default object seed')
 if p.original_normal_continuation:
  k='marvel_product_native_context_main'
  if k not in work:raise ValueError('normal source root missing')
  f,extra=work[k]
  if 'TMNX_MARVEL_NORMAL_BOOT_CONTINUE_VIDEO' not in f.read_text():raise ValueError('apply exact source continuation patch first')
  work[k]=(f,[*extra,'-DTMNX_MARVEL_NORMAL_BOOT_CONTINUE_VIDEO']+(['-DTMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC'] if p.future_prologue_process_scene_root_compile_only else [])+(['-DTMNX_MARVEL_STAGE_SAVE_PROGRESS_JOIN'] if p.original_stage_save_progress_join else [])+
      (['-DTMNX_MARVEL_MAIN_ONLY_HANDOFF_REGRESSION','-DTMNX_MARVEL_PRODUCT_TITLE_INPUT_BINDING','-DTMNX_MARVEL_PRODUCT_MODAL_SOURCE_BINDING'] if p.original_main_only_handoff else [])+
      (['-DTMNX_MARVEL_TITLE_PRODUCER_RECEIPT'] if p.original_title_native_producer else [])+
      (['-DTMNX_MARVEL_PASSIVE_MAIN_LIFETIME'] if p.original_passive_main_lifetime else [])+
      (['-DTMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION'] if p.original_saving_source_prefix_regression else [])+
      (['-DTMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE','-DTMNX_MARVEL_RETAINED_MAIN_INPUT_SCOPE_BINDING','-DTMNX_MARVEL_PRODUCT_TITLE_INPUT_BINDING','-DTMNX_MARVEL_PRODUCT_MODAL_SOURCE_BINDING','-DTMNX_MARVEL_NATIVE_PORT_SAVE_WRITER'] if p.future_original_physical_title_source_compile_only else []))
 if p.original_popup_warning_prefix_regression:
  k='marvel_popup_warning_prefix_owner'
  f,extra=work[k];work[k]=(f,[*extra,'-DTMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC'])
 def compile(item):
  k,(f,extra)=item
  # This mode changes the native root only; never reuse an object from the
  # other mode even if the private source file's mtime happens to match.
  if k!='marvel_product_native_context_main' and os.environ.get('MARVEL_RECOVERY_REUSE_VERIFIED')=='1' and (obj/(k+'.obj')).is_file() and (obj/(k+'.log')).is_file() and 'error:' not in (obj/(k+'.log')).read_text(errors='replace') and (obj/(k+'.obj')).stat().st_mtime>=f.stat().st_mtime:return k,0
  with (obj/(k+'.log')).open('w') as log:
   r=subprocess.run(['nxdk-cc',*flags,*extra,'-c',str(f),'-o',str(obj/(k+'.obj'))],stdout=log,stderr=log)
  return k,r.returncode
 with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
  bad=[k for k,c in pool.map(compile,sorted(work.items())) if c]
 print('Compiled',len(work)-len(bad),'of',len(work),'selected actual source objects;', 'failed:',bad,flush=True)
 if bad:raise SystemExit(2)
 if p.future_original_physical_title_source_compile_only:
  print('Future original physical-title source compile-only complete; no executable/link/package/guest. Runtime capability remains blocked.',flush=True)
  return
 # The same real linked product/publication boundaries; no fake launch provider.
 roots=['gameRunProductWithLevelAdmission','marvel_stage01_product_story_join','marvel_stage01_product_story_selection','marvel_stage01_product_camera_seed','marvel_ny_native_context_tick','marvel_ny_native_context_request','marvel_stage01_product_attack_attach','marvel_stage01_product_settings_attach','automount_d_drive','tmnx_copied_original_main','gameRunPartyWithLevelAdmission','marvel_stage01_room_owner_configure','marvel_stage01_room_hooks','marvel_stage01_room_admit_level','marvel_stage01_assemble_paired_native_level']
 if p.product_shell_compile:roots.extend(('marvel_stage01_product_story_launch_prepare','marvel_stage01_product_story_launch_run','marvel_stage01_product_room_session_configure','marvel_stage01_product_room_visuals_prepare','marvel_stage01_product_global_data_prepare','marvel_stage01_product_collision_prepare','marvel_stage01_product_collision_reset_visit','marvel_stage01_product_collision_body_tick','marvel_stage01_product_collision_attack_tick','marvel_stage01_product_runtime_authority_prepare','marvel_stage01_product_room_resources_configure','gameProductMountOriginalWithLevelAdmission','gameProductReadOriginalMount','gameProductRetireOriginalMount','marvel_stage01_product_stage_context_prepare','marvel_level01_product_frame_prepare','marvel_level01_product_frame_render'))
 if p.product_boot_compile:roots.extend(('marvel_stage01_native_boot_runtime_prepare','marvel_stage01_native_boot_runtime_start','marvel_stage01_native_boot_runtime_tick','marvel_product_global_services_prepare','marvel_product_local_network_prepare','marvel_product_local_services_prepare','marvel_product_platform_controller_prepare','marvel_original_audio_init_prepare','marvel_original_audio_init_worker','marvel_product_boot_renderer_prepare','marvel_product_boot_renderer_prefix','marvel_product_boot_renderer_tail','marvel_product_boot_renderer_context_targets','marvel_product_boot_renderer_begin_context','marvel_product_boot_renderer_present','marvel_product_hero_preload_prepare','marvel_product_hero_preload_run','marvel_product_hero_preload_finish_actual_setup','marvel_boot_raw_texture_prepare','marvel_product_boot_source_prepare','marvel_product_boot_source_start','marvel_product_boot_worker_owner_prepare','marvel_product_boot_overlays_context_init','marvel_product_main_menu_init','marvel_stage01_product_application_prepare','marvel_product_boot_render_registration_prepare','marvel_product_native_platform_ctor_prepare','marvel_product_settings_ctor_prepare','marvel_original_product_audio_prepare','marvel_product_global_provider_prepare','marvel_original_effect_bind_source_operands','marvel_product_process_ctor_prepare','marvel_product_process_ctor_bind_leaves','tmnxOriginalPreRendererInputScan','tmnxOriginalStorageStart'))
 if p.original_saving_source_prefix_regression:roots=['automount_d_drive','marvel_smoke_record'] # real main via CRT, no forced unrelated runtime roots
 libs=['libnxdk_automount_d','libpbkit','libSDL2','libzlib','libnxdk','libnxdk_hal','libwinapi','libpdclib','libxboxrt','libnxdk_net','nxdk_usb','winmm','libpng','libjpeg']
 library=[str(n/'lib'/f'{k}.lib') for k in libs]+[str(n/'lib/xboxkrnl/libxboxkrnl.lib')]
 objects=[str(z) for z in sorted(obj.glob('*.obj'))]
 subprocess.run(['nxdk-link','-errorlimit:0','-out:'+str(out.with_suffix('.exe')),'-map:'+str(out.with_suffix('.map')),'-opt:ref','-opt:icf','-entry:WinMainCRTStartup','-stack:524288',*['-include:_'+r for r in roots],*objects,*library],check=True)
 subprocess.run([str(n/'tools/cxbe/cxbe'),'-OUT:'+str(out.with_suffix('.xbe')),'-TITLE:Marvel Original Eager Class Batch',str(out.with_suffix('.exe'))],check=True)
if __name__=='__main__':main()
