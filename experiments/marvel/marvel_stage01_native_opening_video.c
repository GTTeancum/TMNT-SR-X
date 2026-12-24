#include "marvel_stage01_native_opening_video.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
extern FILE *tmnx_fopen(const char*,const char*);
static const char source_key[]="Videos\\MCI_IntroAnimation";
static const char source_path[]="D:/Marvel/Videos/MCI_IntroAnimation.ogv";
static const char native_key[]="video/MCI_IntroAnimation.etc";
static bool nonzero(const uint8_t*h){uint8_t v=0;for(size_t i=0;i<32;++i)v|=h[i];return v!=0;}
static bool proof(const MarvelStage01OriginalVideoProof*p){
    if(!p||!p->source_key||strcmp(p->source_key,source_key)||!p->native_key||strcmp(p->native_key,native_key)||
       !p->source_generation||!p->source_extent||!p->native_extent||!nonzero(p->source_sha)||!nonzero(p->native_sha)||
       !p->exact_complete_source_pts||p->source_width!=1920||p->source_height!=1080||p->fps!=60||
       !p->frame_count||!p->source_pts||p->source_pts_count!=p->frame_count||!p->source_duration_ticks||!p->visible_width||!p->visible_height||p->visible_width>p->padded_width||p->visible_height>p->padded_height||
       p->padded_width>512||p->padded_height>512||p->padded_width%8||p->padded_height%8||
       (uint64_t)p->visible_width*p->source_height!=(uint64_t)p->visible_height*p->source_width||
       p->frame_bytes!=(uint32_t)p->padded_width/8u*((uint32_t)p->padded_height/8u)*32u||
       p->native_extent!=sizeof(VideoHeader)+(uint64_t)p->frame_count*p->frame_bytes||!p->frame_sha||p->frame_sha_count!=p->frame_count||
       !p->audio.key||strcmp(p->audio.key,"video/MCI_IntroAnimation.wav")||!p->audio.frames||p->audio.sample_rate!=48000||
       p->audio.channels!=2||p->audio.source_generation!=p->source_generation||!nonzero(p->audio.sha256)||
       p->audio.frames>(SIZE_MAX-44)/4||p->audio.extent!=44+(size_t)p->audio.frames*4||
       (uint64_t)p->audio.frames*p->fps<(uint64_t)p->source_duration_ticks*p->audio.sample_rate)return false;
    /* Actual source first decoded image timestamp 0, exact ascending
     * presentation ticks and actual duration retained by converter.
     * Noncontiguous source PTS is accepted only via independently proved
     * authored source hold/repeat, never missing/corrupt frame synthesis. */
    return p->source_pts[0]==0&&p->source_pts[p->frame_count-1]<p->source_duration_ticks;
}
static bool source_live(const MarvelStage01OriginalVideoSourceLease*s){
    return s&&s->verified&&!s->failed&&proof(s->proof)&&s->generation==s->proof->source_generation&&
       s->owns_source_conversion&&s->owns_source_conversion(s->content_owner,s->proof);
}
bool marvel_stage01_original_video_source_verify(MarvelStage01OriginalVideoSourceLease*s,
    const MarvelStage01OriginalVideoProof*p,void*ctx,bool(*owns)(void*,const MarvelStage01OriginalVideoProof*)){
    if(!s||s->verified||s->failed||!proof(p)||!ctx||!owns||!owns(ctx,p))return false;
    for(size_t i=1;i<p->source_pts_count;++i)if(p->source_pts[i]<=p->source_pts[i-1]||p->source_pts[i]>=p->source_duration_ticks)return false;
    *s=(MarvelStage01OriginalVideoSourceLease){.proof=p,.content_owner=ctx,.owns_source_conversion=owns,.generation=p->source_generation};
    FILE*f=tmnx_fopen(source_path,"rb");uint8_t*buf=malloc(65536);MarvelSourceSHA256 h={0};uint64_t total=0;
    bool ok=f&&buf&&marvel_source_sha256_begin(&h);
    while(ok&&total<p->source_extent){
        size_t want=p->source_extent-total<65536?(size_t)(p->source_extent-total):65536;
        size_t n=fread(buf,1,want,f);
        if(n!=want||ferror(f)||!marvel_source_sha256_append(&h,buf,n)){ok=false;break;}
        total+=n;
    }
    uint8_t actual[32];
    if(ok)ok=total==p->source_extent&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&marvel_source_sha256_end(&h,actual)&&
       !memcmp(actual,p->source_sha,32);
    if(f&&fclose(f))ok=false;
    free(buf);s->verified=ok;s->failed=!ok;return ok&&source_live(s);
}
static bool fail(MarvelStage01NativeOpeningVideo*v){if(v)v->failed=true;return false;}
static bool live(const MarvelStage01NativeOpeningVideo*v){
    return v&&v->prepared&&!v->failed&&v->ops&&v->context&&source_live(v->source)&&
       v->ops->owns_actual_video_context(v->ops->ctx,v->context,v->source);
}
static uint16_t pow2(uint16_t x){uint16_t v=8;while(v<x&&v<512)v*=2;return v;}
bool marvel_stage01_native_opening_video_create(MarvelStage01NativeOpeningVideo*v,
    const MarvelStage01OriginalVideoSourceLease*s,const MarvelStage01NativeOpeningVideoOps*o,
    MarvelOriginalFrontendAudio*endpoint,const MarvelOriginalVideoAudioOps*a,uint64_t context){
    if(!v||v->prepared||v->failed||!source_live(s)||!o||!o->owns_actual_video_context||!o->owns_texture_update||
       !o->owns_current_render||!o->owns_texture_retirement||!context||!o->owns_actual_video_context(o->ctx,context,s)||!endpoint||!a)return fail(v);
    v->source=s;v->ops=o;v->context=context;
    const MarvelStage01OriginalVideoProof*p=s->proof;
    char path[512];dataPath(p->native_key,path,sizeof path);
    v->frame_file=tmnx_fopen(path,"rb");
    if(!v->frame_file||fread(&v->hdr,1,sizeof v->hdr,v->frame_file)!=sizeof v->hdr||ferror(v->frame_file)||
       v->hdr.magic!=VIDEO_MAGIC||v->hdr.version!=VIDEO_VERSION||v->hdr.width!=p->padded_width||v->hdr.height!=p->padded_height||
       v->hdr.fps!=p->fps||v->hdr.frameCount!=p->frame_count||v->hdr.frameBytes!=p->frame_bytes||
       v->hdr.reserved[0]||v->hdr.reserved[1]||v->hdr.reserved[2]||
       !marvel_source_sha256_begin(&v->native_hash)||!marvel_source_sha256_append(&v->native_hash,&v->hdr,sizeof v->hdr))return fail(v);
    uint16_t tw=pow2(p->padded_width),th=pow2(p->padded_height);
    v->frame_buffer=malloc(p->frame_bytes);
    if(!v->frame_buffer||!o->owns_texture_update(o->ctx,context)||!C3D_TexInit(&v->texture,tw,th,GPU_ETC1))return fail(v);
    v->texture_live=true;C3D_TexSetFilter(&v->texture,GPU_LINEAR,GPU_LINEAR);
    v->sub=(Tex3DS_SubTexture){p->visible_width,p->visible_height,0.f,1.f,(float)p->visible_width/tw,1.f-(float)p->visible_height/th};
    v->displayed_frame=UINT32_MAX;v->prepared=true;
    /* Actual original soundtrack owner uses the same shared native
     * endpoint; no second audio subsystem or stock music alias. */
    if(!marvel_original_video_audio_prepare(&v->audio,endpoint,context,&p->audio,a))return fail(v);
    return true;
}
static bool read_to(MarvelStage01NativeOpeningVideo*v,uint32_t due){
    const MarvelStage01OriginalVideoProof*p=v->source->proof;
    if(due>=p->frame_count||!v->frame_file||v->file_verified||due<v->frames_read)return false;
    while(v->frames_read<=due){
        uint32_t i=v->frames_read;uint8_t digest[32];
        if(fread(v->frame_buffer,1,p->frame_bytes,v->frame_file)!=p->frame_bytes||ferror(v->frame_file)||
           !marvel_source_sha256_append(&v->native_hash,v->frame_buffer,p->frame_bytes))return false;
        marvel_source_sha256(v->frame_buffer,p->frame_bytes,digest);
        if(memcmp(digest,p->frame_sha[i],32))return false;
        ++v->frames_read;
    }
    if(v->frames_read==p->frame_count){
        uint8_t digest[32];FILE*f=v->frame_file;
        bool ok=fgetc(f)==EOF&&feof(f)&&!ferror(f)&&v->native_hash.bytes==p->native_extent&&
            marvel_source_sha256_end(&v->native_hash,digest)&&!memcmp(digest,p->native_sha,32);
        if(fclose(f))ok=false;
        v->frame_file=NULL;if(!ok)return false;v->file_verified=true;
    }
    /* Every due source frame including native skipped frames was physically
     * read/hash-verified; publish only the last actual due frame. */
    if(!v->ops->owns_texture_update(v->ops->ctx,v->context)||!v->texture_live||!v->texture.data)return false;
    uint32_t row=(uint32_t)p->padded_width/8u*32u,texrow=(uint32_t)v->texture.width/8u*32u,rows=p->padded_height/8u;
    if((uint64_t)rows*texrow>v->texture.size)return false;
    for(uint32_t y=0;y<rows;++y)memcpy((uint8_t*)v->texture.data+y*texrow,v->frame_buffer+y*row,row);
    GSPGPU_FlushDataCache(v->texture.data,(size_t)rows*texrow);
    v->displayed_frame=due;v->has_frame=true;++v->frames_uploaded;return true;
}
bool marvel_stage01_native_opening_video_volume(MarvelStage01NativeOpeningVideo*v,float gain){
    return (live(v)&&!v->stopped&&marvel_original_video_audio_volume(&v->audio,gain))||fail(v);
}
bool marvel_stage01_native_opening_video_muted(MarvelStage01NativeOpeningVideo*v,bool muted){
    return (live(v)&&!v->stopped&&marvel_original_video_audio_muted(&v->audio,muted))||fail(v);
}
bool marvel_stage01_native_opening_video_play(MarvelStage01NativeOpeningVideo*v){
    if(!live(v)||v->playing||v->stopped||v->has_frame||!read_to(v,0)||!marvel_original_video_audio_play(&v->audio))return fail(v);
    v->playing=true;return true;
}
bool marvel_stage01_native_opening_video_tick(MarvelStage01NativeOpeningVideo*v){
    if(!live(v))return fail(v);
    if(!v->playing)return true;
    const MarvelStage01OriginalVideoProof*p=v->source->proof;
    if(!marvel_original_video_audio_tick(&v->audio,&v->clock)||v->clock.output_frames>p->audio.frames)return fail(v);
    /* Actual physical native mixed source sample cursor, NOT queued or
     * assumed wall-clock duration. Select only actual independent source
     * decoded image PTS (which need not be contiguous): source-proved
     * repeats hold the actual current frame; no reconstructed imagery. */
    uint64_t tick=v->clock.output_frames*p->fps/p->audio.sample_rate;
    size_t lo=0,hi=p->source_pts_count;
    while(lo<hi){size_t mid=lo+(hi-lo)/2;if(p->source_pts[mid]<=tick)lo=mid+1;else hi=mid;}
    if(!lo)return fail(v);
    uint32_t due=(uint32_t)(lo-1u);
    if(due>v->displayed_frame&&!read_to(v,due))return fail(v);
    if(v->clock.natural_end){
        if(v->clock.native_playing||v->clock.output_frames!=p->audio.frames||
           v->clock.completed_source_frames!=p->audio.frames||v->frames_read!=p->frame_count||
           !v->file_verified||v->displayed_frame!=p->frame_count-1u)return fail(v);
        v->natural_end=true;v->playing=false;
    }
    return true;
}
bool marvel_stage01_native_opening_video_state(MarvelStage01NativeOpeningVideo*v,unsigned*out){
    if(!live(v)||!out)return false;
    *out=v->playing?1:0;return true;
}
bool marvel_stage01_native_opening_video_draw(MarvelStage01NativeOpeningVideo*v){
    if(!live(v))return fail(v);
    if(!v->playing)return true; /* actual source VideoPlayer stopped */
    float w,h;
    if(!v->has_frame||!v->texture_live||!v->ops->owns_current_render(v->ops->ctx,v->context,&w,&h)||
       !isfinite(w)||!isfinite(h)||w<=0||h<=0)return fail(v);
    const MarvelStage01OriginalVideoProof*p=v->source->proof;
    float scale=fminf(w/p->visible_width,h/p->visible_height);
    C2D_Image image={&v->texture,&v->sub};
    /* Original VideoContext.Render centered texture, min screen scale. */
    if(!C2D_DrawImageAt(image,(w-p->visible_width*scale)*.5f,(h-p->visible_height*scale)*.5f,0.f,NULL,scale,scale))return fail(v);
    ++v->render_visits;return true;
}
bool marvel_stage01_native_opening_video_stop(MarvelStage01NativeOpeningVideo*v){
    if(!live(v))return fail(v);
    ++v->source_stop_visits;
    /* Original VideoContext skipping calls Stop then Done ctor calls Stop
     * again. On already stopped native decoder, real no-op; never release
     * a different current shared endpoint/channel. */
    if(v->stopped)return true;
    if(!marvel_original_video_audio_stop(&v->audio))return fail(v);
    v->playing=false;v->stopped=true;return true;
}
bool marvel_stage01_native_opening_video_dispose(MarvelStage01NativeOpeningVideo*v){
    if(!live(v)||v->playing||!v->ops->owns_texture_retirement(v->ops->ctx,v->context)||
       !marvel_original_video_audio_dispose(&v->audio))return fail(v);
    if(v->frame_file&&fclose(v->frame_file))return fail(v);
    v->frame_file=NULL;
    if(v->texture_live)C3D_TexDelete(&v->texture);
    free(v->frame_buffer);v->frame_buffer=NULL;v->texture_live=false;v->prepared=false;
    return true;
}
