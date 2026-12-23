#include "marvel_stage01_attack_preflight.h"
#include <string.h>

bool marvel_stage01_attack_preflight(MarvelStage01AttackPreflight *p,
    const MarvelStage01SourceAdmission *source,uint8_t *storage,size_t capacity,
    uint8_t *stream,size_t window,char *path,size_t path_capacity)
{
    static const uint8_t key[]="Attacks/Attacks";
    MarvelXboxOwnedFiles files={.compressed_limit=2u*1024u*1024u};
    const MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&files);
    MarvelCookedBytes decoded={0};
    if (!p || p->mounted || !source || !source->admitted ||
        !source->visits[MARVEL_SOURCE_GAME].typed ||
        marvel_cooked_open_typed((MarvelCookedBytes){key,sizeof key-1},&ops,
            path,path_capacity,storage,capacity,stream,window,&decoded)!=MARVEL_COOKED_CONTENT_OK)
        return false;
    p->compressed_bytes=files.bytes_read;
    p->decoded_bytes=decoded.size;
    if (!marvel_native_attack_owner_prepare(&p->original,decoded,
            source->visits[MARVEL_SOURCE_GAME].decoded))
        return false;
    const MarvelNativeAttackOwner *o=&p->original;
    if (!o->mounted_exact || !o->list.attacks || o->catalog.count!=(size_t)o->list.count ||
        o->settings_source.data!=source->visits[MARVEL_SOURCE_GAME].decoded.data ||
        o->settings_source.size!=source->visits[MARVEL_SOURCE_GAME].decoded.size)
        goto reject;
    for (size_t i=0;i<o->catalog.count;++i) {
        const MarvelCookedAttackOccurrence *r=o->rows+i;
        const AttackStats *n=o->list.attacks+i;
        MarvelAttackEmissionObservation edge;
        if ((unsigned)r->row.kind>=5u ||
            n->damageType!=INT32_MIN ||
            n->damage!=r->row.damage || n->damagePlayer!=r->row.damage_player ||
            marvel_attack_lineage_verify_occurrence(&o->lineage,i,n,&edge)!=MARVEL_ATTACK_LINEAGE_OK ||
            edge.source_ordinal!=r->source_ordinal)
            goto reject;
        if (r->row.name.size>=sizeof n->name) {
            if (n->name[0]) goto reject;
            ++p->blank_names;
        } else if (strlen(n->name)!=r->row.name.size || memcmp(n->name,r->row.name.data,r->row.name.size))
            goto reject;
        ++p->classes[r->row.kind];
        ++p->exact_lineage_rows;
    }
    p->source_init_live=marvel_native_attack_owner_still_live(o);
    if (p->source_init_live) goto reject; /* no actual global Init provider in this diagnostic */
    p->mounted=true;
    return true;
reject:
    marvel_native_attack_owner_release(&p->original);
    return false;
}
