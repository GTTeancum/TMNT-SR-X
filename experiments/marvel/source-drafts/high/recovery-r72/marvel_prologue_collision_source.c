#include "marvel_prologue_collision_source.h"
/* Original ParisEngine #13573 CollisionMaskData static initialization:
 * 32 int32 entries, FieldRVA12614 @0xbc860; exact 128B source SHA256
 * 8f8e6403341c934db44babfdddaf3aa8a34c8d55d6aa30a126d7139681060116.
 * Do not admit arbitrary extra IDs in this currently exact Prologue scope. */
static const uint32_t masks[32]={131,131,2,256,128,4096,8192,0,11,64,272,272,512,4096,8192,0,147,0,272,272,0,4096,8192,0,163,0,0,0,0,0,0,0};
typedef struct Qualified {
 MarvelCookedTileLayer collision;
 unsigned seen;
 bool qualified;
} Qualified;
static bool tile(void*u,size_t i,const MarvelCookedTileLayer*l)
{
 Qualified*q=u;if(!q||!l||i>1||q->seen&(1u<<i)||l->version!=3||l->width!=357||l->height!=36||l->tile_scale!=8||l->tile_size!=8||l->encoding||l->tileset_width||!l->hidden)return false;
 if(i==0){
    if(l->auto_collisions||l->tileset_info.size||!marvel_cooked_string_equals(l->description,"Collision")||!marvel_cooked_string_equals(l->tileset_asset,"Editor\\collisionkit"))return false;
    q->collision=*l;
 }else if(!l->auto_collisions||!marvel_cooked_string_equals(l->description,"Ground")||!marvel_cooked_string_equals(l->tileset_info,"tk_template")||!marvel_cooked_string_equals(l->tileset_asset,"Level\\Tileset\\tk_template"))return false;
 q->seen|=1u<<i;return true;
}
static bool objects(void*u,size_t i,MarvelCookedBytes n,bool hidden)
{
 Qualified*q=u;if(!q||i!=2||q->seen!=3||hidden||!marvel_cooked_string_equals(n,"Game Object Layer"))return false;
 q->seen|=4;return true;
}
static bool resolve(void*u,int32_t id,uint8_t effect,MarvelCookedTileMask*out)
{
 Qualified*q=u;
 if(!q||!q->qualified||!out||effect||!(id==4||id==5||id==13))return false;
 uint32_t mask=masks[id-1];
 /* Actual #16572 Effect bit1 would only swap slope bits4096/8192;
    this exact authored Prologue has effect0 throughout. */
 *out=(MarvelCookedTileMask){mask,mask};return true;
}
bool marvel_prologue_collision_heightmap(const MarvelPrologueCollisionSourceOps*o,MarvelCookedBytes k,MarvelCookedBytes b,
 MarvelCookedTileLayer*out,MarvelCookedHeight*rows,size_t count)
{
 if(!o||!o->owns_actual_playfield||!out||!rows||count!=357u*36u||b.size!=51833||
    !marvel_cooked_string_equals(k,"Level\\Playfield\\LevelPrologue\\LevelPrologue")||
    !o->owns_actual_playfield(o->ctx,k,b))return false;
 Qualified q={0};MarvelCookedPlayfield p={0};const MarvelCookedPlayfieldOps ops={.ctx=&q,.tile_layer=tile,.game_object_layer=objects};
 if(!marvel_cooked_playfield_read(b,&ops,&p)||p.version!=3||p.has_minimap||!p.is_3d||p.declared_layers!=3||p.accepted_layers!=3||q.seen!=7)return false;
 size_t counts[14]={0};
 for(int y=0;y<q.collision.height;y++)for(int x=0;x<q.collision.width;x++){
    int32_t id;uint8_t e;if(!marvel_cooked_tile_word(&q.collision,x,y,&id,&e)||e||!(id==4||id==5||id==13))return false;
    ++counts[id];
 }
 if(counts[4]!=5721||counts[5]!=6783||counts[13]!=348)return false;
 /* Original #16526 Init calls #16550 GenerateHeightMap directly for
    Is3D; it does not regenerate authored collision from Ground here. */
 q.qualified=true;
 if(!marvel_cooked_heightmap(&q.collision,resolve,&q,rows,count)||!o->owns_actual_playfield(o->ctx,k,b))return false;
 *out=q.collision;return true;
}
