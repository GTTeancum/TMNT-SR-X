/* Read-only source data fixture. Exact existing V24 MLY/MAUD and original
 * retained file proof. No actual Popup, voice or native endpoint. */
#define main prior_input_fixture
#include "verify_original_popup_audio_source_inputs.c"
#undef main
#include "marvel_original_popup_confirm_source.h"
int main(int argc,char**argv){
    assert(argc==3);root=argv[1];
    MarvelCookedBytes settings=read_file(argv[2]);
    MarvelCookedBytes maud=load("manifest/OriginalAudio.maud","df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997");
    MarvelCookedBytes mly=load("manifest/OriginalAudioLayers.mly","b3d5bac95327e424c3779ea21e0b2df65183887ba3db321b6aad0986280cd3a7");
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalLayerCatalog l={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat_auth,NULL)&&
       marvel_original_layer_catalog_admit(&l,&c,mly,layer_auth,NULL));
    const char*k="SFX/UI/Confirm";int32_t h=-1;MarvelOriginalAudioEvent e;
    assert(marvel_original_audio_find_event(&c,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)},false,&h)&&
        marvel_original_audio_event_by_handle(&c,h,&e));
    MarvelOriginalPcmResident r[2]={{0}};bool found[2]={false,false};const unsigned subs[]={1962,181};
    for(size_t a=0;a<l.count;a++){MarvelOriginalLayerPlan p;assert(marvel_original_layer_plan_at(&l,a,&p));
      for(size_t b=0;b<p.direct+p.alternatives;b++){MarvelOriginalLayerRow x;assert(marvel_original_layer_read_row(&l,&p,b,&x));
       for(unsigned i=0;i<2;i++)if(x.subsound==subs[i]&&!found[i]){
        assert(marvel_original_pcm_resident_load(r+i,&x.pcm,x.pcm.extent));found[i]=true;}}}
    assert(found[0]&&found[1]);MarvelOriginalPopupConfirmSource out;
    assert(marvel_original_popup_confirm_inputs(&l,r,2,&e,&out)&&out.generation==1&&out.event.handle==h&&
        out.source_controller_point==-6.5f&&out.source_mapping_point==-6.5f&&out.source_pause==0&&
        out.source_master_base==-10.f&&out.source_downstream_static==-17.f&&out.source_timeline==0&&
        out.source_property_method==2&&out.source_property_type==1&&out.rows[0].resident==r&&out.rows[1].resident==r+1&&
        out.rows[0].pcm.frames==38400&&out.rows[1].pcm.frames==2400&&out.rows[0].pitch_semitones==0.f&&out.rows[1].pitch_semitones==-1.f);
    assert(!marvel_original_popup_confirm_inputs(&l,r,1,&e,&out));
    MarvelOriginalAudioEvent bad=e;bad.guid[0]^=1;assert(!marvel_original_popup_confirm_inputs(&l,r,2,&bad,&out));
    bad=e;bad.plan=1;assert(!marvel_original_popup_confirm_inputs(&l,r,2,&bad,&out));
    r[0].proof.sha256[0]^=1;assert(!marvel_original_popup_confirm_inputs(&l,r,2,&e,&out));r[0].proof.sha256[0]^=1;
    r[1].proof.source_generation++;assert(!marvel_original_popup_confirm_inputs(&l,r,2,&e,&out));r[1].proof.source_generation--;
    for(unsigned i=0;i<2;i++)marvel_original_pcm_resident_release(r+i);
    free((void*)settings.data);free((void*)maud.data);free((void*)mly.data);
    puts("Confirm exact original retained sample inputs accepted; wrong event/hash/generation/missing sample denied. No gain or playback published.");
    return 0;
}
