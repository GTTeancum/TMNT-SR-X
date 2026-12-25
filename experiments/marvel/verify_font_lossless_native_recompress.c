/* Host-only exact texture-byte proof, linked with actual Xbox
 * xbox/render/textures.c and source/lz11.c, gc-sections. Private input
 * files are user-authorized already-converted T3X. No native residency. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern bool tmnxTextureDecompress(const uint8_t*,size_t,uint8_t*,size_t);
static uint8_t *read_file(const char*p,size_t*n){
 FILE*f=fopen(p,"rb");if(!f)return NULL;
 bool ok=!fseek(f,0,SEEK_END);long z=ok?ftell(f):-1;
 if(z<=0||z>4*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return NULL;}
 uint8_t*b=malloc((size_t)z);ok=b&&fread(b,1,(size_t)z,f)==(size_t)z&&fgetc(f)==EOF&&!ferror(f);
 if(fclose(f))ok=false;
 if(!ok){free(b);return NULL;}*n=(size_t)z;return b;
}
int main(int argc,char**argv){
 if(argc!=3)return 2;
 size_t an=0,bn=0;uint8_t*a=read_file(argv[1],&an),*b=read_file(argv[2],&bn),*x=NULL,*y=NULL;
 bool ok=false;
 if(!a||!b||an<5||bn<5)goto done;
 size_t off=5+12*(a[0]+256u*a[1]);unsigned w=1u<<((a[2]&7)+3),h=1u<<(((a[2]>>3)&7)+3);
 if(w!=512||h!=512||a[3]||a[4]||off+4>an||off+4>bn||memcmp(a,b,off)||a[off]||((b[off]&127)!=0x11))goto done;
 size_t bytes=(size_t)w*h*4;
 if(an!=off+4+bytes)goto done;
 x=malloc(bytes);y=malloc(bytes);if(!x||!y)goto done;
 ok=tmnxTextureDecompress(a+off,an-off,x,bytes)&&tmnxTextureDecompress(b+off,bn-off,y,bytes)&&!memcmp(x,y,bytes);
 if(ok)printf("Actual native host Xbox decoder identical T3X header + %zu ABGR bytes; raw=%zu compressed=%zu\n",bytes,an,bn);
done:free(x);free(y);free(a);free(b);return ok?0:1;
}
