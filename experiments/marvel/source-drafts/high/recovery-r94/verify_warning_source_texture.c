/* Host actual original named raw and exact retained MMTX metadata.
 * No process source cache/GraphicsDevice/native physical import proof. */
#include "marvel_warning_source_texture.h"
#include "marvel_frontend_raw_content_owner.h"
#include "cooked_stage01_frontend_menu.h"
#include <zlib.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned opens;
FILE*tmnx_fopen(const char*p,const char*m){FILE*f=fopen(p,m);if(f)++opens;return f;}
static const char key[]="Menu\\Window\\CountdownNinePatch";
static void popup(const char*root){
 char path[1024];assert(snprintf(path,sizeof path,"%s/Menu/Project/Popup.zpbn",root)>0);
 FILE*f=fopen(path,"rb");assert(f);uint8_t raw[1195],b[3453];
 assert(fread(raw,1,sizeof raw,f)==1194&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=1194,.next_out=b,.avail_out=3453};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==1194&&z.total_out==3452&&inflateEnd(&z)==Z_OK);
 assert(mrpc_sha((MarvelCookedBytes){b,3452},"c86620bf80e0d6b0d662da1abde480680d46aca720d9069c888928c4d396341e"));
 MarvelFrontendNode nodes[7]={0};MarvelFrontendField fields[114]={0};
 MarvelFrontendMenu menu={.nodes=nodes,.fields=fields,.capacity=7,.field_capacity=114};
 static const char popup_key[]="Menu\\Project\\Popup";
 assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)popup_key,sizeof popup_key-1},(MarvelCookedBytes){b,3452},&menu));
 assert(menu.count==7&&menu.roots==6&&menu.field_count==114&&nodes[0].parent==SIZE_MAX&&nodes[1].parent==SIZE_MAX);
 assert(marvel_cooked_string_equals(nodes[0].base.reader_name,"ParisSerializer.ColoredBoxControlReadWriter")&&!nodes[0].child_count);
 assert(marvel_cooked_string_equals(nodes[1].base.name,"Warning")&&marvel_cooked_string_equals(nodes[1].base.reader_name,"ParisSerializer.NinePatchControlReadWriter")&&nodes[1].field_count==7&&!nodes[1].child_count);
 const MarvelFrontendField*texture=fields+nodes[1].first_field+6;
 assert(!strcmp(texture->name,"TexturePath")&&texture->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(texture->value.text,key));
 assert(texture==marvel_cooked_frontend_field(&menu,1,"TexturePath"));
}
int main(int argc,char**argv){
 assert(argc==3);popup(argv[2]);FILE*f=fopen(argv[1],"rb");assert(f);
 uint8_t manifest[639];assert(fread(manifest,1,sizeof manifest,f)==638&&feof(f)&&!ferror(f)&&!fclose(f));
 MarvelCookedBytes m={manifest,638};assert(mrpc_sha(m,"d452a65782e0cca711e4e74cef628d892ea8f5bec99bb49e670b8120272df79b"));
 MarvelNativeMenuTextureOwner native={0};MarvelFrontendRawContentOwner raw={0};
 assert(marvel_native_menu_texture_prepare(&native,m,1)&&native.loaded_count==0);
 const MarvelNativeControllerTexture*t=marvel_native_menu_texture_find(&native,(MarvelCookedBytes){(const uint8_t*)key,strlen(key)});
 assert(t==native.entries+3&&!t->live&&t->width==24&&t->height==24&&t->native_width==32&&t->native_height==32&&t->decoded_bytes==4096&&t->file_bytes==4117);
 assert(marvel_frontend_raw_content_prepare(&raw,NULL,&native,argv[2],1)&&!raw.visits&&!raw.loaded&&raw.count==4);
 MarvelCookedBytes source={0},decoded={0};uint64_t gen=0;uint8_t d[2390],bad[112];
 assert(marvel_frontend_raw_content_read(&raw,key,&source,&gen)&&gen==1&&source.size==111&&opens==1&&raw.visits==1&&raw.loaded==1&&raw.source_bytes==111);
 assert(marvel_warning_source_texture_decode(source,d,sizeof d,&decoded)&&decoded.data==d&&decoded.size==2389);
 assert(marvel_frontend_raw_content_owns(&raw,key,source,gen));
 memcpy(bad,source.data,111);assert(!marvel_frontend_raw_content_owns(&raw,key,(MarvelCookedBytes){bad,111},gen));
 assert(!marvel_frontend_raw_content_owns(&raw,key,source,gen+1));
 for(size_t i=0;i<111;i++){decoded=(MarvelCookedBytes){0};assert(!marvel_warning_source_texture_decode((MarvelCookedBytes){source.data,i},d,sizeof d,&decoded));}
 bad[7]^=1;decoded=(MarvelCookedBytes){0};assert(!marvel_warning_source_texture_decode((MarvelCookedBytes){bad,111},d,sizeof d,&decoded));
 memcpy(bad,source.data,111);bad[111]=0;assert(!marvel_warning_source_texture_decode((MarvelCookedBytes){bad,112},d,sizeof d,&decoded));
 assert(opens==1&&raw.visits==1&&raw.loaded==1&&!native.loaded_count);
 assert(marvel_frontend_raw_content_release(&raw)&&marvel_native_menu_texture_release_unloaded(&native));
 puts("Popup original typed6 roots/7 controls/114 fields, row0 ColoredBox and row1 Warning TexturePath field6; Warning original raw111/decoded2389 SHA and logical24x24 complete source mip; exact MMTX4 row3 native32x32 metadata; same retained source pointer/one raw read/111 truncations, mutation, appended and wrong identity rejects PASS (host only)");
}
