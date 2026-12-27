from pathlib import Path
import hashlib
d=Path('marvel-drafts/max/recovery-r107-character-worker-rows')
H=(d/'marvel_product_character_worker_rows_scope.h').read_text()
C=(d/'marvel_product_character_worker_rows_scope.c').read_text()
assert hashlib.sha256(H.encode()).hexdigest()=='139c3e84742eb1e18fc38f85b9b6fdb3b0e335ec7203d0d51424505b42bfe8ae'
assert hashlib.sha256(C.encode()).hexdigest()=='7f5bf65cfad3101164963777d0f88c1155b40d6f90128c05edcf3e781e48e37e'
def one(t,a,b):
 assert t.count(a)==1,(a,t.count(a))
 return t.replace(a,b,1)
H=one(H," void *ctx;\n bool(*owns_actual_tail_complete)"," void *ctx;\n /* Independent durable accepted record proof even while genuine new\n    Character.Reset has issued a later stage Save request. Never infer\n    acceptance from a mutable bit or require false pending flags. */\n bool(*owns_actual_retained_accepted_save)(void*,const MarvelProductCharacterWorkerRowsScope*);\n bool(*owns_actual_tail_complete)")
C=one(C,"    s->binding&&s->binding->loader.character_receipt==s->receipt&&s->title","    s->receipt->player_id==s->player->id&&s->receipt->controller==s->player->controller&&s->receipt->save==s->player->save&&\n    s->binding&&s->binding->loader.character_receipt==s->receipt&&s->title")
C=one(C,"!s->finished&&s->receipt&&","!s->finished&&s->player&&s->receipt&&")
C=one(C,"!h->ctx||!h->owns_actual_tail_complete","!h->ctx||!h->owns_actual_retained_accepted_save||!h->owns_actual_tail_complete")
C=one(C," if(!marvel_product_mission_character_receipt_owns(s->receipt))return fail(s);"," if(!s->ops->owns_actual_retained_accepted_save(s->ops->ctx,s))return fail(s);")
assert hashlib.sha256(H.encode()).hexdigest()=='1fdee9369e25b58346cfc3c1c857e90acd8e0ceb04d600d388c4f790c3f9c6e9'
assert hashlib.sha256(C.encode()).hexdigest()=='ce546b1444df80a15e3d93e4079d34598ee61b40bb8ec5954e076b0d21faec2a'
o=d.parent/'recovery-r107-character-worker-rows-refined'
(o/'marvel_product_character_worker_rows_scope.h').write_text(H)
(o/'marvel_product_character_worker_rows_scope.c').write_text(C)
