#include "marvel_stage01_native_static_art_draw.h"
#include "pal.h"
#include <math.h>
#include <string.h>

static const char *native_string(const Stage *st,uint32_t off)
{
    return st&&st->hdr&&st->strings&&off<st->hdr->stringBytes&&
        memchr(st->strings+off,0,st->hdr->stringBytes-off)?st->strings+off:NULL;
}
static bool priority_rows(const Stage *st,MarvelCookedBytes original)
{
    MarvelCookedReader p={.bytes=original};
    MarvelCookedBytes tag,desc,name;int32_t n;
    if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityListReadWriter")||
       !marvel_cooked_i32(&p,&n)||n<=0||n!=st->hdr->priorityCount)return false;
    for(int i=0;i<n;i++){
        const char *actual=native_string(st,st->priorities[i].name);bool bg;
        if(!actual||!marvel_cooked_string(&p,&tag)||
           !marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityInfoReadWriter")||
           !marvel_cooked_string(&p,&desc)||!marvel_cooked_flag(&p,&bg)||
           !marvel_cooked_string(&p,&name)||!marvel_cooked_string_equals(name,actual)||
           st->priorities[i].background!=(uint8_t)bg)return false;
    }
    return p.at==p.bytes.size;
}
static bool static_source_matches(const Stage *st,const MarvelStage01TypedCatalog *c,uint32_t *count)
{
    unsigned i=0;
    for(size_t k=0;k<c->object_count;k++){
        const MarvelStage01TypedActor *a=c->objects+k;
        if(!a->is_texture)continue;
        if(i>=st->hdr->spriteCount||
           !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.TextureGameObjectReadWriter"))
            return false;
        const MarvelCookedTextureActor *t=&a->texture;const TstgSprite *s=&st->sprites[i++];
        if(s->image>=st->hdr->imageCount||s->priority>=st->hdr->priorityCount||
           s->x!=a->common.x||s->y!=a->common.y||s->z!=a->common.z||
           s->originX!=t->origin_x||s->originY!=t->origin_y||
           s->parallaxX!=t->parallax_x||s->parallaxY!=t->parallax_y||t->rotation||
           memcmp(t->rgba,s->color,4)||!marvel_cooked_string_equals(a->common.render_priority,
              native_string(st,st->priorities[s->priority].name)))return false;
        unsigned flags=(t->hflip?TSTG_FLIP_H:0)|(t->vflip?TSTG_FLIP_V:0)|
                       (t->translucent?TSTG_TRANSLUCENT:0)|(!a->common.starts_active?TSTG_START_OFF:0);
        if(s->flags!=flags)return false;
        const TstgImage *img=&st->images[s->image];
        if(!img->w||!img->h||img->pieceFirst>st->hdr->pieceCount||
           img->pieceCount>st->hdr->pieceCount-img->pieceFirst||
           (t->crop_w>0&&t->crop_h>0&&(t->crop_w!=img->w||t->crop_h!=img->h)))return false;
        for(unsigned p=0;p<img->pieceCount;p++){
            const TanmPiece *pc=&st->pieces[img->pieceFirst+p];
            if(pc->sheet>=st->hdr->sheetCount||!st->sheets[pc->sheet].data||
               (uint32_t)pc->x+pc->w>st->sheets[pc->sheet].width||
               (uint32_t)pc->y+pc->h>st->sheets[pc->sheet].height)return false;
        }
    }
    if(i!=st->hdr->spriteCount||!i)return false;
    *count=i;return true;
}
static const MarvelCookedRoleField *nested(const MarvelStage01TypedCatalog *c,
    const MarvelStage01TypedActor *a,size_t index,const char *name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField *found=NULL;
    if(a->first_field>c->field_count||a->field_count>c->field_count-a->first_field)return NULL;
    for(size_t k=0;k<a->field_count;k++){
        const MarvelCookedRoleField *f=c->fields+a->first_field+k;
        if(f->depth==1&&f->index[0]==index&&f->owner&&f->name&&f->list[0]&&
           !strcmp(f->owner,"WaypointInfo")&&!strcmp(f->name,name)&&!strcmp(f->list[0],"Waypoints")){
            if(found||f->kind!=kind||f->width!=width)return NULL;
            found=f;
        }
    }
    return found;
}
static bool source_camera_route(const Stage *st,const MarvelStage01TypedCatalog *c,MarvelStage01StaticArtDrawProof *p)
{
    const MarvelStage01TypedActor *camera=NULL,*route=NULL;
    for(size_t i=0;i<c->object_count;i++){
        const MarvelStage01TypedActor *a=c->objects+i;
        if(a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA){
            if(camera||a->is_texture||!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.BeatEmUpCameraReadWriter"))return false;
            camera=a;p->camera_source_ordinal=(uint32_t)i;
        }else if(a->type==MARVEL_COOKED_STAGE_WAYPOINTS){
            if(route||a->is_texture||!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.WaypointContainerReadWriter"))return false;
            route=a;p->route_source_ordinal=(uint32_t)i;
        }
    }
    if(!camera||!route||!camera->common.starts_active||
       !isfinite(camera->common.x)||!isfinite(camera->common.y)||camera->common.z!=0)return false;
    const MarvelCookedRoleField *n=marvel_stage01_typed_scalar(c,route,"WaypointContainer","Waypoints");
    const MarvelCookedRoleField *go=marvel_stage01_typed_scalar(c,route,"WaypointContainer","AllowGoIndicator");
    if(!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count<2||n->value.count!=st->hdr->pathCount||
       !go||go->kind!=MARVEL_ROLE_BOOL||!go->value.flag||!st->path)return false;
    for(size_t i=0;i<n->value.count;i++){
        const MarvelCookedRoleField *xy=nested(c,route,i,"Position",MARVEL_ROLE_F32,2);
        const MarvelCookedRoleField *tol=nested(c,route,i,"Tolerance",MARVEL_ROLE_F32,1);
        if(!xy||!tol||tol->value.floatv[0]||xy->value.floatv[0]!=st->path[2*i]||
           xy->value.floatv[1]!=st->path[2*i+1]||!isfinite(st->path[2*i])||!isfinite(st->path[2*i+1]))return false;
    }
    p->authored_camera_x=camera->common.x;p->authored_camera_y=camera->common.y;
    p->first_route_x=st->path[0];p->first_route_y=st->path[1];return true;
}

/* Native guest framebuffer bytes, not host-generated image. Native Xbox
 * handheld compatibility reports top BGR8 as 240*400 in rotated order. */
static bool read_actual_frame(const uint8_t bg[4],uint32_t *nonclear,uint32_t *checksum)
{
    u16 w=0,h=0;const uint8_t *p=gfxGetFramebuffer(GFX_TOP,GFX_LEFT,&w,&h);
    if(!p||w!=240||h!=400||gfxGetScreenFormat(GFX_TOP)!=GSP_BGR8_OES)return false;
    uint32_t changed=0,hash=2166136261u;
    for(unsigned i=0;i<(unsigned)w*h;i++){
        const uint8_t *rgb=p+3u*i;
        if(rgb[0]!=bg[2]||rgb[1]!=bg[1]||rgb[2]!=bg[0])changed++;
        for(unsigned j=0;j<3;j++){hash^=rgb[j];hash*=16777619u;}
    }
    *nonclear=changed;*checksum=hash;return true;
}

static bool art_frame(Stage *view,C3D_RenderTarget *top,float centerX,float centerY,uint32_t *nonclear,uint32_t *checksum)
{
    /* Native port has a 400x240 window, framed at original camera/route
     * center. No source game camera tick, clamp, follow or cutscene is run. */
    float x=roundf(fminf(fmaxf(centerX-200.f,0),fmaxf(view->hdr->playfieldW-400.f,0)));
    float y=roundf(fminf(fmaxf(centerY-120.f,0),fmaxf(view->hdr->playfieldH-240.f,0)));
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return false;
    gfxSet3D(false);stageSetStereo(0);
    const uint8_t *bg=view->hdr->bgColor;
    C2D_TargetClear(top,C2D_Color32(bg[0],bg[1],bg[2],bg[3]));
    C2D_SceneBegin(top);
    stageDraw(view,x,y,centerX,centerY,NULL,0);
    C3D_FrameEnd(0);
    return read_actual_frame(bg,nonclear,checksum);
}
bool marvel_stage01_draw_native_static_art(MarvelStage01StaticArtDrawProof *p,
    const MarvelStage01NativeStagePreflight *pre,const MarvelStage01TypedCatalog *catalog,
    MarvelCookedBytes original_priorities)
{
    if(!p||p->source_matched||!pre||!pre->loaded||!pre->source||!pre->source->admitted||
       !catalog||catalog->staged||catalog->accepted_scene.data!=pre->source->original.scene_bytes.data||
       catalog->accepted_scene.size!=pre->source->original.scene_bytes.size||
       !pre->stage.hdr||!pre->stage.sheets||!pre->stage.sprites||!pre->stage.images||
       !pre->stage.pieces||!pre->stage.priorities||!catalog->objects||!catalog->fields)return false;
    const Stage *st=&pre->stage;const MarvelStage01SourceAdmission *src=pre->source;
    if(!src->playfield.is_3d||!priority_rows(st,original_priorities)||!static_source_matches(st,catalog,&p->original_static_count)||
       !source_camera_route(st,catalog,p)||st->hdr->sheetCount!=pre->static_sheets||
       memcmp(st->hdr->bgColor,src->scene.rgba,4))return false;
    p->logical_w=src->engine.logical_resolution[0];p->logical_h=src->engine.logical_resolution[1];
    if(!isfinite(p->logical_w)||!isfinite(p->logical_h)||p->logical_w<400||p->logical_h<240)return false;
    p->source_priority_count=st->hdr->priorityCount;p->excluded_live_animations=st->hdr->animCount;p->source_matched=true;
    /* Partial art view is an explicit copy of the same native Stage
     * allocation, with only its static visual list enabled. Do not mark
     * animLive as true (no actor exists) or imply full room mount. */
    Stage view=*st;TstgHeader art_header=*st->hdr;
    art_header.animCount=0;view.hdr=&art_header;
    gfxInitDefault();
    if(!aptMainLoop()||!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))return false;
    C2D_Prepare();if(!palInit())return false;
    C3D_RenderTarget *top=C2D_CreateScreenTarget(GFX_TOP,GFX_LEFT);
    if(!top)return false;
    p->graphics_initialized=true;p->target=top;
    p->seed_frame_drawn=art_frame(&view,top,p->authored_camera_x+p->logical_w*.5f,
        p->authored_camera_y+p->logical_h*.5f,&p->seed_frame_nonclear_pixels,&p->seed_frame_checksum);
    if(!p->seed_frame_drawn)return false;
    p->route_frame_drawn=art_frame(&view,top,p->first_route_x,p->first_route_y,
        &p->route_frame_nonclear_pixels,&p->route_frame_checksum);
    return p->route_frame_drawn&&p->route_frame_nonclear_pixels>0;
}
