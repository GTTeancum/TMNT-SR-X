#include "marvel_health_attachment.h"

/* Both sidecar cells have the handle type. An output must not alias
   either cell, including when merely borrowing the installed identity. */
static bool separate_attachment_output(const MarvelHealthAttachment *attachment,
                                       const MarvelHealthStatIdentity *out)
{
    return attachment && out && out != &attachment->installed &&
           out != &attachment->allocation_lifetime;
}

bool marvel_health_install_default(MarvelHealthAttachment *attachment, uint64_t allocation_lifetime,
                                   MarvelHealthStatIdentity real_default)
{
    if (!attachment || !allocation_lifetime || !real_default || attachment->allocation_lifetime ||
        attachment->installed)
        return false;
    *attachment = (MarvelHealthAttachment){allocation_lifetime, real_default};
    return true;
}

bool marvel_health_read_attachment(const MarvelHealthAttachment *attachment, uint64_t allocation_lifetime,
                                   MarvelHealthStatIdentity *out)
{
    if (!allocation_lifetime || !separate_attachment_output(attachment, out) ||
        attachment->allocation_lifetime != allocation_lifetime || !attachment->installed)
        return false;
    *out = attachment->installed;
    return true;
}

bool marvel_health_replace_with_fixed(MarvelHealthAttachment *attachment, uint64_t allocation_lifetime,
                                      MarvelHeroIdentity checked_actor, const MarvelFixedHeroBinding *binding,
                                      const MarvelHealthAttachOps *ops, MarvelHealthStatIdentity *displaced)
{
    MarvelHealthStatIdentity old;
    if (!checked_actor || !binding || binding->actor != checked_actor || !binding->own.seat ||
        !ops || !ops->construct_fixed_and_reclamp_hp || !ops->release_uninstalled_fixed ||
        !separate_attachment_output(attachment, displaced) ||
        !marvel_health_read_attachment(attachment, allocation_lifetime, &old))
        return false;

    MarvelHealthStatIdentity next = 0;
    if (!ops->construct_fixed_and_reclamp_hp(ops->ctx, binding->own, &next))
        return false;
    if (!next || next == old)
        return false; /* Invalid provider did not return a new owned stat. */

    if (attachment->allocation_lifetime != allocation_lifetime || attachment->installed != old) {
        /* Ownership of the successful pending constructor still has to end.
           Never touch an identity that has unexpectedly become installed. */
        if (attachment->installed != next)
            ops->release_uninstalled_fixed(ops->ctx, next);
        return false;
    }

    attachment->installed = next;
    *displaced = old;
    return true;
}

bool marvel_health_clear_after_character_uninit(MarvelHealthAttachment *attachment, uint64_t allocation_lifetime,
                                                MarvelHealthStatIdentity *displaced)
{
    MarvelHealthStatIdentity old;
    if (!separate_attachment_output(attachment, displaced) ||
        !marvel_health_read_attachment(attachment, allocation_lifetime, &old))
        return false;
    *attachment = (MarvelHealthAttachment){0};
    *displaced = old;
    return true;
}
