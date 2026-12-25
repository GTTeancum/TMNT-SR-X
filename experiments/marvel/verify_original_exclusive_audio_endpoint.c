/* Native mixer logical ownership fixture only; no original audio played. */
#include "ndsp_xbox.h"
#include <3ds.h>
#include <assert.h>
#include <stdio.h>
int main(void)
{
 int owner,foreign;bool physical=true;
 assert(tmnxAudioProductEndpointAvailable());
 assert(tmnxAudioProductEndpointInit(&owner)==0);
 assert(tmnxAudioProductEndpointRead(&owner,&physical)&&!physical);
 assert(!tmnxAudioProductEndpointRead(&foreign,&physical));
 assert(!tmnxAudioProductEndpointAvailable());
 assert(tmnxAudioProductEndpointInit(&foreign)!=0);
 assert(ndspInit()!=0);
 assert(!tmnxAudioProductEndpointRootGain(&foreign,false));
 assert(tmnxAudioProductEndpointRootGain(&owner,false));
 assert(tmnxAudioProductEndpointRootGain(&owner,true));
 assert(!tmnxAudioProductEndpointExit(&foreign));
 ndspExit(); /* unrelated stock shutdown cannot silently retire product. */
 assert(tmnxAudioProductEndpointRead(&owner,&physical)&&!physical);
 assert(tmnxAudioProductEndpointExit(&owner));
 assert(!tmnxAudioProductEndpointRead(&owner,&physical));
 assert(ndspInit()==0);ndspExit();
 assert(tmnxAudioProductEndpointAvailable());
 puts("Exclusive native logical endpoint fixture PASS; physical device not tested.");
 return 0;
}
