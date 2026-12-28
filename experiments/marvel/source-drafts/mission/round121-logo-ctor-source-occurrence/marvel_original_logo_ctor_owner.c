#include "marvel_original_logo_ctor_owner.h"
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_DISC_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_LOGO_SESSION_SOURCE) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE)
#include "marvel_product_boot_shared_identity.h"
#include "marvel_logo_ctor_shell_scope.h"
static bool fail(MarvelOriginalLogoCtorOwner*s){if(s)s->failed=true;return false;}
static bool live(const MarvelOriginalLogoCtorOwner*s){
 const MarvelStage01NativeBootRuntime*r=s?s->runtime:NULL;const MarvelStage01NativeBootContextInfo*c=s?s->shell:NULL;
 return s&&!s->failed&&!s->complete&&r&&s->ops&&s->binding&&s->request&&c&&r->registry.current==c&&c==r->registry.records&&
  marvel_logo_ctor_shell_scope(c->content_shell,c->content_assigned,c->registered,c->actual_source_object!=NULL,c->source_content_manager!=NULL,c->source_content_manager_identity,
    c->source_content_path.data==s->request->type.data&&c->source_content_path.size==s->request->type.size,s->request->initial,s->request->source_context)&&
  c->source_content_manager==s->manager&&c->source_content_manager_identity==s->manager_id&&c->id==s->context&&c->kind==MARVEL_BOOT_LOGO&&c->ticket==s->ticket&&c->worker==s->worker&&
  s->request->ticket==s->ticket&&r->manager.request_pending&&
  r->manager.worker==s->worker&&r->manager.next.ticket==s->ticket&&
  marvel_stage01_native_boot_load_on_worker((void*)&r->worker,s->worker,s->request);
}
static bool visit(MarvelOriginalLogoCtorOwner*s,MarvelOriginalLogoCtorVisit v){if(!live(s))return fail(s);s->phase=v;return s->ops->owns_actual_ctor(s->ops->ctx,s,v)||fail(s);}
bool marvel_original_logo_ctor_visit(MarvelOriginalLogoCtorOwner*s,const MarvelOriginalLogoCtorOps*o,const MarvelLogoAnimatorOps*ao,MarvelOriginalTributeLogoBinding*b,MarvelStage01NativeBootRuntime*r,const MarvelBootContextRequest*q,const MarvelStage01NativeBootContextInfo*c){
 if(!s||s->ops||s->failed||!o||!o->owns_actual_ctor||!o->read_actual_type_name||!o->raise_actual_id_changed||!ao||!b||!r||!q||!c||!c->id||!c->ticket||!c->worker||!c->source_content_manager||!c->source_content_manager_identity)return false;
 *s=(MarvelOriginalLogoCtorOwner){.ops=o,.binding=b,.runtime=r,.request=q,.shell=c,.manager=c->source_content_manager,.manager_id=c->source_content_manager_identity,
 .context=c->id,.ticket=c->ticket,.worker=c->worker};
 /* #1825 _logoPos Vector2.Zero, then retained actual Animator ctor before
    original base Context constructor. Stable source ID under same lock. */
 if(!visit(s,MLC_LOGO_POS)||!visit(s,MLC_ANIMATOR)||
  !marvel_product_boot_next_identity(r->source_context_state,r->serial,&s->animator_id)||!s->animator_id||
  !marvel_original_tribute_logo_binding_ctor(b,ao,&r->session.logo,s->animator_id))return fail(s);
 /* #19955 new NetworkChannelID (#10905 -> #9166 -> #9156), actual
    channel 255/index -1, then Context Object ctor. */
 if(!visit(s,MLC_CONTEXT_CHANNEL)||!marvel_product_boot_next_identity(r->source_context_state,r->serial,&s->channel_id)||
    !s->channel_id||s->channel_id==s->animator_id||s->channel_id==s->context||s->channel_id==s->manager_id)return fail(s);
 s->channel=255;s->channel_index=-1;
 MarvelCookedBytes name={0};
 if(!visit(s,MLC_CONTEXT_OBJECT)||!visit(s,MLC_TYPE_NAME)||!o->read_actual_type_name(o->ctx,s,&name)||
    !marvel_cooked_string_equals(name,"LogoScreen")||!visit(s,MLC_CHANNEL_ID))return fail(s);
 /* #9169 set_ID resets Index=-1, stores name through base and raises
    PropertyChanged(ID) #9158; no NetworkManager.SetChannel here. */
 s->channel_index=-1;s->channel_name=name;
 if(!visit(s,MLC_PROPERTY_CHANGED)||!o->raise_actual_id_changed(o->ctx,s)||!visit(s,MLC_COMPLETE))return fail(s);
 s->complete=true;return true;
}
#endif
