#include "marvel_stage01_popup_native_draw.h"
#include "render.h"
#include "marvel_stage01_popup_selection_geometry.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k){return marvel_cooked_frontend_field(n->typed,n->ordinal,k);}
static void progress(MarvelPopupNativeDraw*d,unsigned x){if(d->guest_progress)*d->guest_progress=x;}
static MarvelNativeMenuControl*named(MarvelPopupNativeDraw*d,const char*n){for(size_t i=0;i<d->tree.count;i++)if(marvel_cooked_string_equals(d->tree.node[i].source->base.name,n))return d->tree.node+i;return NULL;}
static bool color(const MarvelFrontendField*f,uint32_t*out){if(!f||f->kind!=MARVEL_FRONTEND_RGBA||!out)return false;const uint8_t*c=f->value.color.rgba;*out=C2D_Color32(c[0],c[1],c[2],c[3]);return true;}
static bool source_depth(MarvelPopupNativeDraw*d,const MarvelNativeMenuControl*n,float*out){return d->title->ops.resolve_depth(d->title->ops.ctx,n->source->base.render_priority,out);}
static MarvelNativePagedFont*live_font(void*v,MarvelCookedBytes id){return marvel_stage01_title_content_font(v,id);}
static bool project(MarvelPopupNativeDraw*d,MarvelTitleContentOwner*c){
 progress(d,11);if(!marvel_stage01_title_content_read_cooked(c,B("Menu/Project/Popup"),65536,&d->source))return false;
 progress(d,12);
 d->typed=(MarvelFrontendMenu){.nodes=calloc(128,sizeof *d->typed.nodes),.fields=calloc(4096,sizeof*d->typed.fields),.capacity=128,.field_capacity=4096};
 if(!d->typed.nodes||!d->typed.fields||!marvel_cooked_frontend_menu_read(B("Menu\\Project\\Popup"),d->source,&d->typed)||!marvel_stage01_title_content_owns(c,d->typed.key,d->source,c->generation)||d->typed.count!=7)return false;
 progress(d,13);d->serial=d->title->serial;
 d->tree=(MarvelNativeMenuTree){.id=++d->serial,.content_owner=c->generation,.typed=&d->typed,.count=d->typed.count,.live=true};
 for(size_t i=0;i<d->typed.count;i++){
  const MarvelFrontendNode*n=d->typed.nodes+i;if(n->parent!=SIZE_MAX&&n->parent>=i)return false;
  d->tree.node[i]=(MarvelNativeMenuControl){.id=++d->serial,.parent=n->parent==SIZE_MAX?0:d->tree.node[n->parent].id,.menu=d->tree.id,.source=n,.typed=&d->typed,.ordinal=i,.x=n->base.x,.y=n->base.y,.z=n->base.z,.visible=n->base.starts_active,.live=true};
 }
 return true;
}
static bool init_cursor(MarvelPopupNativeDraw*d,MarvelNativeMenuControl*n){
 const MarvelFrontendField*a=field(n,"CursorAnim"),*clip=field(n,"CursorAnimID");
 if(!a||a->kind!=MARVEL_FRONTEND_STRING||!clip||clip->kind!=MARVEL_FRONTEND_ANIMATION||!clip->value.text.size||clip->value.text.size>=128)return false;
 MarvelTitleContentOwner*c=d->title->content;
 if(!marvel_frontend_retained_anim_acquire(&c->frontend_assets,a->value.text,(MarvelCookedBytes){0},0,&d->cursor_lease)||!marvel_frontend_retained_anim_owns(&c->frontend_assets,a->value.text,&d->cursor_lease))return false;
 char name[128];memcpy(name,clip->value.text.data,clip->value.text.size);name[clip->value.text.size]=0;
 animatorInit(&d->cursor,d->cursor_lease.view);int i=animFind(d->cursor_lease.view,name);
 if(i<0||!animatorRequireMarvelClip(&d->cursor,(unsigned)i)||!animLoadRequiredVariantClip(d->cursor_lease.view,(unsigned)i,d->cursor_lease.texture_variant))return false;
 animatorSetAnim(&d->cursor,i);return true;
}
static bool draw_selection(MarvelPopupNativeDraw*d,MarvelNativeMenuControl*child,float depth){
 MarvelNativePagedFont*f=live_font(d->title->content,B("Groundhog"));if(!f)return false;
 MarvelSourcePopupSelectionMeasure measure[2];
 for(unsigned i=0;i<2;i++){
  MarvelCookedBytes s=d->popup.visual.options[i];uint8_t upper[256];if(!s.size||s.size>sizeof upper)return false;
  for(size_t k=0;k<s.size;k++){uint8_t ch=s.data[k];if(ch>=128)return false;upper[k]=(ch>='a'&&ch<='z')?(uint8_t)(ch-32):ch;}
  MarvelNativeFontLineMeasure m;if(!marvel_native_font_measure_line(f,(MarvelCookedBytes){upper,s.size},false,false,&m))return false;
  measure[i]=(MarvelSourcePopupSelectionMeasure){m.width,m.height};
 }
 MarvelSourcePopupSelectionGeometry g;
 /* Actual visual source initial focus only; never execute Confirm. */
 if(!marvel_source_popup_selection_geometry(&d->popup.visual,measure,true,&g)||!g.visible||!g.draw_arrow_over)return false;
 float child_depth;if(!source_depth(d,child,&child_depth)||!marvel_native_popup_draw_ninepatch(&d->popup,child,g.cursor_x,g.cursor_y,child_depth))return false;d->drawn_boxes++;progress(d,28);
 for(unsigned i=0;i<2;i++){if(!marvel_native_popup_draw_label(&d->popup,d->popup.visual.options[i],g.label_x[i],g.label_y[i],depth,2,false))return false;d->drawn_labels++;}
 progress(d,29);if(!marvel_frontend_retained_anim_owns(&d->title->content->frontend_assets,g.arrow_animation,&d->cursor_lease)||d->cursor.anim<0)return false;
 animDrawFrameColored(d->cursor_lease.view,d->cursor_lease.texture_variant,animatorFrame(&d->cursor),g.arrow_x,g.arrow_y,0.f,false,-1,g.arrow_color);
 d->drawn_cursor++;return true;
}
bool marvel_stage01_popup_native_draw(MarvelPopupNativeDraw*d,MarvelTitleNativeDraw*t,MarvelCookedBytes manifest){
 if(!d||d->step||!t||!t->accepted||!t->target||!t->content||t->logical_width!=480||t->logical_height!=270||t->content->language!=0)return false;
 d->title=t;MarvelTitleContentOwner*c=t->content;d->step=1;progress(d,10);
 d->texture_source=(MarvelControllerOriginalContent){c,marvel_stage01_title_content_raw_read,marvel_stage01_title_content_raw_owns};
 if(!project(d,c))goto fail;
 progress(d,14);
 if(!marvel_native_menu_texture_prepare(&d->textures,manifest,c->generation))goto fail;
 progress(d,15);
 MarvelCookedBytes title,msg,options[2];
 if(!marvel_stage01_title_content_lookup(c,B("eulaTitle"),&title)||!marvel_stage01_title_content_lookup(c,B("eulaMessage"),&msg)||!marvel_stage01_title_content_lookup(c,B("mnuAccept"),options)||!marvel_stage01_title_content_lookup(c,B("mnuRefuse"),options+1))goto fail;
 progress(d,16);
 if(!marvel_native_popup_eula_visual_scope(&d->popup,&d->tree,c,live_font,&d->textures,&d->texture_source,480,270,true,title,msg,options))goto fail;
 progress(d,17);
 MarvelNativeMenuControl *shade=named(d,"ColoredBoxControl"),*warn=named(d,"Warning"),*header=named(d,"TitleText"),*body=named(d,"DialogControl"),*sel=named(d,"SelectionMenuControl"),*child=named(d,"Cursor");
 if(!shade||!warn||!header||!body||!sel||!child||!warn->visible||!header->visible||!body->visible||!sel->visible||child->parent!=sel->id||d->popup.visual.selected!=0)goto fail;
 const MarvelFrontendField*warning_key=field(warn,"TexturePath"),*cursor_key=field(child,"TexturePath");const MarvelNativeControllerTexture*tx=NULL;
 if(!warning_key||warning_key->kind!=MARVEL_FRONTEND_STRING||!cursor_key||cursor_key->kind!=MARVEL_FRONTEND_STRING)goto fail;
 progress(d,18);
 if(!marvel_native_menu_texture_load(&d->textures,&d->texture_source,warning_key->value.text,&tx))goto fail;
 progress(d,19);
 if(!marvel_native_menu_texture_load(&d->textures,&d->texture_source,cursor_key->value.text,&tx))goto fail;
 progress(d,20);
 if(!init_cursor(d,sel))goto fail;
 progress(d,21);
 d->step=2;
 for(unsigned i=0;i<MARVEL_TITLE_FONT_COUNT;i++)if(!marvel_native_paged_font_frame_begin(c->fonts+i))goto fail;
 progress(d,22);if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))goto fail;
 progress(d,23);
 /* Draw actual original overlay onto already read-back title framebuffer,
  * no clear, original ordinary SpriteBatch no depth and premult alpha. */
 C2D_Prepare();C2D_SceneBegin(t->target);MarvelNativeUiBlendScope blend={0};
 MarvelNativeUiBlendState previous={GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_SRC_ALPHA,GPU_ONE_MINUS_SRC_ALPHA,GPU_SRC_ALPHA,GPU_ONE_MINUS_SRC_ALPHA};
 bool ok=marvel_native_original_ui_blend_begin(&blend,previous);C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
 float depth=0;uint32_t fill,edge;const MarvelFrontendField*dim=field(shade,"Dimensions");
 if(!dim||dim->kind!=MARVEL_FRONTEND_I32||dim->count!=4||!color(field(shade,"Color"),&fill)||!color(field(shade,"OutlineColor"),&edge)||edge||!source_depth(d,shade,&depth))ok=false;
 if(ok){C2D_DrawRectSolid(shade->x+dim->value.i[0],shade->y+dim->value.i[1],depth,(float)dim->value.i[2],(float)dim->value.i[3],fill);d->drawn_boxes++;progress(d,24);}
 if(ok&&source_depth(d,warn,&depth)&&marvel_native_popup_draw_ninepatch(&d->popup,warn,warn->x,warn->y,depth)){d->drawn_boxes++;progress(d,25);}else ok=false;
 if(ok&&source_depth(d,header,&depth)&&marvel_native_popup_draw_text(&d->popup,header,header->x,header->y,depth)){d->drawn_dialogs++;progress(d,26);}else ok=false;
 if(ok&&source_depth(d,body,&depth)&&marvel_native_popup_draw_text(&d->popup,body,body->x,body->y,depth)){d->drawn_dialogs++;progress(d,27);}else ok=false;
 if(ok){ok=source_depth(d,sel,&depth)&&draw_selection(d,child,depth);if(ok)progress(d,30);}
 C2D_Flush();C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_ALL);if(!marvel_native_original_ui_blend_end(&blend))ok=false;
 progress(d,31);C3D_FrameEnd(0);progress(d,32);for(unsigned i=0;i<MARVEL_TITLE_FONT_COUNT;i++)if(!marvel_native_paged_font_frame_end(c->fonts+i))ok=false;
 if(!ok)goto fail;
 d->step=3;progress(d,33);
 const uint32_t*p=NULL;unsigned w=0,h=0;if(!tmnxRenderOriginalTopPixels(t->target,&p,&w,&h)||w!=480||h!=270)goto fail;
 uint32_t changed=0,hash=2166136261u;for(size_t i=0;i<(size_t)w*h;i++){uint32_t v=p[i];if(v!=0xff000000u)changed++;for(unsigned j=0;j<4;j++){hash^=(v>>(8*j))&255u;hash*=16777619u;}}
 d->nonclear_pixels=changed;d->rgba_checksum=hash;
 d->accepted=changed>0&&hash!=t->rgba_checksum&&d->drawn_dialogs==2&&d->drawn_boxes==3&&d->drawn_labels==2&&d->drawn_cursor==1;
 if(d->accepted){d->step=4;progress(d,34);return true;}
fail:d->failed=true;return false;
}
