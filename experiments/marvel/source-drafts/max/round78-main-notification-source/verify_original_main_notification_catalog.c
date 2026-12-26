/* Actual original typed source metadata and pure source arithmetic; no
 * SaveGame owner, input, unlock/seen mutation, achievement or file write. */
#include "marvel_original_main_notification_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
 assert(n>0);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 MarvelOriginalMainNotificationCatalog c={0};assert(marvel_original_main_notification_catalog_read((MarvelCookedBytes){b,(size_t)n},&c));
 assert(c.team_count==56&&c.corps_count==61&&c.xp[0]==0&&c.rewards[0]==0&&c.xp[1]==100&&c.rewards[1]==1&&c.xp[2]==300&&c.rewards[2]==1);
 size_t v=99;
 assert(marvel_original_main_notification_unspent(&c,0,0,0,false,&v)&&v==0);
 assert(marvel_original_main_notification_unspent(&c,99,0,0,false,&v)&&v==0);
 assert(marvel_original_main_notification_unspent(&c,100,0,0,false,&v)&&v==1);
 assert(marvel_original_main_notification_unspent(&c,300,0,0,false,&v)&&v==2);
 assert(marvel_original_main_notification_unspent(&c,300,2,3,false,&v)&&v==1);
 assert(marvel_original_main_notification_unspent(&c,0,0,2,false,&v)&&v==0);
 assert(marvel_original_main_notification_unspent(&c,0,0,0,true,&v)&&v==c.vault_count);
 assert(!marvel_original_main_notification_unspent(&c,-1,0,0,false,&v));
 MarvelOriginalMainNotificationCatalog invalid={0};assert(!marvel_original_main_notification_catalog_read((MarvelCookedBytes){b,(size_t)n-1},&invalid));
 printf("Actual typed GameSettings EOF %ld, TeamRanks %zu, CorpsFiles %zu, VaultItems %zu; original unspent arithmetic PASS\n",n,c.team_count,c.corps_count,c.vault_count);
 free(b);
}
