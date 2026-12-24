#include "marvel_original_logo_order.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
static uint32_t rd32(const uint8_t*b){return (uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;}
static uint16_t rd16(const uint8_t*b){return (uint16_t)(b[0]|(uint16_t)b[1]<<8);}
static const char*names[]={"snapshot:/IntCold","snapshot:/ExtStreets","event:/LogoScreen/DotemuLogoSFX",
    "snapshot:/ExtAlley","snapshot:/ExtWide","event:/LogoScreen/TributeLogoSFX","snapshot:/IntHive","event:/SFX/Hazards/ThanosTurret_DiagAttack"};
bool marvel_original_logo_order_admit(MarvelOriginalLogoOrder*out,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes bytes,
    void*ctx,bool(*owns)(void*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes))
{
    if(!out||out->accepted||!c||!c->accepted||!bytes.data||bytes.size<140||!owns||!owns(ctx,c,bytes))return false;
    const uint8_t*b=bytes.data;uint8_t digest[32];
    marvel_product_sha256(c->manifest.data,c->manifest.size,digest);
    if(memcmp(b,"MLGO",4)||rd16(b+4)!=1||rd16(b+6)||rd32(b+8)!=8||memcmp(b+12,digest,32))return false;
    for(unsigned i=0;i<3;i++){uint8_t any=0;for(unsigned j=0;j<32;j++)any|=b[44+32*i+j];if(!any)return false;}
    MarvelOriginalLogoOrder o={.catalog=c,.manifest=bytes,.accepted=true};size_t at=140;const uint8_t*prev=NULL;
    for(unsigned i=0;i<8;i++){
        if(bytes.size-at<26)return false;const uint8_t*r=b+at;uint16_t len=rd16(r+24);at+=26;
        if(len>bytes.size-at||strlen(names[i])!=len||memcmp(b+at,names[i],len)||rd32(r+16)!=i||
           !(rd32(r+20)&1)||(prev&&memcmp(prev,r,16)>=0))return false;prev=r;
        if(i==2||i==5||i==7){MarvelOriginalAudioEvent e;int32_t handle;
            if(!marvel_original_audio_find_event(c,(MarvelCookedBytes){b+at+7,len-7},false,&handle)||handle<=0||
               !marvel_original_audio_event_by_handle(c,handle,&e)||e.bank!=0||memcmp(e.guid,r,16))return false;
            if(i==2||i==5){unsigned j=i==2?0:1;MarvelOriginalAudioPlan p;MarvelOriginalAudioVariant v;
                if(!marvel_original_audio_read_plan(c,&e,&p)||p.variants!=1||p.selection||p.loop_kind||p.automation||
                   !marvel_original_audio_read_variant(c,&e,&p,0,&v)||v.subsound!=(j==0?1:5))return false;
                o.handles[j]=handle;memcpy(o.guids[j],r,16);
            }
        }at+=len;
    }
    if(at!=bytes.size)return false;*out=o;return true;
}
bool marvel_original_logo_source_index(const MarvelOriginalLogoOrder*o,const char*name,int32_t*index,int32_t*handle)
{
    if(!o||!o->accepted||!o->catalog||!o->catalog->accepted||!name||!index||!handle)return false;
    if(!*name){*index=-1;return marvel_original_audio_find_event(o->catalog,(MarvelCookedBytes){(const uint8_t*)name,0},false,handle)&&*handle==-1;}
    unsigned i;if(!strcmp(name,"LogoScreen/DotemuLogoSFX"))i=0;
    else if(!strcmp(name,"LogoScreen/TributeLogoSFX"))i=1;else return false;
    MarvelOriginalAudioEvent e;if(!marvel_original_audio_event_by_handle(o->catalog,o->handles[i],&e)||memcmp(e.guid,o->guids[i],16)||
       !marvel_cooked_string_equals(e.name,name)||e.bank!=0)return false;
    *index=i==0?2:5;*handle=o->handles[i];return true;
}
