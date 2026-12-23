/* Host verification of the copied engine's actual native membership
 * operations, not test-double actors in a product roster. This does not
 * run the Marvel game, typed actor factory, original SpawnIn or input. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "marvel_stage01_native_membership.h"

int main(void)
{
    Scene *s=calloc(1,sizeof *s), *other=calloc(1,sizeof *other);
    SceneNativeMembership *members=calloc(1,sizeof *members);
    MarvelSceneIdentityOwner ids={0};
    MarvelSceneIdentitySlot slots[8]={0};
    uint64_t native_serial=0,id_serial=0;
    const ObjectVT vt={0};
    SceneObject a={.vt=&vt,.kind=OBJ_OTHER};
    SceneObject b={.vt=&vt,.kind=OBJ_OTHER};
    assert(s && other && members);
    sceneInit(s,NULL,NULL,NULL);
    assert(marvel_stage01_install_native_membership(s,members,&ids,
        slots,8,&native_serial,&id_serial));
    uint64_t token=0;
    assert(!sceneNativeMembershipRead(members,s,&a,&token));
    assert(!sceneNativeMembershipRead(members,other,&a,&token));
    assert(!members->fault);
    sceneAdd(s,&a);
    sceneAddTransient(s,&b);
    uint64_t first=0,second=0;
    assert(sceneNativeMembershipRead(members,s,&a,&first));
    assert(sceneNativeMembershipRead(members,s,&b,&second));
    assert(first && second && first!=second);
    MarvelSceneIdentity ia=0,ib=0;
    assert(marvel_scene_identity_bind(&ids,&a,&ia));
    assert(marvel_scene_identity_bind(&ids,&b,&ib));
    SceneObject *body=NULL;
    assert(marvel_scene_identity_resolve(&ids,ia,&body)&&body==&a);
    sceneRemoveObject(s,&a);
    assert(!marvel_scene_identity_resolve(&ids,ia,&body));
    assert(marvel_scene_identity_resolve(&ids,ib,&body)&&body==&b&&b.index==0);
    sceneAdd(s,&a);
    uint64_t newer=0; MarvelSceneIdentity ic=0;
    assert(sceneNativeMembershipRead(members,s,&a,&newer)&&newer>second);
    assert(marvel_scene_identity_bind(&ids,&a,&ic)&&ia!=ic);
    assert(!marvel_scene_identity_resolve(&ids,ia,&body));
    assert(marvel_scene_identity_resolve(&ids,ic,&body)&&body==&a);
    sceneFree(s);
    assert(!marvel_scene_identity_resolve(&ids,ic,&body));
    assert(marvel_stage01_revoke_native_membership(s,members,&ids));
    /* Same Scene, same addresses, distinct native/Marvel incarnation on
     * its next install; origin's serial counters never reset. */
    sceneInit(s,NULL,NULL,NULL);
    assert(marvel_stage01_install_native_membership(s,members,&ids,
        slots,8,&native_serial,&id_serial));
    sceneAdd(s,&a);
    MarvelSceneIdentity id=0;
    assert(marvel_scene_identity_bind(&ids,&a,&id)&&id!=ia&&id!=ic);
    assert(!marvel_scene_identity_resolve(&ids,ic,&body));
    /* Simulate a known direct list bypass to prove fail-closed, not to
     * endorse stock intro insertion/decrement in the Marvel path. */
    --s->objectCount;
    assert(!marvel_scene_identity_resolve(&ids,id,&body)&&members->fault);
    sceneFree(s);
    assert(!marvel_stage01_revoke_native_membership(s,members,&ids));
    printf("native append/remove/compaction/re-admission/free/recreation/bypass checks passed\n");
    free(other);free(s);free(members);
}
