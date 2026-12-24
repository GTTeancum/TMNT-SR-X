/* Strict source input census for reached original GameInfoPreloadables.
 * No native pool registration, implicit runtime visits or source readiness. */
#include "cooked_game_settings.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void show(MarvelCookedBytes b){if(b.size){assert(b.data&&b.size<5000);printf("%.*s",(int)b.size,(const char*)b.data);}}
static bool field(void*u,const MarvelCookedGlobalField*f){
 (void)u;
 const char*k=f->list?f->list:f->name;
 if(strncmp(k,"ParticleHit",11)&&strcmp(k,"KOFallenHeroPath"))return true;
 if(f->kind==MARVEL_GLOBAL_LIST_COUNT){printf("%s count=%zu\n",k,f->u.count);return true;}
 if(f->kind!=MARVEL_GLOBAL_STRING)return false;
 printf("%s [%zu] ",k,f->index);show(f->u.text[0]);putchar('\n');return true;
}
static bool damage(void*u,size_t i,const MarvelCookedDamageType*d){
 (void)u;printf("DamageType [%zu] ",i);show(d->name);
 printf(" Slow=%d:%d:",d->can_inflict_slowed,d->slowed_fx_pool);show(d->slowed_fx);
 printf(" Cosmic=%d:%d:",d->can_inflict_cosmic_hold,d->cosmic_hold_fx_pool);show(d->cosmic_hold_fx);
 printf(" Burning=%d:",d->burning_fx_pool);show(d->burning_fx);putchar('\n');return true;
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 MarvelCookedGameSettingsOps ops={.field=field,.damage=damage};MarvelCookedStage01Globals g;MarvelCookedGameSettingsIssue e;
 assert(marvel_cooked_game_settings_read((MarvelCookedBytes){b,(size_t)n},&ops,&g,&e)==MARVEL_GAME_SETTINGS_OK);
 printf("Strict original GameSettings exact EOF %ld bytes; DamageType rows=%zu; input census only\n",n,g.damage_count);free(b);return 0;}
