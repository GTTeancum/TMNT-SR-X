/* Independent HOST CLASS fixture, deliberately not a completed Main
   loader. Real supplied raw 13 localization files, source FontList8+
   Debug and raw9 typed fonts, exact original Main row34/event subrange.
   The explicit singleton/renderer/native-liveness callbacks below are
   test placeholders, not a production root or native texture lease. */
#include "marvel_recursive_menu_reader.c"
#include <assert.h>
#include <stdio.h>
#include <zlib.h>
#define B(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
static MarvelRecursiveMenuReader bridge;
static MarvelOriginalMainGameMenu root;
static MarvelNativeMenuTree tree;
static MarvelProductMenuControlRuntime controls;
static MarvelProductMenuPresenterOwner presenter;
static MarvelProductFrontendDiscProvider disc;
static MarvelProductProcessCtor process;
static MarvelProductGlobalServices globals;
static MarvelStage01ProductGlobalData data;
static MarvelProductFrontendContentOwner frontend;
static MarvelProductBootRenderer renderer;
static MarvelProductMenuDefaultController default_controller;
static MarvelProductMenuDialogOps dialog_ops;
static MarvelNativePagedFont fonts[9];
static MarvelCookedBytes loc_bytes[13],font_bytes[9],font_list;
static MarvelCookedBytes paths[8];
static char *font_keys[9];
static uint64_t serial,button_controller;
static unsigned default_getters,player_getters,editor_reads,loc_reads,renderer_reads,button_sets,button_reads,position_play_reads;
static bool deny_loc;
static MarvelOriginalBinaryReader readers[399];
static const MarvelOriginalBinaryReader*resolve(MarvelCookedBytes b){
 size_t n=0;const MarvelOriginalBinaryReaderSpec*s=marvel_original_binary_reader_specs(&n);
 for(size_t i=0;i<n;i++)if(marvel_cooked_string_equals(b,s[i].name)){readers[i].source=s+i;readers[i].identity=1000+i;readers[i].linked_type=(MarvelOriginalBinaryType){s[i].linked_assembly,s[i].linked_type_def};return readers+i;}return NULL;
}
static MarvelCookedBytes decode_key(const char*dir,MarvelCookedBytes key){
 char path[1024];assert(key.size<512&&strlen(dir)+key.size+8<sizeof path);size_t n=strlen(dir);memcpy(path,dir,n);path[n++]='/';
 for(size_t i=0;i<key.size;i++)path[n++]=(char)(key.data[i]=='\\'?'/':key.data[i]);
 memcpy(path+n,".zpbn",6);
 FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&z<16*1024*1024);rewind(f);
 uint8_t*raw=malloc((size_t)z),*out=malloc(16*1024*1024);assert(raw&&out&&fread(raw,1,(size_t)z,f)==(size_t)z&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream p={.next_in=raw,.avail_in=(uInt)z,.next_out=out,.avail_out=16*1024*1024};
 assert(inflateInit2(&p,-15)==Z_OK&&inflate(&p,Z_FINISH)==Z_STREAM_END&&p.total_in==(uLong)z&&p.total_out>0&&inflateEnd(&p)==Z_OK);
 free(raw);uint8_t*small=realloc(out,p.total_out);assert(small);return(MarvelCookedBytes){small,p.total_out};
}
static bool loc_owns(void*u,const char*k,MarvelCookedBytes b,uint64_t gen){(void)u;assert(gen==1);for(size_t i=0;i<13;i++)if(!strcmp(k,marvel_original_loc_languages[i].source_key))return b.data==loc_bytes[i].data&&b.size==loc_bytes[i].size;return false;}
static bool loc_japanese(void*u,bool v){(void)u;return !v;}
static bool loc_send(void*u){(void)u;return true;}
static void source_prepare(const char*dir){
 for(size_t i=0;i<13;i++){const char*k=marvel_original_loc_languages[i].source_key;loc_bytes[i]=decode_key(dir,(MarvelCookedBytes){(const uint8_t*)k,strlen(k)});assert(marvel_original_loc_load(&frontend.loc,i,loc_bytes[i],1));}
 frontend.loc_ops=(MarvelOriginalLocRuntimeOps){.owns_source=loc_owns,.set_japanese=loc_japanese,.send_language_changed=loc_send};
 /* Explicit host fixture language selection, not actual user selection. */
 assert(marvel_original_loc_select(&frontend.loc,0,&frontend.loc_ops)&&marvel_original_loc_index(&frontend.loc,B("mnuTitleLegal"))==453);
 frontend.loc_receipt=1;
 font_list=decode_key(dir,B("Global\\Fonts"));MarvelOriginalFontList actual={0};
 assert(marvel_original_font_list_read(font_list,paths,8,&actual)&&actual.count==8&&eq(paths[0],"Fonts\\NutshellNewsSettings")&&eq(paths[2],"Fonts\\AverageJoeSettings"));
 for(size_t i=0;i<9;i++){
  MarvelCookedBytes k=i<8?paths[i]:B("Fonts\\DebugSettings");font_bytes[i]=decode_key(dir,k);
  font_keys[i]=malloc(k.size+1);assert(font_keys[i]);memcpy(font_keys[i],k.data,k.size);font_keys[i][k.size]=0;
  MarvelOriginalFontGlyph*g=calloc(65536,sizeof*g);uint8_t seen[8192];assert(g&&marvel_original_game_font_read(font_bytes[i],g,65536,seen,&fonts[i].source));
  fonts[i].font_key=font_keys[i];fonts[i].glyph_index=malloc(65536*sizeof(int32_t));assert(fonts[i].glyph_index);
  for(size_t j=0;j<65536;j++)fonts[i].glyph_index[j]=-1;
  for(size_t j=0;j<fonts[i].source.glyph_count;j++)fonts[i].glyph_index[g[j].code]=(int32_t)j;
  fonts[i].font_index=i<8?i:SIZE_MAX;
 }
 frontend.fonts.manager=(MarvelNativeFontManager){.fonts=fonts,.list_source=font_list,.prepared_count=9,.capacity=9,.authored_list_count=8,.debug_added=true,.generation=1,.initialized=true};
 frontend.font_receipt=2;
}
/* Explicit test-only native liveness shim: raw parsed glyphs, no tiles,
   renderer or underlying typed cache lease. Actual native source metric
   function remains the production marvel_native_font_measure_line. */
bool marvel_native_paged_font_live(const MarvelNativePagedFont*f){return f>=fonts&&f<fonts+9&&f->source.glyphs&&f->source.glyph_count&&f->glyph_index;}
bool marvel_native_paged_font_glyph_read(const MarvelNativePagedFont*f,int32_t c,MarvelOriginalFontGlyph*out){
 if(!marvel_native_paged_font_live(f)||c<0||c>=65536||!out)return false;
 int32_t i=f->glyph_index[c];if(i<0||(size_t)i>=f->source.glyph_count)return false;*out=f->source.glyphs[i];return out->code==c;
}
bool marvel_product_frontend_loc_owns(const MarvelProductFrontendContentOwner*f,uint64_t receipt){return f==&frontend&&receipt==1&&marvel_original_loc_live(&f->loc,&f->loc_ops);}
bool marvel_product_frontend_fonts_owns(const MarvelProductFrontendContentOwner*f,uint64_t receipt){
 if(f!=&frontend||receipt!=2||f->fonts.manager.prepared_count!=9)return false;
 for(size_t i=0;i<9;i++)if(!marvel_native_paged_font_live(fonts+i))return false;return true;
}
bool marvel_original_main_gamemenu_visit(MarvelOriginalMainGameMenu*r,size_t i,const void*o,const MarvelOriginalBinaryReader**out){
 assert(r==&root&&i==r->completed&&i<r->plan.count&&out&&!*out);
 const MarvelMainMenuReadEvent*e=r->plan.events+i;assert(e->node==34);
 const MarvelOriginalBinaryReader*x=e->tag.size?resolve(e->tag):NULL;
 assert(!e->tag.size||x);assert(marvel_recursive_menu_owns_event(&bridge,r,e,o,x));
 r->subjects[i]=o;r->receipts[i]=x;++r->completed;*out=x;return true;
}
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*g){return g==&globals;}
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*g){return g==&globals;}
bool marvel_source_local_datetime_ticks(void*u,int64_t*out){(void)u;*out=638000000000000000LL+(int64_t)serial;return true;}
static bool fixture_guid(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedGuid*out){
 (void)u;assert(r==&bridge&&r->visit==MRMV_CTOR&&q==r->current);uint64_t i=++serial;memset(out,0,sizeof*out);memcpy(out->identity,&i,8);out->identity[6]=0x40;out->identity[8]=0x80;return true;
}
static bool owns_root(void*u,const MarvelRecursiveMenuReader*r){(void)u;return r==&bridge;}
static bool unlink(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q){(void)u;return r==&bridge&&r->visit==MRMV_UNLINK&&q->disposed&&!q->scene&&!q->creator;}
static bool write_reader(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,const MarvelOriginalBinaryReader*x){
 (void)u;return r==&bridge&&r->visit==MRMV_END_WRITE&&q->reader==x&&q->read_complete;
}
bool marvel_product_menu_default_get(MarvelProductMenuDefaultController*d,MarvelProductGlobalServices*g,uint64_t*out){
 assert(d==&default_controller&&g==&globals&&marvel_recursive_menu_owns_dialog_visit(&bridge,bridge.current,2));++default_getters;*out=999;return true;
}
bool marvel_product_global_services_player_singleton(MarvelProductGlobalServices*g){
 assert(g==&globals&&marvel_recursive_menu_owns_dialog_visit(&bridge,bridge.current,2));++player_getters;return true;
}
static bool read_editor(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,bool*out){
 (void)u;assert(r==&bridge&&q==bridge.rows+34&&marvel_recursive_menu_owns_dialog_visit(r,q,q->dialog_reset_phase));
 ++editor_reads;*out=false;return true;
}
static bool owns_parent(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q){(void)u;return r==&bridge&&marvel_recursive_menu_owns_dialog_visit(r,q,4);}
static bool read_loc_fixture(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveDialogVisit v,const MarvelOriginalLocOwner**out){
 (void)u;assert(r==&bridge&&q==bridge.rows+34&&marvel_recursive_menu_owns_dialog_source_visit(r,q,v));++loc_reads;
 if(deny_loc)return false;*out=&frontend.loc;return true;
}
static bool read_renderer_fixture(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveDialogVisit v,const MarvelProductBootRenderer**out,const MarvelNativeFontManager**m){
 (void)u;assert(r==&bridge&&q==bridge.rows+34&&marvel_recursive_menu_owns_dialog_source_visit(r,q,v));++renderer_reads;
 if(v==MRDV_RENDER_PLAY_POS){
  const MarvelNativeDialogOrdinary*p=&controls.row[34].dialog->plan;assert(p->ready&&p->count==2);
  size_t idx=position_play_reads?2:0;assert(p->font==fonts+idx);
  assert(p->lines[0].size==15&&p->lines[0].code_units==14&&p->lines[1].size==57&&p->lines[1].code_units==56);
  assert(p->lines[0].width==(idx?68:76)&&p->lines[1].width==(idx?273:296)&&p->lines[0].baseline_height==(idx?9:10)&&p->lines[1].baseline_height==(idx?9:10));
  assert(q->dialog_source_measures==75+79*position_play_reads);++position_play_reads;
 }
 *out=&renderer;*m=&frontend.fonts.manager;return true;
}
static bool set_button_fixture(void*u,uint64_t ctl){(void)u;assert(marvel_recursive_menu_owns_dialog_source_visit(&bridge,bridge.current,MRDV_BUTTON_SET)&&ctl==999);button_controller=ctl;++button_sets;return true;}
static bool read_button_fixture(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,const MarvelProductBootRenderer*rr,uint64_t*out){
 (void)u;assert(rr==&renderer&&r==&bridge&&marvel_recursive_menu_owns_dialog_source_visit(r,q,MRDV_BUTTON_MEASURE)&&button_controller==999);
 ++button_reads;*out=button_controller;return true;
}
/* None of these source providers are reached by isolated legal row34. */
static bool no_nine(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**x,uint64_t*i,const MarvelNativeControllerTexture**t,MarvelProductMenuTextureContent**c){(void)u;(void)r;(void)q;(void)k;(void)x;(void)i;(void)t;(void)c;abort();}
static bool owns_nine(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*x,uint64_t id,const MarvelNativeControllerTexture*t,const MarvelProductMenuTextureContent*c){(void)u;(void)r;(void)q;(void)k;(void)x;(void)id;(void)t;(void)c;abort();}
static bool no_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**x,uint64_t*i,MarvelFrontendAnimLease*l){(void)u;(void)r;(void)q;(void)k;(void)x;(void)i;(void)l;abort();}
static bool owns_anim(void*u,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*x,uint64_t id,const MarvelFrontendAnimLease*l){(void)u;(void)r;(void)q;(void)k;(void)x;(void)id;(void)l;abort();}
static bool init_anim(void*u,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,const void*x,uint64_t id,const MarvelFrontendAnimLease*l){(void)u;(void)r;(void)q;(void)x;(void)id;(void)l;abort();}
void animatorInit(Animator*a,const AnimSet*s){(void)a;(void)s;abort();}
bool animatorRequireMarvelClip(const Animator*a,unsigned i){(void)a;(void)i;abort();}
bool animatorBindMarvelMessages(Animator*a,const AnimMarvelMessageOps*m){(void)a;(void)m;abort();}
void animatorSetData(Animator*a,const AnimSet*s){(void)a;(void)s;abort();}
bool animatorMarvelMessageFault(const Animator*a){(void)a;abort();}
bool marvel_product_frontend_anim_owns(void*p,MarvelCookedBytes k,const MarvelFrontendAnimLease*l){(void)p;(void)k;(void)l;abort();}
bool marvel_product_frontend_anim_release(void*p,const MarvelFrontendAnimLease*l){(void)p;(void)l;abort();}
static void test(const MarvelFrontendMenu*m,bool deny){
 memset(&bridge,0,sizeof bridge);memset(&root,0,sizeof root);memset(&tree,0,sizeof tree);memset(&controls,0,sizeof controls);memset(&presenter,0,sizeof presenter);
 serial=100;deny_loc=deny;button_controller=0;default_getters=player_getters=editor_reads=loc_reads=renderer_reads=button_sets=button_reads=position_play_reads=0;
 globals.serial=&serial;globals.data=&data;globals.frontend=&frontend;
 renderer.services=&globals;renderer.prepared=renderer.prefix_ready=renderer.tail_ready=true;
 process.source_pixel_renderer=&renderer;process.paris_object_scope=1;disc.process=&process;disc.globals=&globals;
 root.disc=&disc;root.menu_object=&tree;root.locked=true;root.phase=MMG_READ;root.typed_bound=true;root.root_capacity=m->roots;
 assert(marvel_main_gamemenu_build_read_plan(&root.plan,m));size_t start=0;
 while(start<root.plan.count&&(root.plan.events[start].node!=34||root.plan.events[start].kind!=MMRC_CONTROL_BEGIN))++start;
 assert(start<root.plan.count);root.completed=start; /* isolated HOST unit fixture, earlier source events NOT executed */
 tree.id=1;tree.content_owner=2;tree.typed=m;tree.count=m->count;tree.constructing_source=true;
 tree.node[32].id=321; /* host-only typed parent backing, no actual source _parent */
 controls.globals=&globals;controls.default_controller=&default_controller;controls.dialog_ops=&dialog_ops;controls.tree=&tree;controls.presenter=&presenter;controls.prepared=true;controls.capacity=m->count;controls.row=calloc(m->count,sizeof*controls.row);
 presenter.tree=&tree;presenter.prepared=true;dialog_ops.set_actual_button_render_controller=set_button_fixture;
 MarvelRecursiveMenuOps ops={.owns_root=owns_root,.new_guid=fixture_guid,.unlink=unlink,.load_nine=no_nine,.owns_nine=owns_nine,.load_anim=no_anim,.owns_anim=owns_anim,.init_anim_data=init_anim,.owns_write_reader=write_reader,.read_dialog_editor=read_editor,.owns_dialog_parent_query=owns_parent,.read_dialog_loc_singleton=read_loc_fixture,.read_dialog_renderer_singleton=read_renderer_fixture,.read_dialog_button_controller=read_button_fixture};
 assert(marvel_recursive_menu_prepare(&bridge,&ops,&root,&controls,&presenter));bridge.running=true;
 /* Invoke only the exact original class source reader function on the
    actual row34 event subrange; never call complete menu/RootAdd. */
 bool ok=read_control(&bridge,34);MarvelRecursiveMenuRow*q=bridge.rows+34;
 MarvelProductMenuDialogOwner*d=controls.row[34].dialog;assert(d&&!tree.live&&!tree.source_initialized&&!root.root_count);
 if(deny){assert(!ok&&!q->end_read&&!q->dialog_source_plays&&loc_reads==1&&default_getters==5&&player_getters==5&&!renderer_reads);printf("Host class negative: exact first Loc.Singleton refused at Text, no Play/EndRead.\n");}
 else{
  assert(ok&&q->end_read&&bridge.completed==1&&d->source_constructed&&!d->initialized&&d->constructor_reset_visits==7);
  assert(q->dialog_loc_index==453&&q->dialog_loc_lookups==1&&q->dialog_loc_reads==3&&loc_reads==4&&q->dialog_font_index==2&&q->dialog_font_lookups==1&&q->dialog_source_plays==3&&q->dialog_render_updates==6&&position_play_reads==3);
  assert(default_getters==7&&player_getters==7&&renderer_reads==11&&button_sets==3&&button_reads==237&&button_reads==q->dialog_source_measures);
  assert(d->played&&!d->done&&d->wait_for_next&&d->current_line==1&&d->current_letter==0&&d->current_block==0&&d->text_size==73);
  assert(q->dialog_lines.count==2&&q->dialog_end_colors.count==2&&q->dialog_font_current_identity==q->values[23].identity);
  const MarvelRecursiveDialogLineColor*colors=q->dialog_end_colors.rows;assert(colors[0].key==0&&!colors[0].has_value&&colors[1].key==1&&!colors[1].has_value);
  assert(q->dialog_play_controller==999&&q->dialog_lines.rows==d->plan.lines);
  const MarvelFrontendField *box=marvel_cooked_frontend_field(m,34,"BoxSize"),*offset=marvel_cooked_frontend_field(m,34,"Offset"),
   *textoff=marvel_cooked_frontend_field(m,34,"TextOffset"),*line=marvel_cooked_frontend_field(m,34,"LineOffset"),
   *pad=marvel_cooked_frontend_field(m,34,"AutoPadButtonLinesEnable"),*center=marvel_cooked_frontend_field(m,34,"CenterTextVertical");
  assert(box&&offset&&textoff&&line&&pad&&center&&!center->value.flag);
  float sx=m->nodes[34].base.x+offset->value.f[0]+textoff->value.f[0],
        sy=m->nodes[34].base.y+offset->value.f[1]+textoff->value.f[1];
  float advance=line->value.f[1]+(pad->value.flag&&11.f>=line->value.f[1]?11.f:0.f);
  assert(q->dialog_render_start[0]==sx&&q->dialog_render_start[1]==sy&&
   q->dialog_render_end[0]==sx+box->value.f[0]+line->value.f[0]&&q->dialog_render_end[1]==sy+advance+9.f);

  assert(q->written==m->nodes[34].source_data_size&&!memcmp(q->serialized+4,m->nodes[34].source_body.data,m->nodes[34].source_body.size));
  printf("Host named class: Loc lookups/reads %u/%u, actual font indexes default0->authored%d, renderer reads %u, source measurements %u, Play3/GoEnd3, line count%zu, EndRead byte equal. No rootAdd/native lease.\n",q->dialog_loc_lookups,q->dialog_loc_reads,q->dialog_font_index,renderer_reads,button_reads,d->plan.count);
 }
 free(q->dialog_end_colors.rows);free(q->serialized);free(q->children);marvel_native_dialog_ordinary_release(&d->plan);free(d->text);free(d);free(controls.row);
}
#ifdef MARVEL_VERIFY_LEGACY_DIALOG_ORDINARY
bool marvel_native_dialog_ordinary_parse_predecessor(MarvelNativeDialogOrdinary*,MarvelNativePagedFont*,MarvelCookedBytes,float,unsigned);
void marvel_native_dialog_ordinary_release_predecessor(MarvelNativeDialogOrdinary*);
static void legacy_compare(const MarvelFrontendMenu*m,size_t node,const char*key){
 const MarvelFrontendField*box=marvel_cooked_frontend_field(m,node,"BoxSize"),*off=marvel_cooked_frontend_field(m,node,"TextOffset"),*cs=marvel_cooked_frontend_field(m,node,"Case"),*font=marvel_cooked_frontend_field(m,node,"TextFont");
 assert(box&&off&&cs&&font);size_t idx=marvel_native_font_manager_index(&frontend.fonts.manager,font->value.text);
 int j=marvel_original_loc_index(&frontend.loc,(MarvelCookedBytes){(const uint8_t*)key,strlen(key)});assert(idx<9&&j>=0);
 MarvelCookedBytes text=frontend.loc.languages[0].rows[j].value;float width=box->value.f[0]-2.f*off->value.f[0];unsigned mode=(unsigned)cs->value.i[0];
 MarvelNativeDialogOrdinary a={0},b={0};
 assert(marvel_native_dialog_ordinary_parse_predecessor(&a,fonts+idx,text,width,mode)&&marvel_native_dialog_ordinary_parse(&b,fonts+idx,text,width,mode));
 assert(a.count==b.count&&a.used==b.used&&a.max_width==b.max_width&&!memcmp(a.text,b.text,a.used));
 for(size_t i=0;i<a.count;i++)assert(a.lines[i].offset==b.lines[i].offset&&a.lines[i].size==b.lines[i].size&&a.lines[i].code_units==b.lines[i].code_units&&a.lines[i].width==b.lines[i].width&&a.lines[i].baseline_height==b.lines[i].baseline_height&&a.lines[i].draw_height==b.lines[i].draw_height);
 marvel_native_dialog_ordinary_release_predecessor(&a);marvel_native_dialog_ordinary_release(&b);
}
#endif
int main(int argc,char**argv){
 assert(argc==2);source_prepare(argv[1]);MarvelCookedBytes b=decode_key(argv[1],B("Menu\\Project\\MainMenu"));
 MarvelFrontendMenu m={.nodes=calloc(38,sizeof *m.nodes),.fields=calloc(512,sizeof *m.fields),.capacity=38,.field_capacity=512};
 assert(m.nodes&&m.fields&&marvel_cooked_frontend_menu_read(B("Menu\\Project\\MainMenu"),b,&m)&&m.count==38&&eq(m.nodes[34].base.name,"LegalLines"));
 test(&m,true);test(&m,false);
#ifdef MARVEL_VERIFY_LEGACY_DIALOG_ORDINARY
 legacy_compare(&m,34,"mnuTitleLegal");
 MarvelCookedBytes pb=decode_key(argv[1],B("Menu\\Project\\Popup"));MarvelFrontendMenu pm={.nodes=calloc(7,sizeof *pm.nodes),.fields=calloc(114,sizeof *pm.fields),.capacity=7,.field_capacity=114};
 assert(pm.nodes&&pm.fields&&marvel_cooked_frontend_menu_read(B("Menu\\Project\\Popup"),pb,&pm));
 legacy_compare(&pm,3,"eulaTitle");legacy_compare(&pm,4,"eulaMessage");
 free(pm.nodes);free(pm.fields);free((void*)pb.data);
 puts("Legacy ordinary parser equivalent on actual original LegalLines and two Popup localized source layouts; source-only host raw metrics, no UI/consent.");
#endif
 marvel_original_loc_release(&frontend.loc);for(size_t i=0;i<13;i++)free((void*)loc_bytes[i].data);
 for(size_t i=0;i<9;i++){free((void*)font_bytes[i].data);free(font_keys[i]);free(fonts[i].source.glyphs);free(fonts[i].glyph_index);}
 free((void*)font_list.data);free((void*)b.data);free(m.nodes);free(m.fields);return 0;
}
