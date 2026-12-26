#include "marvel_original_popup_confirm_source.h"
#include "marvel_original_product_audio.h"
#include <string.h>
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
bool marvel_original_popup_confirm_read(MarvelOriginalProductAudio*p,const MarvelOriginalAudioEvent*e,MarvelOriginalPopupConfirmSource*out)
{
    if(!p||!p->prepared||p->failed||!p->activated||!e||!out||!p->globals||p->globals->generation!=p->generation||
       !p->ops.owns_actual_boot_epoch||!p->ops.owns_actual_boot_epoch(p->ops.ctx,p->globals,p->generation)||
       !p->ops.qualify_actual_popup_zero_timeline||!p->ops.qualify_actual_popup_zero_timeline(p->ops.ctx,e)||
       !marvel_original_audio_init_popup_pause_zero(&p->manager,e)||p->layers.catalog!=&p->catalog||
       p->catalog.generation!=p->generation||p->frontend.catalog!=&p->catalog||p->frontend.layers!=&p->layers||
       !p->frontend.pending_live||p->frontend.pending_music||p->frontend.pending_player!=-1||
       !equal(p->frontend.pending,e->name)||
       !marvel_original_frontend_audio_shared_endpoint(&p->frontend,p->generation))return false;
    return marvel_original_popup_confirm_inputs(&p->layers,p->frontend.layer_samples,p->frontend.layer_sample_count,e,out);
}
