#include "marvel_source_fna_cache.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 MarvelSourceFnaCache c={0};uint64_t serial=100;int tex=1,fx=2,x=3;
 assert(marvel_source_fna_construct(&c,10,11,&serial)&&c.dictionary_identity==101&&c.disposable_identity==102);
 assert(c.loaded_count==0&&c.disposable_count==0);
 const MarvelFnaObjectEntry*e=NULL;assert(marvel_source_fna_lookup(&c,"Global\\pixel",&e)&&!e);
 assert(marvel_source_fna_publish(&c,"Global\\pixel",&tex,200,MFNA_TEXTURE2D));
 assert(marvel_source_fna_owns(&c,"global/PIXEL",&tex,200,MFNA_TEXTURE2D));
 assert(marvel_source_fna_lookup(&c,"GLOBAL/pixel",&e)&&e&&e->object==&tex&&!strcmp(e->key,"Global/pixel"));
 assert(!marvel_source_fna_publish(&c,"global/pixel",&x,202,MFNA_TEXTURE2D));
 assert(!marvel_source_fna_publish(&c,"Global/Circle",&tex,203,MFNA_TEXTURE2D));
 assert(!marvel_source_fna_publish(&c,"Global/Circle",&x,200,MFNA_TEXTURE2D));
 assert(marvel_source_fna_publish(&c,"Shaders\\IndexedEffect",&fx,201,MFNA_EFFECT));
 assert(marvel_source_fna_owns(&c,"shaders/indexedeffect",&fx,201,MFNA_EFFECT));
 assert(!marvel_source_fna_owns(&c,"shaders/indexedeffect",&fx,201,MFNA_TEXTURE2D));
 assert(!marvel_source_fna_owns(&c,"shaders/indexedeffect",&tex,201,MFNA_EFFECT));
 assert(!marvel_source_fna_owns(&c,"shaders/indexedeffect",&fx,202,MFNA_EFFECT));
 assert(c.loaded_count==2&&c.disposable_count==2&&c.loaded[0].object==c.disposable[0].object&&c.loaded[1].object==c.disposable[1].object);
 puts("HOST FNA base actual source semantics fixture: distinct dictionary/list identities, normalized case-insensitive hit, distinct Texture2D/Effect rows and same IDisposable order, six wrong key/object/type/identity negatives PASS");
 for(size_t i=0;i<c.loaded_count;i++)free(c.loaded[i].key);free(c.loaded);free(c.disposable);
}
