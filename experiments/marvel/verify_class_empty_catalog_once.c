/* HOST dependency-isolated regression with fixture scene/catalog owner.
 * Include actual patched private owner C to exercise its static callback,
 * link actual source players and isolate via function-section GC. No
 * native gameplay/context/selected participant proof. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "marvel_stage01_class_cinematic_actual_owners.c"
static bool source_catalog_valid=true;
static unsigned source_catalog_calls;
static const MarvelSourceCharacterCatalog *actual_catalog;
static const MarvelStage01ProductCommonOwner *actual_common;
static bool owns_catalog(void*u,const MarvelSourceCharacterCatalog*c){
    (void)u;source_catalog_calls++;return source_catalog_valid&&c==actual_catalog;
}
bool marvel_stage01_product_common_class_scene_live(const MarvelStage01ProductCommonOwner*c){return c==actual_common;}
int main(void){
    static MarvelStage01ClassLocalScope scope;
    static MarvelStage01ClassAdmissionProof proof;
    static MarvelStage01ProductCommonOwner common;
    static Scene scene;
    static MarvelStage01ClassEmptyPlayers o;
    static MarvelSourceCharacterCatalog catalog;
    static MarvelSourcePlayerOps ops={.owns_catalog=owns_catalog};
    static MarvelStage01ClassCinematicActualOwners cin;
    actual_catalog=&catalog;actual_common=&common;
    catalog.sealed=true;catalog.count=15;
    scope=(MarvelStage01ClassLocalScope){.proof=&proof,.common=&common,.token=42,.prepared=true};
    proof.prepared=true;proof.room.phase=MARVEL_STAGE01_ROOM_CLASS_PROOF;proof.room.scene=&scene;
    common.class_scene_scope=&scope;common.class_scene_token=42;
    o.scope=&scope;o.catalog=&catalog;o.source_ops=&ops;
    /* Constructor's prior source catalog proof; the private scope callback
     * is only invoked by this source constructor or catalog_current. */
    assert(owns_catalog(NULL,&catalog));
    assert(owns_empty_scope(&o,42)&&source_catalog_calls==1);
    o.manager=(MarvelSourcePlayerManager){.id=1,.catalog=&catalog,.ops=&ops,.class_empty_only=true,
        .class_scope=42,.class_scope_owner=&o,.owns_class_scope=owns_empty_scope,.class_delay_request_save=3.f};
    o.prepared=true;cin=(MarvelStage01ClassCinematicActualOwners){.scope=&scope,.empty=&o,.players=&o.manager,.prepared=true};
    source_catalog_calls=0;
    assert(empty(&cin,&o.manager)&&source_catalog_calls==1);
    assert(empty(&cin,&o.manager)&&source_catalog_calls==2); /* never cache proof */
    source_catalog_valid=false;
    assert(!empty(&cin,&o.manager)&&source_catalog_calls==3);
    source_catalog_valid=true;scope.token=43;
    assert(!empty(&cin,&o.manager)&&source_catalog_calls==3);
    scope.token=42;o.manager.rows[0].controller=99;
    assert(!empty(&cin,&o.manager)&&source_catalog_calls==4);
    o.manager.rows[0].controller=0;o.manager.catalog=NULL;
    assert(!empty(&cin,&o.manager)&&source_catalog_calls==4);
    puts("PASS source class empty owner: one fresh full catalog proof per successful public visit; invalid scope/catalog/rows rejected");
}
