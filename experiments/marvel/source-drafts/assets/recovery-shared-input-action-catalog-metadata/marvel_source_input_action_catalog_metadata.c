#include "marvel_source_input_action_catalog_metadata.h"
static const MarvelSourceInputActionLookupOps *lookup(const MarvelSourceInputActionCatalogMetadataOps *o)
{return o&&o->load&&o->load->sets&&o->load->sets->registry?o->load->sets->registry->lookup:0;}
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputActionCatalogMetadataOps *o)
{
    const MarvelSourceInputActionLookupOps *l=lookup(o);
    return l&&l->actionset&&l->actionset->lifecycle&&o->load->sets->manager&&
        o->load->sets->manager->owner==l->actionset?l->actionset->lifecycle->scalar:0;
}
/* Direct actual backing fields, including actual null. Shared preexisting
 * catalog load/registry providers, never path resolution or loading. */
#define GET(fn,Receiver,T,provider) \
bool fn(const MarvelSourceInputActionCatalogMetadataOps *o,const Receiver *a,const T **out) \
{const MarvelSourceInputScalarOps *s=scalar(o);const T *v=0; \
 if(!s||!a||!out||!provider||!provider(s->ctx,a,&v))return false; \
 *out=v;return true;}
GET(marvel_source_input_catalog_get_items,MarvelSourceInputActionSetCatalog,MarvelSourceInputActionSetCatalogItems,o->load->get_catalog_items) /* #11918 */
GET(marvel_source_input_catalog_item_get_path,MarvelSourceInputActionSetCatalogItem,MarvelSourceInputSetName,o->load->get_item_path) /* #11921 */
GET(marvel_source_input_action_manager_get_action_sets,MarvelSourceInputActionManager,MarvelSourceInputActionSetList,lookup(o)->actionset->read_action_sets) /* #11858 */
GET(marvel_source_input_action_set_get_name,MarvelSourceInputActionSet,MarvelSourceInputSetName,lookup(o)->get_set_name) /* #11882 */
GET(marvel_source_input_action_set_get_actions,MarvelSourceInputActionSet,MarvelSourceInputActionCollection,lookup(o)->actionset->get_actions) /* #11884 */
GET(marvel_source_input_action_set_get_directions,MarvelSourceInputActionSet,MarvelSourceInputDirectionCollection,lookup(o)->get_directions) /* #11889 */
bool marvel_source_input_catalog_set_items(const MarvelSourceInputActionCatalogMetadataOps *o,const MarvelSourceInputActionSetCatalog *a,const MarvelSourceInputActionSetCatalogItems *v)
{const MarvelSourceInputScalarOps *s=scalar(o);return s&&a&&o->write_items&&o->write_items(s->ctx,a,v);} /* #11919 */
bool marvel_source_input_catalog_item_set_path(const MarvelSourceInputActionCatalogMetadataOps *o,const MarvelSourceInputActionSetCatalogItem *a,const MarvelSourceInputSetName *v)
{const MarvelSourceInputScalarOps *s=scalar(o);return s&&a&&o->write_item_path&&o->write_item_path(s->ctx,a,v);} /* #11922 */
/* #11920 new actual catalog Items List, field then Object ctor. This
 * List<InputActionSetListItem> is NOT manager List<InputActionSet>. */
bool marvel_source_input_catalog_ctor(const MarvelSourceInputActionCatalogMetadataOps *o,const MarvelSourceInputActionSetCatalog *a)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputActionSetCatalogItems *v=0;
    return s&&a&&o->construct_items&&o->construct_items(s->ctx,&v)&&v&&
        marvel_source_input_catalog_set_items(o,a,v)&&o->object_ctor_catalog&&o->object_ctor_catalog(s->ctx,a);
}
/* #11923 Object only; #11924 Object then exact incoming Path field setter.
 * No input asset operations, metadata path not normalized/loaded. */
bool marvel_source_input_catalog_item_ctor(const MarvelSourceInputActionCatalogMetadataOps *o,const MarvelSourceInputActionSetCatalogItem *a)
{const MarvelSourceInputScalarOps *s=scalar(o);return s&&a&&o->object_ctor_item&&o->object_ctor_item(s->ctx,a);}
bool marvel_source_input_catalog_item_ctor_path(const MarvelSourceInputActionCatalogMetadataOps *o,const MarvelSourceInputActionSetCatalogItem *a,const MarvelSourceInputSetName *v)
{return marvel_source_input_catalog_item_ctor(o,a)&&marvel_source_input_catalog_item_set_path(o,a,v);}
