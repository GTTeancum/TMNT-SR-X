/* Separate native TEST-ONLY fixture installer, never product root.
 * The exact single generated fixture header stays private and is compiled
 * only after independent original source key/codec/hash verification.
 * Host uses an independently verified disposable blank diagnostic HDD copy.
 * No original SaveGame, input, user save or legal decision. */
#ifndef TMNX_MARVEL_TEST_ONLY_PRIVATE_SEED
#error "test-only private own-port fixture scope required"
#endif
#include "marvel_port_save_codec.h"
#include "marvel_source_sha256.h"
#include "tmnx-original-process.h"
#include <nxdk/mount.h>
#include <windows.h>
#include <string.h>
#include "marvel_private_seed_fixture.h" /* fixture[], fixture_sha[32], no source backup */
volatile uint32_t marvel_smoke_record[32];
static uint8_t reread[MARVEL_PORT_SAVE_CAP];
static bool exact_unaccepted(const uint8_t*data,size_t size){
 static const char name[]="TEST-ONLY-REOPEN";
 MarvelPortSaveLogical q={0};
 uint8_t hash[32];marvel_source_sha256(data,size,hash);
 return size==sizeof fixture&&!memcmp(hash,fixture_sha,sizeof hash)&&marvel_port_save_decode(data,size,&q)&&
    q.source_version==7&&q.achievement_count==35&&q.stat_count==19&&q.hero_count==15&&
    q.player_index==0&&q.save_slot==0&&q.stage_index==255&&!q.accepted_eula&&
    q.username_present&&!q.username.size&&q.player_name.size==sizeof(name)-1&&
    !memcmp(q.player_name.data,name,sizeof(name)-1)&&!q.last_story.size&&
    !q.story_count&&!q.cube_count&&!q.vault_count&&!q.corps_count;
}
int main(void){
 const uint32_t REC_BOOT=0x424f4f54u,REC_LOAD=0x4c4f4144u,REC_FAIL=0x4641494cu;
 marvel_smoke_record[0]=0x4d415256u;marvel_smoke_record[1]=REC_BOOT;
 marvel_smoke_record[2]=0x4d505331u; /* MPS1: test-only native port seed */
 MarvelPortSaveStorage writer={0},reader={0};size_t n=0;
 bool ok=false;marvel_smoke_record[3]=1;
 if(!exact_unaccepted(fixture,sizeof fixture))goto done;
 marvel_smoke_record[4]=(uint32_t)sizeof fixture;marvel_smoke_record[5]=1;
 for(unsigned i=0;i<8;i++)memcpy((void*)&marvel_smoke_record[16+i],fixture_sha+4*i,4);
 marvel_smoke_record[3]=2;
 if(!nxIsDriveMounted('D'))goto done;
 marvel_smoke_record[11]=1;
 if(!tmnxOriginalStorageStart())goto done;
 marvel_smoke_record[12]=1;
 if(!marvel_port_save_slot_absent(&writer))goto done;
 marvel_smoke_record[13]=1;
 marvel_smoke_record[6]=1;
 marvel_smoke_record[3]=3;
 if(!marvel_port_save_store_new(&writer,fixture,sizeof fixture)||!writer.created||!writer.persisted||
    !marvel_port_save_readback(&writer,fixture,sizeof fixture))goto done;
 marvel_smoke_record[7]=1;
 marvel_smoke_record[3]=4;
 if(!marvel_port_save_open_owned(&reader,reread,sizeof reread,&n)||!reader.opened||reader.created||
    !reader.persisted||n!=sizeof fixture||memcmp(reread,fixture,n)||!exact_unaccepted(reread,n)||
    !marvel_port_save_readback(&reader,reread,n))goto done;
 marvel_smoke_record[8]=1;marvel_smoke_record[9]=(uint32_t)n;marvel_smoke_record[10]=1;
 for(unsigned i=0;i<8;i++)memcpy((void*)&marvel_smoke_record[24+i],reader.digest+4*i,4);
 marvel_smoke_record[3]=100;ok=true;
 done:marvel_smoke_record[1]=ok?REC_LOAD:REC_FAIL;
 for(;;)Sleep(1000);
}
