#include "marvel_level01_scoped_basic_draw.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
static bool route(const MarvelLevel01OriginalDrawOwner*o,MarvelLevel01ScopedBasicDrawRecord*r)
{
    const MarvelStage01TypedCatalog*c=o->placed->catalog;const MarvelStage01TypedActor*a=NULL;
    for(size_t i=0;i<c->object_count;i++)if(c->objects[i].type==MARVEL_COOKED_STAGE_WAYPOINTS){
        if(a)return false;a=c->objects+i;r->source_route_ordinal=(uint32_t)i;}
    if(!a||a->is_texture||!o->stage->path||o->stage->hdr->pathCount<2||
       a->first_field>c->field_count||a->field_count>c->field_count-a->first_field||!c->fields)return false;
    const MarvelCookedRoleField*count=marvel_stage01_typed_scalar(c,a,"WaypointContainer","Waypoints");
    if(!count||count->kind!=MARVEL_ROLE_LIST_COUNT||count->value.count!=o->stage->hdr->pathCount)return false;
    for(size_t i=0;i<count->value.count;i++){
        const MarvelCookedRoleField*x=NULL,*t=NULL;
        for(size_t j=0;j<a->field_count;j++){const MarvelCookedRoleField*f=c->fields+a->first_field+j;
            if(f->depth!=1||f->index[0]!=i||!f->owner||!f->name||!f->list[0]||
               strcmp(f->owner,"WaypointInfo")||strcmp(f->list[0],"Waypoints"))continue;
            if(!strcmp(f->name,"Position")){if(x)return false;x=f;}
            else if(!strcmp(f->name,"Tolerance")){if(t)return false;t=f;}
        }
        if(!x||!t||x->kind!=MARVEL_ROLE_F32||x->width!=2||t->kind!=MARVEL_ROLE_F32||t->width!=1||
           t->value.floatv[0]||x->value.floatv[0]!=o->stage->path[2*i]||x->value.floatv[1]!=o->stage->path[2*i+1])return false;
    }
    r->route_center_x=o->stage->path[0];r->route_center_y=o->stage->path[1];
    return isfinite(r->route_center_x)&&isfinite(r->route_center_y);
}
/* Select only from the exact typed authored route vertices verified above.
 * A native actual visible upright Basic's current physical trimmed pieces
 * qualify intersections; neither position nor actor is manufactured. Flat
 * rows still draw through genuine Stage path but aren't used as viewport
 * candidates because their source 3D projection is a different transform. */
static bool piece_overlap(const Stage*view,const StageActor*a,float cx,float cy,bool*out)
{
    if(!out||!isfinite(cx)||!isfinite(cy))return false;*out=false;
    if(!a->marvelOriginalBasicColor||a->marvelOriginalFlat||a->hidden||!(a->marvelComposedColor>>24))return true;
    float left=roundf(fminf(fmaxf(cx-200.f,0),fmaxf(view->hdr->playfieldW-400.f,0)));
    float top=roundf(fminf(fmaxf(cy-120.f,0),fmaxf(view->hdr->playfieldH-240.f,0)));
    const AnimSet*set=a->set;float scale=a->scale?a->scale:1.f;
    if(!set||!set->hdr||!set->frameImages||!set->pieces||!isfinite(scale)||scale<=0||
       a->variant>=set->hdr->variantCount||a->frame>=set->hdr->frameCount)return false;
    const TanmFrameImage*f=set->frameImages+(size_t)a->variant*set->hdr->frameCount+a->frame;
    if(!f->pieceCount)return true;
    if(f->pieceFirst>set->hdr->pieceCount||f->pieceCount>set->hdr->pieceCount-f->pieceFirst)return false;
    const float ox=a->x+a->marvelDrawOffsetX,oy=a->y+a->marvelDrawOffsetY-a->z-a->marvelDrawOffsetZ;
    for(unsigned j=0;j<f->pieceCount;j++){
        const TanmPiece*p=set->pieces+f->pieceFirst+j;
        float x=ox+(a->flipX?-(p->offX+p->w):p->offX)*scale,y=oy+p->offY*scale;
        if(x<left+400.f&&x+p->w*scale>left&&y<top+240.f&&y+p->h*scale>top){*out=true;break;}
    }return true;
}
static bool score_view(const Stage*view,const StageActor*rows,size_t n,const StageActor*hero,float x,float y,uint32_t*score,uint32_t*enemies,bool*eligible)
{
    *score=0;*enemies=0;*eligible=true;
    if(hero&&!piece_overlap(view,hero,x,y,eligible))return false;
    if(!*eligible)return true;
    for(size_t i=0;i<n;i++){
        if(rows+i==hero)continue;
        const SceneObject*actual=rows[i].marvelActualObject;
        if(!actual||(actual->kind!=OBJ_BASICANIM&&actual->kind!=OBJ_ENEMY))continue;
        bool intersects=false;if(!piece_overlap(view,rows+i,x,y,&intersects))return false;
        if(intersects){if(actual->kind==OBJ_BASICANIM)(*score)++;else (*enemies)++;}
    }return true;
}
static bool better(uint32_t basics,uint32_t enemies,uint32_t best_basic,uint32_t best_enemy,bool compare)
{
    /* A genuine joint-class view should contain an original enemy and
     * prefer maximum source artwork; never prioritize fabricated positions. */
    return compare&&enemies!=best_enemy?enemies>best_enemy:basics>best_basic;
}
static bool authored_viewpoint(const Stage*view,const StageActor*rows,size_t n,const StageActor*hero,bool compare,MarvelLevel01ScopedBasicDrawRecord*r)
{
    size_t best=SIZE_MAX;uint32_t best_score=0,best_enemy=0;
    for(size_t k=0;k<view->hdr->pathCount;k++){
        float cx=view->path[2*k],cy=view->path[2*k+1];uint32_t score=0,enemies=0;bool eligible=false;
        if(!score_view(view,rows,n,hero,cx,cy,&score,&enemies,&eligible))return false;
        if(eligible&&((hero&&best==SIZE_MAX)||better(score,enemies,best_score,best_enemy,compare))){
            best=k;best_score=score;best_enemy=enemies;}
    }
    if(best!=SIZE_MAX&&(hero||best_score||best_enemy)&&(!compare||hero||best_enemy)){
        r->route_viewpoint_index=(uint32_t)best;r->route_intersecting_basics=best_score;r->route_intersecting_enemies=best_enemy;
        r->route_center_x=view->path[2*best];r->route_center_y=view->path[2*best+1];return true;
    }
    /* If authored endpoints do not intersect a genuine current actor,
     * consider nearest points on exact authored camera segments. Each
     * candidate derives from an actual qualified current native pose. */
    float best_distance=INFINITY,bestx=0,besty=0,bestt=0;size_t segment=SIZE_MAX;
    if(hero||compare)for(size_t z=0;z<n;z++){
        const StageActor*a=rows+z;
        if(hero?a!=hero:(!a->marvelActualObject||((const SceneObject*)a->marvelActualObject)->kind!=OBJ_ENEMY||a->hidden))continue;
        for(size_t k=0;k+1<view->hdr->pathCount;k++){
            float x0=view->path[2*k],y0=view->path[2*k+1],dx=view->path[2*k+2]-x0,dy=view->path[2*k+3]-y0;
            float denominator=dx*dx+dy*dy;if(!isfinite(denominator)||denominator<=0)return false;
            float t=fminf(fmaxf(((a->x-x0)*dx+(a->y-y0)*dy)/denominator,0.f),1.f),x=x0+dx*t,y=y0+dy*t;
            float distance=(a->x-x)*(a->x-x)+(a->y-y)*(a->y-y);
            uint32_t score=0,enemies=0;bool eligible=false;
            if(!score_view(view,rows,n,hero,x,y,&score,&enemies,&eligible))return false;
            if(!eligible||(!hero&&!enemies))continue;
            bool best=segment==SIZE_MAX||(hero?distance<best_distance:better(score,enemies,best_score,best_enemy,compare));
            if(best){
                segment=k;best_distance=distance;bestx=x;besty=y;bestt=t;best_score=score;best_enemy=enemies;
            }
        }
    }
    if(segment==SIZE_MAX){
        /* Zero actual eligible visible Enemy rows is a legitimate source
         * condition; preserve genuine Basic art and report no enemy pixels. */
        if(!hero&&best!=SIZE_MAX&&best_score){
            r->route_viewpoint_index=(uint32_t)best;r->route_intersecting_basics=best_score;r->route_intersecting_enemies=best_enemy;
            r->route_center_x=view->path[2*best];r->route_center_y=view->path[2*best+1];return true;
        }
        return false;
    }
    r->route_derived_segment=true;r->route_viewpoint_index=UINT32_MAX;r->route_segment_index=(uint32_t)segment;
    r->route_segment_t=bestt;r->route_intersecting_basics=best_score;r->route_intersecting_enemies=best_enemy;r->route_center_x=bestx;r->route_center_y=besty;return true;
}
static bool framebuffer(const uint8_t bg[4],uint32_t*sum,uint32_t*nonclear)
{
    u16 w=0,h=0;const uint8_t*p=gfxGetFramebuffer(GFX_TOP,GFX_LEFT,&w,&h);
    if(!p||w!=240||h!=400||gfxGetScreenFormat(GFX_TOP)!=GSP_BGR8_OES)return false;
    uint32_t v=2166136261u,n=0;
    for(size_t i=0;i<(size_t)w*h;i++){
        const uint8_t*x=p+3*i;n+=x[0]!=bg[2]||x[1]!=bg[1]||x[2]!=bg[0];
        for(unsigned j=0;j<3;j++){v^=x[j];v*=16777619u;}
    }*sum=v;*nonclear=n;return true;
}
static bool frame(Stage*view,C3D_RenderTarget*top,float cx,float cy,const StageActor*rows,size_t n,uint32_t*sum,uint32_t*changed)
{
    float x=roundf(fminf(fmaxf(cx-200.f,0),fmaxf(view->hdr->playfieldW-400.f,0)));
    float y=roundf(fminf(fmaxf(cy-120.f,0),fmaxf(view->hdr->playfieldH-240.f,0)));
    if(n>INT32_MAX||!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return false;
    gfxSet3D(false);stageSetStereo(0);
    const uint8_t*bg=view->hdr->bgColor;C2D_TargetClear(top,C2D_Color32(bg[0],bg[1],bg[2],bg[3]));
    C2D_SceneBegin(top);stageDraw(view,x,y,cx,cy,rows,(int)n);C3D_FrameEnd(0);
    return framebuffer(bg,sum,changed);
}
bool marvel_level01_scoped_basic_draw(MarvelLevel01ScopedBasicDrawRecord*r,MarvelLevel01OriginalDrawOwner*o,
    const LvlObject*rows,size_t row_count,const MarvelLevel01ScopedBasicDrawOps*ops,
    C3D_RenderTarget*top,StageActor*draw,size_t capacity)
{
    int shadow;
    if(!r||r->source_class_frame||!o||!o->stage||!o->stage->hdr||!o->room||!o->placed||!o->placed->catalog||
       !o->basics||!rows||row_count!=o->placed->count||!ops||!ops->owns_initialized_source_basic||
       !ops->collect_actual_other||!top||!draw||!capacity||!o->verify_original_global_receipt||
       !o->verify_original_global_receipt(o->ctx,o->typed_playfield,o->original_priorities,o->original_shadow_priority,
         o->original_shadow_opacity,o->original_shadow_type)||o->original_shadow_type!=2||
       !isfinite(o->original_shadow_opacity)||o->original_shadow_opacity<0||o->original_shadow_opacity>1||
       !marvel_draw_match_priority_rows(o,&shadow)||!o->stage->priorities[shadow].background||
       o->stage->marvelOriginalSourceCount||o->room->marvelOriginalSourceCount||!o->typed_playfield||!o->typed_playfield->is_3d||
       !o->stage->animLive||!o->verify_sprite_append||!o->verify_anim_append||
       !o->sprite_source_plus_one||!o->anim_source_plus_one||o->sprite_count!=o->stage->hdr->spriteCount||
       o->anim_count!=o->stage->hdr->animCount||o->anim_count!=o->basics->count||!route(o,r))return false;
    size_t source_count=o->placed->catalog->object_count;
    for(size_t i=0;i<o->sprite_count;i++)if(!o->sprite_source_plus_one[i]||o->sprite_source_plus_one[i]>source_count||
        !o->verify_sprite_append(o->ctx,o->stage,i,o->sprite_source_plus_one[i]-1))return false;
    for(size_t i=0;i<o->anim_count;i++)if(!o->stage->animLive[i]||!o->anim_source_plus_one[i]||
        o->anim_source_plus_one[i]>source_count||!o->verify_anim_append(o->ctx,o->stage,i,o->anim_source_plus_one[i]-1))return false;
    uint32_t basics=0,active=0,drawn=0,blobs=0,flats=0,other=0;size_t n=0,hero_index=SIZE_MAX;
    r->joint_hero_requested=ops->required_actual_hero!=NULL;
    for(size_t i=0;i<o->basics->count;i++){
        const MarvelStage01BasicReceipt*b=o->basics->receipts+i;SceneObject*a=NULL;
        if(b->emitted_index>=row_count||b->native_index!=i)return false;
        for(int j=0;j<o->room->objectCount;j++){
            SceneObject*x=o->room->objects[j];if(!x)return false;
            if(x->marvelSourceOrdinalPlusOne==b->source_ordinal+1){if(a)return false;a=x;}
        }
        if(!a||a->kind!=OBJ_BASICANIM||!a->initialized||!marvel_draw_same_actual_actor(o,b->emitted_index,rows+b->emitted_index,a))return false;
        BasicAnim*body=(BasicAnim*)a;
        if(!body->marvelVisualBound||body->marvelVisualFault||animatorMarvelMessageFault(&body->anim)||
           !ops->owns_initialized_source_basic(ops->ctx,o->room,body,b))return false;
        basics++;
    }
    /* Gather actual same Scene list order; source priority tie uses actual
     * retained source ordinal. Dynamic source actors cannot be silently
     * dropped, even in the scoped class frame. */
    for(int i=0;i<o->room->objectCount;i++){
        SceneObject*a=o->room->objects[i];if(!a||a->index!=i)return false;
        if(a->kind==OBJ_ENEMY)r->physical_enemies++;
        if(!a->active)continue;if(n>=capacity)return false;size_t written=0;
        if(a->kind==OBJ_ENEMY)r->active_enemies++;
        if(a->kind==OBJ_BASICANIM){bool yes=false;active++;
            if(!gameCollectOriginalBasicDrawActor(a,draw+n,&yes))return false;
            if(yes){written=1;drawn++;blobs+=draw[n].shadow;flats+=draw[n].marvelOriginalFlat;}
        }else{
            if(!ops->collect_actual_other(ops->ctx,o->room,a,draw+n,capacity-n,&written)||written>capacity-n||written>32767)return false;
            other+=(uint32_t)written;
            if(a->kind==OBJ_ENEMY)r->drawn_enemies+=(uint32_t)written;
        }
        if(a==ops->required_actual_hero){
            if(hero_index!=SIZE_MAX||a->kind!=OBJ_PLAYER||written!=1||a->marvelSourceOrdinalPlusOne)return false;
            hero_index=n;
        }
        for(size_t k=0;k<written;k++){StageActor*d=draw+n+k;
            if(!d->set||!d->set->hdr||d->frame>=d->set->hdr->frameCount||d->variant>=d->set->hdr->variantCount)return false;
            d->marvelActualObject=a;d->marvelSourceOrdinalPlusOne=a->marvelSourceOrdinalPlusOne;
            d->marvelSourceDrawSuborder=(uint16_t)(2*k+(d->marvelOriginalFlat?0:1));}
        n+=written;
    }
    if(basics!=o->basics->count||!drawn)return false;
    /* Same actual Stage backing; scoped visual metadata only. Do not set
     * production Scene or Stage ownership flags or publish a partial room. */
    Stage view=*o->stage;unsigned alpha=(unsigned)(o->original_shadow_opacity*255.f);
    view.marvelOriginalSourceCount=(uint32_t)source_count;view.marvelSpriteSourceOrdinals=o->sprite_source_plus_one;
    view.marvelOriginalShadowAlpha=(float)(unsigned)((float)alpha*((float)alpha/255.f))/255.f;view.shadowLayer=shadow;
    r->physical_basics=basics;r->active_basics=active;r->drawn_basics=drawn;r->blob_rows=blobs;r->flat_rows=flats;r->other_rows=other;
    r->source_class_frame=true;
    if(r->joint_hero_requested&&hero_index==SIZE_MAX)return false;
    StageActor*hero=hero_index==SIZE_MAX?NULL:draw+hero_index;
    r->raw_world_before_fader=true;r->original_fader_state=o->room->faderState;
    memcpy(r->original_fader_color,o->room->faderColor,4);r->original_fader_intensity=sceneFaderIntensity(o->room);
    if(ops->source_camera_renderer){
        if(!marvel_level01_actual_camera_frame(&r->actual_camera,&view,ops->source_camera_renderer,o->room,draw,n,
               ops->actual_attached_hero,ops->present_source_camera_raw))return false;
        r->static_checksum=r->actual_camera.static_checksum;r->live_checksum=r->actual_camera.raw_checksum;
        r->live_nonclear=r->actual_camera.raw_nonbackground;r->without_hero_checksum=r->actual_camera.without_hero_checksum;
        r->drawn=true;r->live_changed=r->actual_camera.raw_changed;
        r->joint_hero_changed=r->actual_camera.hero_pixels_changed;
        r->fader_unchanged=r->original_fader_state==o->room->faderState&&!memcmp(r->original_fader_color,o->room->faderColor,4)&&r->original_fader_intensity==sceneFaderIntensity(o->room);
        /* Original initial camera may legitimately hide a real attached
         * Hero or all selected extra classes. Do not move them or invent
         * required changed pixels unless explicit diagnostic requested. */
        return r->fader_unchanged&&r->actual_camera.black_fader_composited&&
          (!r->joint_hero_requested||r->joint_hero_changed);
    }
    if(!authored_viewpoint(&view,draw,n,hero,ops->compare_actual_enemies,r))return false;
    uint32_t clear=0;
    if(!frame(&view,top,r->route_center_x,r->route_center_y,NULL,0,&r->static_checksum,&clear))return false;
    if(hero){
        StageActor retained=*hero;size_t tail=n-hero_index-1;
        if(tail)memmove(hero,hero+1,tail*sizeof *hero);
        bool compared=frame(&view,top,r->route_center_x,r->route_center_y,draw,n-1,&r->without_hero_checksum,&clear);
        if(tail)memmove(hero+1,hero,tail*sizeof *hero);*hero=retained;
        if(!compared)return false;
    }
    if(ops->compare_actual_enemies&&r->route_intersecting_enemies){
        StageActor*filtered=malloc(n*sizeof *filtered);if(!filtered)return false;size_t count=0;
        for(size_t i=0;i<n;i++)if(((const SceneObject*)draw[i].marvelActualObject)->kind!=OBJ_ENEMY)filtered[count++]=draw[i];
        bool compared=count<n&&frame(&view,top,r->route_center_x,r->route_center_y,filtered,count,&r->without_enemies_checksum,&clear);
        free(filtered);if(!compared)return false;
        r->enemy_comparison=true;
    }
    if(!frame(&view,top,r->route_center_x,r->route_center_y,draw,n,&r->live_checksum,&r->live_nonclear))return false;
    r->fader_unchanged=r->original_fader_state==o->room->faderState&&!memcmp(r->original_fader_color,o->room->faderColor,4)&&r->original_fader_intensity==sceneFaderIntensity(o->room);
    r->enemy_pixels_changed=r->enemy_comparison&&r->without_enemies_checksum!=r->live_checksum;
    r->drawn=true;r->live_changed=r->static_checksum!=r->live_checksum;
    r->joint_hero_changed=hero&&r->without_hero_checksum!=r->live_checksum;
    return r->fader_unchanged&&r->live_changed&&r->live_nonclear>0&&(!r->joint_hero_requested||r->joint_hero_changed)&&(!r->enemy_comparison||r->enemy_pixels_changed);
}
