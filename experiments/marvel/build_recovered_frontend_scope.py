#!/usr/bin/env python3
"""Compile exact staged source engine+source-owner diagnostic into native XBE.
Requires independently verified private staged source and already compiled
platform SDK objects from build_copied_marvel_resource_gate.sh. No asset
fetch, generated substitute, or Git write. Artifacts stay private."""
from pathlib import Path
import argparse,concurrent.futures,os,subprocess
def main():
 a=argparse.ArgumentParser()
 a.add_argument('--source-root',required=True);a.add_argument('--stage',required=True);a.add_argument('--objects',required=True);a.add_argument('--output',required=True)
 a.add_argument('--mvis-sha',required=True);a.add_argument('--mart-sha',required=True);a.add_argument('--joint',action='store_true');a.add_argument('--audio-catalog-sha');a.add_argument('--joint-draw',action='store_true');a.add_argument('--joint-expanded',choices=['102','187']);a.add_argument('--wave17',action='store_true');a.add_argument('--wave17-enemy-postreset',action='store_true');a.add_argument('--shared-master',action='store_true');a.add_argument('--boss',action='store_true')
 a.add_argument('--character',action='store_true');a.add_argument('--frontend-main',required=True);a.add_argument('--logo',action='store_true');a.add_argument('--video',action='store_true');a.add_argument('--video-pts',default='600');a.add_argument('--logo-index',choices=['0','1','2'],default='1');p=a.parse_args()
 root=Path(p.source_root);s=Path(p.stage);obj=Path(p.objects);out=Path(p.output);x=root/'xbox';n=Path(os.environ['NXDK_DIR']);exp=root/'experiments/marvel/owned-load-local';prod=s/'experiments/marvel'
 flags=['-std=gnu11','-ffunction-sections','-fdata-sections','-fno-fast-math','-O1','-D__3DS__','-DTMNX_XBOX','-DTMNX_LOCAL_COOP','-DZ_SOLO','-Werror=implicit-function-declaration'] 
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
  if p.joint_expanded!='187' and not p.boss:raise ValueError('shared21 requires actual all187 or Boss scope')
  flags+=['-DMARVEL_JOINT_SHARED_MASTER_BUILD']
 if p.boss:
  if not p.joint or not p.shared_master:raise ValueError('Boss scope requires joint and shared master')
  flags+=['-DMARVEL_JOINT_BOSS_GATE_BUILD','-DMARVEL_JOINT_EAGER_EXPANDED_BUILD']
 if p.joint_draw:
  if not p.joint:raise ValueError('joint draw requires joint source class lifecycle')
  flags+=['-DMARVEL_JOINT_EAGER_DRAW_BUILD']
 flags+=['-DMARVEL_FRONTEND_SCOPE_ART_SHA="'+('beb54e6b5d6c0d072e4b6bf4af597eeee01f284a9d0189e1f944b4d3ca9544c8' if p.character else 'd91773d5e1e8102473f1c0f390610839726099a7974ffd7ce1bb3e48d2283999')+'"']
 if p.logo:
  if p.character:raise ValueError('Logo and Character visual scopes are distinct')
  flags+=['-DMARVEL_LOGO_VISUAL_INDEX='+p.logo_index]
 if p.video:
  if p.character or p.logo:raise ValueError('Video art scope distinct')
  if not p.video_pts.isdecimal():raise ValueError('source video tick must be a nonnegative integer')
  flags+=['-DMARVEL_VIDEO_ART_SCOPE_ONLY','-DMARVEL_VIDEO_SCOPE_PTS='+p.video_pts+'u']
 if p.character:flags+=['-DMARVEL_FRONTEND_SCOPE_CHARACTER_BUILD=1','-DMARVEL_FRONTEND_SCOPE_PREPARE_TRACE=1']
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
 if p.joint_expanded or p.wave17 or p.boss:extra_names.add('marvel_native_memory_snapshot')
 if p.joint:extra_names.update(('marvel_level01_shared_material_owner','marvel_retained_visual_view'))
 if p.wave17:extra_names.update(('marvel_stage01_joint_wave17_scope','marvel_stage01_class_wave17_owner','marvel_stage01_class_cinematic_assets','marvel_stage01_class_cinematic_runtime','marvel_stage01_class_cinematic_batch','marvel_stage01_native_cinematic_writer','marvel_stage01_hero_class_load_preflight','marvel_stage01_hero_class_inputs','marvel_stage01_hero_class_proof'))
 if p.boss:extra_names.update(('marvel_stage01_joint_boss_scope','marvel_stage01_boss_eager_runtime','marvel_stage01_instanced_pool_runtime','marvel_stage01_class_cinematic_actual_owners','marvel_stage01_boss_audio_parameter_bridge','marvel_original_audio_parameter_owner','marvel_stage01_hero_class_load_preflight','marvel_stage01_hero_class_inputs','marvel_stage01_hero_class_proof'))
 if p.joint_draw:extra_names.update(('marvel_level01_joint_eager_draw','marvel_stage01_class_enemy_render'))
 extra_names.update('marvel_stage01_frontend_scope_data_owner marvel_stage01_frontend_scope_disc_owner marvel_stage01_frontend_scope_native_frame marvel_stage01_frontend_scope_display marvel_stage01_source_save_owner marvel_stage01_source_input_registry marvel_stage01_source_menu marvel_stage01_source_default_menu_visual marvel_stage01_source_hero_grid_scope marvel_stage01_native_menu_owner marvel_stage01_native_frontend_presenter marvel_stage01_native_hero_grid_art marvel_stage01_frontend_render_scope marvel_stage01_source_frontend_visual marvel_stage01_mission_map_view marvel_stage_data_catalog_owner marvel_paged_font_geometry marvel_native_paged_font marvel_native_paged_font_draw marvel_native_font_manager marvel_native_font_text_line marvel_native_dialog_ordinary marvel_native_frontend_text marvel_native_action_markup marvel_native_controller_owner marvel_controller_source_paths marvel_native_menu_texture_owner marvel_native_ninepatch marvel_native_original_ui_blend marvel_original_localization marvel_frontend_retained_anim_owner marvel_frontend_font_stream_owner marvel_frontend_raw_content_owner marvel_frontend_display_content_owner marvel_native_font_frame_pin marvel_grab_menu_font_input marvel_level01_class_draw_receipts'.split())
 if p.logo:extra_names.update(('marvel_stage01_native_logo_content','marvel_stage01_native_logo_visual','marvel_stage01_source_boot_frontend','marvel_native_logo_texture'))
 if p.video:extra_names.update(('marvel_stage01_native_opening_video','marvel_stage01_opening_video_proof_owner','marvel_stage01_source_boot_frontend'))
 for k in sorted(extra_names|names):
  if k in work:continue
  f=prod/(k+'.c')
  if (exp/(k+'.c')).exists():f=exp/(k+'.c')
  if f.exists():work[k]=(f,['-include',str(x/'compat/fs-wrap.h')] if k=='marvel_original_pcm_stream' else [])
 platform=[f for f in flags if f!='-D__3DS__']+['-O2','-DXBOX']
 for source,k,more in [(x/'src/xbox_fs.c','xbox_fs',[]),(x/'src/runtime.c','runtime',['-I'+str(n/'lib/usb/libusbohci/inc'),'-I'+str(n/'lib/usb/libusbohci_xbox'),'-DUSBH_USE_EXTERNAL_CONFIG="usbh_config_xbox.h"','-O1','-DTMNX_ADAPTIVE_SCANOUT']),(x/'render/render.c','render',['-D__3DS__','-O1','-DTMNX_TD_TARGET','-DTMNX_A8_DEPTH_EXPERIMENT','-DTMNX_RASTER_LANES','-DTMNX_SHADER_TABLE','-DTMNX_DEPTH_LANES'])]:
  subprocess.run(['nxdk-cc',*platform,*more,'-c',str(source),'-o',str(obj/(k+'.obj'))],check=True)
 work['marvel_data_load']=(Path(p.frontend_main),[])
 obj.mkdir(parents=True,exist_ok=True)
 def compile(item):
  k,(f,extra)=item
  with (obj/(k+'.log')).open('w') as log:
   r=subprocess.run(['nxdk-cc',*flags,*extra,'-c',str(f),'-o',str(obj/(k+'.obj'))],stdout=log,stderr=log)
  return k,r.returncode
 with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
  bad=[k for k,c in pool.map(compile,sorted(work.items())) if c]
 print('Compiled',len(work)-len(bad),'of',len(work),'selected actual source objects;', 'failed:',bad,flush=True)
 if bad:raise SystemExit(2)
 # The same real linked product/publication boundaries; no fake launch provider.
 roots=['automount_d_drive']
 libs=['libnxdk_automount_d','libpbkit','libSDL2','libzlib','libnxdk','libnxdk_hal','libwinapi','libpdclib','libxboxrt','libnxdk_net','nxdk_usb','winmm','libpng','libjpeg']
 library=[str(n/'lib'/f'{k}.lib') for k in libs]+[str(n/'lib/xboxkrnl/libxboxkrnl.lib')]
 objects=[str(z) for z in sorted(obj.glob('*.obj'))]
 subprocess.run(['nxdk-link','-out:'+str(out.with_suffix('.exe')),'-map:'+str(out.with_suffix('.map')),'-opt:ref','-opt:icf','-entry:WinMainCRTStartup','-stack:524288',*['-include:_'+r for r in roots],*objects,*library],check=True)
 subprocess.run([str(n/'tools/cxbe/cxbe'),'-OUT:'+str(out.with_suffix('.xbe')),'-TITLE:Marvel Original Eager Class Batch',str(out.with_suffix('.exe'))],check=True)
if __name__=='__main__':main()
