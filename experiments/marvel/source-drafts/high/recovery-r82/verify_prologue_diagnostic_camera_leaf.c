/* Explicit isolated host source fixture. Native Scene carrier allocator
 * and append source are real C; diagnostic source scope/renderer/actor
 * callbacks are test-only. No actual ContentManager/Scene root. */
#include "marvel_product_prologue_camera.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct Fixture {MarvelProloguePhysicalCamera*c;unsigned step,parts,resolutions,editor,renderer,bounds,stores,faults;} Fixture;
static bool source(void*u,const MarvelProloguePhysicalCamera*c,MarvelPrologueCameraVisit v,unsigned round){
 Fixture*f=u;return c==f->c&&!round&&c->layer->diagnostic&&(v==MARVEL_PROLOGUE_CAMERA_CTOR||v==MARVEL_PROLOGUE_CAMERA_APPEND);
}
static bool part(void*u,MarvelProloguePhysicalCamera*c,MarvelPrologueCameraCtorPart k,const void*ptr){
 Fixture*f=u;assert(c==f->c&&ptr&&k==++f->parts);
 if(k<MPCC_FADER){assert(!c->native.obj.active&&!c->native.obj.disposed&&c->native.obj.name==NULL);const MarvelPrologueCameraList*l=ptr;assert(!l->items&&!l->count&&!l->capacity);}
 else assert(f->step==2&&ptr==&c->fader&&c->fader.color[3]==255);
 return true;
}
static bool ctor(void*u,MarvelProloguePhysicalCamera*c){
 Fixture*f=u;assert(f->parts==MPCC_TARGETS&&!f->step&&!c->native.obj.active&&!c->native.obj.disposed);
 c->native.obj.active=true;c->native.obj.startActive=true;c->native.obj.name="";c->native.obj.disposed=true;++f->step;return true;
}
static bool editor(void*u,const MarvelProloguePhysicalCamera*c,bool*out){
 Fixture*f=u;assert(c==f->c&&(f->editor==0?f->step==1&&f->parts==MPCC_TARGETS:f->step==2&&f->parts==MPCC_FADER));++f->editor;++f->step;*out=false;return true;
}
static bool renderer(void*u,const MarvelProloguePhysicalCamera*c,bool*out){
 Fixture*f=u;assert(c==f->c&&f->step==3&&!f->renderer&&f->editor==2);++f->renderer;*out=true;return true;
}
static bool size(void*u,const MarvelProloguePhysicalCamera*c,float*w,float*h){
 Fixture*f=u;assert(c==f->c&&f->renderer==1);++f->renderer;*w=480;*h=270;return true;
}
static bool resolution(void*u,const MarvelProloguePhysicalCamera*c,float*w,float*h){
 Fixture*f=u;assert(c==f->c&&f->renderer==2&&f->resolutions<2);++f->resolutions;*w=480;*h=270;return true;
}
static bool boundaries(void*u,const MarvelProloguePhysicalCamera*c,MarvelOriginalGameCameraBoundaries*out){
 Fixture*f=u;assert(c==f->c&&f->resolutions==2&&!f->bounds&&!c->layer->scene->map&&!c->layer->scene->camera);++f->bounds;*out=(MarvelOriginalGameCameraBoundaries){0};return true;
}
static bool store(void*u,MarvelProloguePhysicalCamera*c,Vec3 p,bool dirty){
 Fixture*f=u;assert(c==f->c&&f->bounds==1&&!f->stores&&!p.x&&!p.y&&!p.z&&!dirty);++f->stores;return true;
}
static bool prefix(void*u,MarvelProloguePhysicalCamera*c){
 Fixture*f=u;assert(c==f->c&&f->renderer==2&&f->parts==7&&c->native.obj.disposed);c->native.obj.name=c->name;
 return marvel_product_prologue_camera_set_position(c,(Vec3){0,0,0});
}
static void fault(void*u,MarvelProloguePhysicalCamera*c){Fixture*f=u;assert(c==f->c);++f->faults;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};
 MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s)&&c.object_count==67);
 const MarvelStage01TypedActor*a=c.objects+2;
 assert(a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA&&a->common.starts_active&&!a->common.x&&!a->common.y&&!a->common.z&&!a->common.render_priority.size&&
 marvel_cooked_string_equals(a->common.instance_properties,"Name,InstanceProperties")&&marvel_cooked_string_equals(a->common.name,"BeatEmUpCamera")&&
 marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.BeatEmUpCameraReadWriter"));
 Scene*scene=calloc(1,sizeof *scene);assert(scene);
 MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.diagnostic=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=a};
 MarvelProloguePhysicalData d={.typed=a,.game_object_template="",.scene_owner="",.member=3,.incarnation=1,.saveable=true};
 Fixture g={0};MarvelPrologueCameraOps o={.ctx=&g,.owns_source=source,.read_base_source=prefix,.read_editor=editor,.read_render_size=size,.read_game_resolution=resolution,.position_boundaries=boundaries,.store_position_dirty=store,.fault=fault,
 .diagnostic_ctor_part=part,.diagnostic_construct_base=ctor,.diagnostic_renderer_present=renderer};
 MarvelPrologueLayerItem item={0};
 assert(marvel_product_prologue_camera_construct(&g.c,&l,&d,&o,&item)&&g.parts==7&&g.resolutions==2&&g.stores==1&&g.editor==2&&g.renderer==2&&!g.faults);
 assert(g.c->permit_bound_collisions&&g.c->screen_bottom==.6f&&g.c->targets.count==0&&g.c->start_faded_out&&g.c->motion.force_reset&&g.c->native.obj.disposed&&!g.c->native.obj.initialized&&!scene->camera);
 assert(marvel_product_prologue_camera_set_game_object(g.c)&&marvel_product_prologue_camera_set_empty_template(g.c)&&marvel_product_prologue_camera_append(g.c)&&marvel_product_prologue_camera_owns(g.c,&item));
 assert(scene->objectCount==1&&scene->levelCount==1&&scene->objects[0]==&g.c->native.obj&&!scene->camera&&!scene->map);
 assert(!marvel_product_prologue_camera_set_position(g.c,(Vec3){0,0,0})&&!g.faults); /* after append diagnostic Position not admitted */
 assert(!marvel_product_prologue_camera_init(g.c)&&g.faults==1&&!g.c->native.obj.initialized&&!scene->camera);
 printf("Actual typed row2 BeatEmUpCamera source permit=1 bottom=.6; isolated host allocator/read/append, 7 list/fader allocations, 2 Editor, 2 Renderer, 2 GameResolution callbacks, unchanged zero Position; diagnostic Init refused. No actual source root or native guest.\n");
 free(g.c->group_positions);free(g.c->group_far);free(g.c->group_near);free(g.c->debug_weighted);free(g.c->name);free(g.c);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
