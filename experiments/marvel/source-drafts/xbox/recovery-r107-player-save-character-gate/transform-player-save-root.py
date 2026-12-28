#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'volatile uint32_t marvel_smoke_record[976];','#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION\nvolatile uint32_t marvel_smoke_record[1088];\n#else\nvolatile uint32_t marvel_smoke_record[976];\n#endif')
s=one(s,'bool title_editor_returned,title_player_captured;','''bool title_editor_returned,title_player_captured;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 bool player_init_editor,character_probe_live,character_first_exists,character_prefix_captured;
 unsigned player_init_max_reads;uint64_t player_init_save_system;uint32_t player_init_save_type;
 char character_first_filename[192];size_t character_first_count,character_first_extent;
#endif''')
s=one(s,'''/* Actual unsupported #10290 source authority, no PlayerManager return. */
 return false;''','''/* Actual #10290 reached source boundary. In the successor allow real
    original PlayerManager ctor and first SaveGame/nested CharacterManager. */
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 return true;
#else
 return false;
#endif''') if '/* Actual unsupported #10290 source authority, no PlayerManager return. */' in s else one(s,'''/* Actual #10290 source occurrence, prepared provider but its nested
    CharacterInfo typed source authority is unadmitted in this scope.
    Stop before singleton allocation; no PlayerManager return. */
 return false;''','''/* Actual #10290 reached source boundary. In the successor allow real
    original PlayerManager ctor and first SaveGame/nested CharacterManager. */
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 return true;
#else
 return false;
#endif''')
s=one(s,'w[56]=dlg->done;w[57]=a->player_saves.prepared;w[58]=!a->player_saves.registered;w[59]=!a->singletons.character;a->title_player_captured=true;w[0]=100;', 'w[56]=dlg->done;w[57]=a->player_saves.prepared;w[58]=!a->player_saves.registered;w[59]=!a->singletons.character;a->title_player_captured=true;w[0]=100;')
anchor='\n#endif\n\n#endif\n\n#endif\n\nstatic bool saving_root_object'
s=one(s,anchor,'\n'+(d/'player-save-root-gate.c.inc').read_text()+anchor)
s=one(s,'a->process_ops.owns_actual_info_texture=popup_info_root_object;','a->process_ops.owns_actual_info_texture=popup_info_root_object;\n#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION\n a->process_ops.owns_actual_character_first_probe=character_prefix_manifest_owner;\n#endif')
s=one(s,'.resolve_template_identity=later_template,.read_source_dlc_unlocked=later_dlc,.owns_stage_selection=later_stage};','''.resolve_template_identity=later_template,.read_source_dlc_unlocked=later_dlc,.owns_stage_selection=later_stage
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 ,.first_character_fileexists=character_prefix_fileexists,.first_character_source_gate=character_prefix_gate
#endif
 };''')
s=one(s,'a->player_save_ops=(MarvelProductPlayerSaveRegistryOps){a,save_manager_init,save_ctor,save_register,save_registered,later_save_request_visit,later_save_missing_visit,link_manager,owns_manager_links};','''a->player_save_ops=(MarvelProductPlayerSaveRegistryOps){a,save_manager_init,save_ctor,save_register,save_registered,later_save_request_visit,later_save_missing_visit,link_manager,owns_manager_links
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 ,character_prefix_editor,character_prefix_max_players,character_prefix_save_system
#endif
 };''')
s=one(s,'marvel_smoke_record[2]=0x50545031u; /* PTP1 actual TitleText controller before PlayerManager */','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 marvel_smoke_record[2]=0x50435031u; /* PCP1 actual Player/Save ctor before CharacterInfo */
#else
 marvel_smoke_record[2]=0x50545031u; /* PTP1 actual TitleText controller before PlayerManager */
#endif''')
s=one(s,'a->title_editor_returned&&a->title_player_captured&&marvel_smoke_record[896]==100&&!a->popup_warning.blocked_titletext&&','''a->title_editor_returned&&a->title_player_captured&&marvel_smoke_record[896]==100&&!a->popup_warning.blocked_titletext&&
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
      a->character_prefix_captured&&marvel_smoke_record[976]==100&&a->singletons.player&&a->singletons.character&&
      !a->globals.character_singleton&&!a->data.characters_loaded&&!a->data.players_ready&&!a->player_saves.registered&&
#endif''')
s=one(s,'marvel_smoke_record[970]=(uint32_t)a->singletons.character;','''marvel_smoke_record[970]=(uint32_t)a->singletons.character;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
  marvel_smoke_record[1056]=a->character_prefix_captured;
  marvel_smoke_record[1057]=a->character_first_exists;
  marvel_smoke_record[1058]=(uint32_t)a->singletons.player;
  marvel_smoke_record[1059]=(uint32_t)a->singletons.character;
  marvel_smoke_record[1060]=(uint32_t)a->globals.character_singleton;
  marvel_smoke_record[1061]=a->data.players_constructed;
  marvel_smoke_record[1062]=a->data.players_ready;
  marvel_smoke_record[1063]=a->data.characters_loaded;
  marvel_smoke_record[1064]=(uint32_t)a->data.save.save.id;
  marvel_smoke_record[1065]=a->data.save.source_ctor_complete;
  marvel_smoke_record[1066]=a->player_saves.registered;
  marvel_smoke_record[1067]=a->initial.player_count;
  marvel_smoke_record[1068]=(uint32_t)a->data.character_count;
  marvel_smoke_record[1069]=a->data.inventory_complete;
#endif''')
a.write_text(s)
a=q/'build.py';s=a.read_text()
s=one(s,"a.add_argument('--original-titletext-controller-prefix-regression',action='store_true',help='actual original TitleText DefaultController before unsupported PlayerManager source getter, no input/write')","a.add_argument('--original-titletext-controller-prefix-regression',action='store_true',help='actual original TitleText DefaultController before unsupported PlayerManager source getter, no input/write')\n a.add_argument('--original-player-save-character-prefix-regression',action='store_true',help='actual original PlayerManager SaveGame ctor before first typed CharacterInfo source read, no input/write')")
s=one(s,'p=a.parse_args()','p=a.parse_args()\n if p.original_player_save_character_prefix_regression and not p.original_titletext_controller_prefix_regression:a.error("Player Save prefix requires actual TitleText controller predecessor")')
s=one(s,"if p.original_titletext_controller_prefix_regression:flags+=['-DTMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION']","if p.original_titletext_controller_prefix_regression:flags+=['-DTMNX_MARVEL_TITLETEXT_CONTROLLER_PREFIX_REGRESSION']\n if p.original_player_save_character_prefix_regression:flags+=['-DTMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION']")
a.write_text(s)
