/* Host-only exact native static .t3x decoder. Reuse existing native
 * Animator sheet check and actual Xbox codec, no fabricated image. */
#define main marvel_owned_animation_reader_main
#include "marvel_level01_decor_native_readback.c"
#undef main
int main(int argc,char **argv)
{
 if(argc!=4||(strcmp(argv[3],"0")&&strcmp(argv[3],"1")))return 2;
 SheetSize extent={0};
 return check_sheet(argv[1],argv[2],!strcmp(argv[3],"1"),&extent)?0:1;
}
