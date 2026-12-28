#define main previous_r200_fixture_main
#include "verify-original-scene-init-before-reset.c"
#undef main
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
typedef struct Combined{
 F f;int extra[32];Ref captured,current_map;int32_t captured_flag;MarvelOriginalListOfUniqueRef child;Ref occurrence;
 unsigned child_done;bool bad_type,deny_receiver;
 MarvelOriginalListOfUniqueCtorOps childops;
}Combined;
static Ref xr(Combined*c,int i){return(Ref){&c->extra[i],100u+(uint64_t)i};}
static bool fresh_map(void*p,Ref manager,Ref*out){Combined*c=p;assert(owns_collision(p,manager));*out=xr(c,(int)c->f.maps++);c->current_map=*out;return visit(&c->f,'M');}
static bool clear_map(void*p,Ref r){Combined*c=p;assert(eq(r,xr(c,0)));return visit(&c->f,'C');}
static bool no_legacy(void*p,Ref*out){(void)p;(void)out;assert(0&&"explicit typed binding must not invoke old new-list callback");return false;}
static bool own_child(void*p,const MarvelOriginalListOfUniqueRef*r,Ref occ){Combined*c=p;return c->f.own&&!c->deny_receiver&&eq(r->collection,c->child.collection)&&eq(r->element_type,c->child.element_type)&&eq(occ,c->occurrence);}
static bool new_receiver(void*p,Ref manager,Ref e,Ref m,int32_t x,uint32_t spec,MarvelOriginalListOfUniqueRef*out,Ref*occ,const MarvelOriginalListOfUniqueCtorOps**ops){
 Combined*c=p;assert(owns_collision(p,manager)&&eq(e,ref(&c->f,5))&&eq(m,c->current_map)&&x==flag(c->f.adds)&&spec==1202u);
 if(!visit(&c->f,'N'))return false;
 c->captured=m;c->captured_flag=x;c->child=(MarvelOriginalListOfUniqueRef){ref(&c->f,6+(int)c->f.new_lists),xr(c,c->bad_type?31:10)};
 c->occurrence=xr(c,11+(int)c->f.new_lists++);*out=c->child;*occ=c->occurrence;*ops=&c->childops;return true;
}
static bool owns_receiver(void*p,Ref manager,Ref e,Ref m,int32_t x,uint32_t spec,const MarvelOriginalListOfUniqueRef*r,Ref occ){
 Combined*c=p;return owns_collision(p,manager)&&eq(e,ref(&c->f,5))&&eq(m,c->captured)&&x==c->captured_flag&&spec==1202u&&eq(r->element_type,xr(c,10))&&own_child(p,r,occ);
}
static bool child_newlist(void*p,Ref type,Ref*out){Combined*c=p;assert(eq(type,xr(c,10)));*out=xr(c,15+(int)c->f.new_lists*2);return visit(&c->f,'l');}
static bool child_wlist(void*p,Ref r,Ref v){Combined*c=p;assert(eq(r,c->child.collection)&&eq(v,xr(c,15+(int)c->f.new_lists*2)));return visit(&c->f,'L');}
static bool child_newset(void*p,Ref type,Ref*out){Combined*c=p;assert(eq(type,xr(c,10)));*out=xr(c,16+(int)c->f.new_lists*2);return visit(&c->f,'p');}
static bool child_wset(void*p,Ref r,Ref v){Combined*c=p;assert(eq(r,c->child.collection)&&eq(v,xr(c,16+(int)c->f.new_lists*2)));return visit(&c->f,'P');}
static bool child_base(void*p,Ref r){Combined*c=p;assert(eq(r,c->child.collection));if(!visit(&c->f,'b'))return false;++c->child_done;c->current_map=xr(c,25);return true;}
static bool add_captured(void*p,Ref m,int32_t x,Ref l){Combined*c=p;assert(eq(m,c->captured)&&!eq(m,c->current_map)&&x==c->captured_flag&&eq(l,c->child.collection)&&c->child_done==c->f.adds+1);if(!visit(&c->f,'A'))return false;++c->f.adds;return true;}
static void reset(Combined*c){memset(c,0,sizeof*c);c->f.own=true;c->f.values=3;c->childops=(MarvelOriginalListOfUniqueCtorOps){c,own_child,child_newlist,child_wlist,child_newset,child_wset,child_base};}
static MarvelOriginalRepresentativeResult run_composed(Combined*c,bool mismatch){
 MarvelOriginalCollisionInitOps o=cops(&c->f);
 o.ctx=c;o.get_collision_type_cache_field=fresh_map;o.clear_dictionary=clear_map;o.new_rigid_body_list=no_legacy;o.dictionary_add=add_captured;
 MarvelOriginalCollisionInitUniqueBinding b={mismatch?NULL:c,new_receiver,owns_receiver};o.unique_binding=&b;
 return marvel_original_collision_manager_init(ref(&c->f,0),&o);
}
int main(void){
 Combined c;reset(&c);const char*trace="MCTVXEniMNlLpPbAniMNlLpPbAniMNlLpPbAnD";
 T(run_composed(&c,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(c.f.trace,trace))fprintf(stderr,"actual %s\n",c.f.trace);
 T(!strcmp(c.f.trace,trace)&&c.child_done==3&&c.f.adds==3&&c.f.maps==4&&c.f.opened==c.f.closed);
 for(unsigned i=1;i<=c.f.used;i++){Combined x;reset(&x);x.f.fail=i;T(run_composed(&x,false)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.f.opened==x.f.closed);}
 reset(&c);c.f.values=0;T(run_composed(&c,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(c.f.trace,"MCTVXEnD")&&!c.f.new_lists);
 reset(&c);c.bad_type=true;T(run_composed(&c,false)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"MCTVXEniMND")&&!c.f.adds);
 reset(&c);c.deny_receiver=true;T(run_composed(&c,false)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"MCTVXEniMND")&&!c.f.adds);
 reset(&c);c.childops.ctx=NULL;T(run_composed(&c,false)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"MCTVXEniMND")&&!c.f.adds);
 reset(&c);T(run_composed(&c,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(c.f.trace,"MCTVXEniMD")&&!c.f.adds);
 printf("PASS %u original CollisionManager.Init direct ListOfUnique source checks\n",checks);
}
