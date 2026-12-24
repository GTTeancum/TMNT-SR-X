#include "marvel_product_main_menu_init.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#define U8(r,g,b,a) ((uint32_t)(r)|((uint32_t)(g)<<8)|((uint32_t)(b)<<16)|((uint32_t)(a)<<24))
static bool fail(MarvelProductMainMenuInit*m){if(m)m->failed=true;return false;}
static bool live(const MarvelProductMainMenuInit*m){return m&&m->prepared&&!m->failed&&m->tree&&m->tree->live&&!m->tree->failed&&m->ops&&m->ops->owns_actual_context(m->ops->ctx,m->context,m->tree);}
static MarvelNativeMenuControl *named(MarvelProductMainMenuInit*m,const char*n,const char*type){
 MarvelNativeMenuControl*r=0;
 for(size_t i=0;i<m->tree->count;i++)if(marvel_cooked_string_equals(m->tree->node[i].source->base.name,n)){
    if(r||!marvel_cooked_string_equals(m->tree->node[i].source->base.reader_name,type))return 0;r=m->tree->node+i;
 }return r;
}
#define T(n) "ParisSerializer." #n "ReadWriter"
static bool hide(MarvelProductMainMenuInit*m,const char*n,const char*t){MarvelNativeMenuControl*r=named(m,n,t);if(!r)return false;r->visible=false;return true;}
static MarvelProductMainMenuItem *item(MarvelProductMainMenuInit*m,uint64_t control,const char*loc,unsigned ordinal,MarvelProductSelectionKind type){
 if(m->count>=MARVEL_MAIN_DYNAMIC_ITEMS||*m->serial==UINT64_MAX||!control||!loc)return 0;
 MarvelProductMainMenuItem*i=m->items+m->count++;
 *i=(MarvelProductMainMenuItem){.id=++*m->serial,.control=control,.loc=loc,.source_index=ordinal,.type=type,.enabled=true,.values_wrap=true,.width=type==MARVEL_MAIN_OPTION_ITEM?340:0};return i;
}
static bool choice(MarvelProductMainMenuItem*i,const char*loc,const char*raw){
 if(!i||i->value_count>=MARVEL_MAIN_OPTIONS_VALUES||(!loc&&!raw))return false;
 MarvelProductMenuOptionValue*v=i->choices+i->value_count++;
 v->loc=loc;if(raw){int n=snprintf(v->raw,sizeof v->raw,"%s",raw);if(n<0||(size_t)n>=sizeof v->raw)return false;}return true;
}
static bool options(MarvelProductMainMenuInit*m){
 const MarvelProductMainMenuInitOps*o=m->ops;MarvelProductMainMenuSettings*s=&m->settings;
 if(!o->read_actual_option_state(o->ctx,s)||s->language_count!=13||s->language>=13||s->filter>2||s->display_mode>2||
    s->display_width<1||s->display_height<1||!isfinite(s->game_width)||!isfinite(s->game_height)||!isfinite(s->game_scale)||
    s->game_width<=0||s->game_height<=0||s->game_scale<1)return false;
 for(unsigned i=0;i<4;i++)if(!isfinite(s->volume[i])||s->volume[i]<0||s->volume[i]>1)return false;
 const char*keys[]={"mnuLanguage","optnMasterVolume","mnuMusicVolume","mnuSoundVolume","mnuVoiceOverVolume","mnuSubtitles","mnuVibration","optnShakingEffects","optnDamageNumbers","optnDisplayFilter","mnuWindowMode","mnuResolution","mnuVSync","mnuCustomizeControls","mnuResetToDefaults","mnuResetHeroProgression","optReviewEULA"};
 MarvelProductMainMenuItem*rows[17];
 for(unsigned j=0;j<17;j++){rows[j]=item(m,m->options_selection->id,keys[j],j,j<14?MARVEL_MAIN_OPTION_ITEM:MARVEL_MAIN_TEXT_ITEM);if(!rows[j])return false;rows[j]->callback=j+1;rows[j]->select_callback=j>=13;++m->options_count;}
 for(unsigned j=0;j<13;j++){const char*n=0;if(!o->read_actual_language_name(o->ctx,j,&n)||!n||!choice(rows[0],0,n))return false;}rows[0]->value=s->language;
 for(unsigned v=0;v<=100;v+=5){char raw[8];snprintf(raw,sizeof raw,"%u",v);for(unsigned j=1;j<=4;j++)if(!choice(rows[j],0,raw))return false;}
 for(unsigned j=1;j<=4;j++){rows[j]->value=(unsigned)ceilf(s->volume[j-1]*100.f)/5;rows[j]->values_wrap=false;}
 const bool flags[]={s->subtitles,s->vibration,s->shaking,s->damage_numbers};
 for(unsigned j=5;j<=8;j++){if(!choice(rows[j],"mnuOn",0)||!choice(rows[j],"mnuOff",0))return false;rows[j]->value=!flags[j-5];}
 if(!choice(rows[9],"mnuOff",0)||!choice(rows[9],"optnDisplayFilterCRT",0)||!choice(rows[9],"optnDisplayFilterCRTCurve",0))return false;
 rows[9]->value=s->filter;
 if(!choice(rows[10],"mnuWindowed",0)||!choice(rows[10],"mnuBorderlessFullscreen",0)||!choice(rows[10],"mnuExclusiveFullscreen",0))return false;
 rows[10]->value=s->display_mode;rows[10]->tag=rows[11]->id;
 unsigned wi=(unsigned)(s->display_width/s->game_width),he=(unsigned)(s->display_height/s->game_height),n=wi<he?wi:he;
 if(!n||n>MARVEL_MAIN_OPTIONS_VALUES)return false;
 for(unsigned j=1;j<=n;j++){char raw[32];int k=snprintf(raw,sizeof raw,"%.9gx%.9g",(double)(s->game_width*j),(double)(s->game_height*j));if(k<=0||(size_t)k>=sizeof raw||!choice(rows[11],0,raw))return false;}
 float scale=fminf(fmaxf(s->game_scale,1),(float)n);rows[11]->value=(unsigned)scale-1;rows[11]->enabled=s->display_mode==0;
 if(!choice(rows[12],"mnuOn",0)||!choice(rows[12],"mnuOff",0))return false;rows[12]->value=!s->vsync;
 return true;
}
bool marvel_product_main_menu_init(MarvelProductMainMenuInit*m,const MarvelProductMainMenuInitOps*o,uint64_t context,MarvelNativeMenuTree*t,uint64_t*serial){
 if(!m||m->prepared||m->failed||!o||!context||!t||!t->live||!t->typed||!serial||!marvel_cooked_string_equals(t->typed->key,"Menu\\Project\\MainMenu")||
    !o->owns_actual_context||!o->owns_menu_context_init||!o->disable_game_creation||!o->load_arrow_texture||!o->owns_arrow_texture||
    !o->read_actual_option_state||!o->read_actual_language_name||!o->owns_actual_selection_style||!o->owns_button_display_style||
    !o->menu_context_reset||!o->read_main_save_state||!o->read_actual_version_text||!o->set_version_text||!o->set_fade_color||!o->set_press_colors)return false;
 *m=(MarvelProductMainMenuInit){.ops=o,.tree=t,.context=context,.serial=serial,.prepared=true};
 if(!live(m)||!o->owns_menu_context_init(o->ctx,context,t)||!o->disable_game_creation(o->ctx,context,true))return fail(m);
 m->style=(MarvelProductMainMenuStyle){"Groundhog",U8(247,211,7,255),U8(247,211,7,255),U8(147,147,147,255),U8(0,0,0,255),0,1,2};
 if(!o->owns_actual_selection_style(o->ctx,&m->style))return fail(m);
 m->title=named(m,"TitleScreen",T(AnimatedObjectControl));m->press=named(m,"PressAnyButton",T(MenuTextControl));m->main_group=named(m,"MainMenuGroup",T(GroupControl));
 m->main_selection=named(m,"MainMenuSelection",T(GameSelectionMenuControl));m->story_selection=named(m,"StoryMenuSelection",T(GameSelectionMenuControl));
 m->extras_selection=named(m,"ExtrasMenuSelection",T(GameSelectionMenuControl));m->options_selection=named(m,"OptionsSelection",T(GameSelectionMenuControl));
 m->fade=named(m,"Fade",T(ColoredBoxControl));m->version=named(m,"VersionNumber",T(FloatTextControl));m->right_panel=named(m,"RightPanel",T(AnimatedObjectControl));
 if(!m->title||!m->press||!m->main_group||!m->main_selection||!m->story_selection||!m->extras_selection||!m->options_selection||!m->fade||!m->version||!m->right_panel)return fail(m);
 m->title->visible=false;m->right_panel->visible=false;
 /* Original named dialog and background types are exact actual source nodes;
  * generic backgrounds are verified by unique tree membership, no substitute. */
 const char*dialogs[]={"MainSectionDescription","RightPanelDescription"};
 for(unsigned j=0;j<2;j++)if(!named(m,dialogs[j],T(DialogControl)))return fail(m);
 const char*bg[]={"MainSectionDescriptionBG","RightPanelDescriptionBG"};
 for(unsigned j=0;j<2;j++){MarvelNativeMenuControl*r=0;for(size_t i=0;i<t->count;i++)if(marvel_cooked_string_equals(t->node[i].source->base.name,bg[j])){if(r)return fail(m);r=t->node+i;}if(!r)return fail(m);r->visible=false;}
 if(!o->set_fade_color(o->ctx,m->fade->id,0)||!hide(m,"ExtrasGroup",T(GroupControl))||!hide(m,"OptionsGroup",T(GroupControl))||!hide(m,"StoryMenuGroup",T(GroupControl)))return fail(m);
 const char*main[]={"mnuStory","mnuArcade","mnuExtras","mnuOptions","mnuHowToPlay","mnuExit"},*story[]={"mnuContinue","mnuNewGame"},*extras[]={"mnuHeroLab","mnuCosmicVault","mnuCorpsFiles","mnuAchievements","mnuCredits"};
 for(unsigned j=0;j<6;j++){MarvelProductMainMenuItem*r=item(m,m->main_selection->id,main[j],j,j==2?MARVEL_MAIN_NOTIFICATION_ITEM:MARVEL_MAIN_TEXT_ITEM);if(!r)return fail(m);++m->main_count;}
 for(unsigned j=0;j<2;j++){if(!item(m,m->story_selection->id,story[j],j,MARVEL_MAIN_TEXT_ITEM))return fail(m);++m->story_count;}
 for(unsigned j=0;j<5;j++){if(!item(m,m->extras_selection->id,extras[j],j,j==1||j==2?MARVEL_MAIN_NOTIFICATION_ITEM:MARVEL_MAIN_TEXT_ITEM))return fail(m);++m->extras_count;}
 const char*arrow[]={"HUD\\ArrowLeft","HUD\\ArrowRight"};
 for(unsigned j=0;j<2;j++)if(!o->load_arrow_texture(o->ctx,context,arrow[j],m->arrow+j)||!m->arrow[j]||!o->owns_arrow_texture(o->ctx,context,arrow[j],m->arrow[j]))return fail(m);
 if(!options(m)||!hide(m,"ControlsGroup",T(GroupControl))||!named(m,"ControlsSelection",T(GameSelectionMenuControl)))return fail(m);
 MarvelNativeMenuControl*parent=marvel_native_menu_control(t,m->options_selection->parent);if(!parent)return fail(m);parent->visible=false;m->items[4].hidden=true;
 if(!o->owns_button_display_style(o->ctx,context,"PommeTilt",U8(255,255,255,255),U8(0,0,0,255),0,0,1,2))return fail(m);
 m->initialized=true;return true;
}
static float alpha(float timer){double v=cos((double)(timer*4.f))*.5+(double).6f;v=fmin(fmax(v,0),1);return (float)(floor(v*32+.5)/32.);}
bool marvel_product_main_menu_reset_title(MarvelProductMainMenuInit*m){
 if(!live(m)||!m->initialized||m->reset||!m->ops->menu_context_reset(m->ops->ctx,m->context,m->tree)||!m->ops->set_fade_color(m->ops->ctx,m->fade->id,0))return fail(m);
 const char*version=0;unsigned source_state=0;
 if(!hide(m,"OptionsGroup",T(GroupControl))||!m->ops->read_actual_version_text(m->ops->ctx,&version)||!version||!m->ops->set_version_text(m->ops->ctx,m->version->id,version)||
    !m->ops->read_main_save_state(m->ops->ctx,&source_state)||source_state!=255)return fail(m);
 /* Original MainMenu.Reset fresh state255 -> FSM.SetState(1) and actual
  * StateTitleScreen entry. Existing prior menu routes remain unsupported. */
 m->reset=true;m->title->visible=true;m->main_group->visible=false;m->press->visible=true;m->title_timer=0;
 if(!m->ops->set_press_colors(m->ops->ctx,m->press->id,alpha(0),alpha(0)))return fail(m);
 m->title_entered=true;return true;
}
bool marvel_product_main_menu_title_visual_tick(MarvelProductMainMenuInit*m,float dt,bool*allow_input){
 if(!live(m)||!m->title_entered||!allow_input||!isfinite(dt)||dt<0||
    !m->ops->set_press_colors(m->ops->ctx,m->press->id,alpha(m->title_timer),1))return fail(m);
 *allow_input=!m->delay_tick;if(m->delay_tick)m->delay_tick=false;else m->title_timer+=dt;return true;
}
bool marvel_product_main_menu_title_press_visual(MarvelProductMainMenuInit*m){
 if(!live(m)||!m->title_entered||!m->ops->set_press_colors(m->ops->ctx,m->press->id,1,1))return fail(m);m->press->visible=true;return true;
}
bool marvel_product_main_menu_init_owns(const MarvelProductMainMenuInit*m){
 return live(m)&&m->initialized&&m->reset&&m->title_entered&&m->count==30&&m->main_count==6&&m->story_count==2&&m->extras_count==5&&m->options_count==17&&m->items[4].hidden&&
  m->ops->owns_arrow_texture(m->ops->ctx,m->context,"HUD\\ArrowLeft",m->arrow[0])&&m->ops->owns_arrow_texture(m->ops->ctx,m->context,"HUD\\ArrowRight",m->arrow[1]);
}
