using System;
using System.Collections.Generic;

// Prep side only: use from the existing TMNTExtract/TANM pipeline when it is
// reading an explicitly selected Marvel asset. No second animation loader.
internal static class MarvelAnimationBinding
{
    // Retail Animator2dData.Init builds the case-insensitive animation index
    // by assignment in authored order. Keep every physical native row:
    // duplicate names affect lookup, not which rows/layout the packer emits.
    internal static bool TryResolve(
        string authoredSetIdentity,
        string packedSourceSetIdentity,
        IReadOnlyList<string> authoredRows,
        IReadOnlyList<string> packedRows,
        IReadOnlyList<int> packedSourceOrdinals,
        IReadOnlyList<string> typedIds,
        out int[] indices,
        out string fault)
    {
        indices = Array.Empty<int>();
        fault = "";
        if (string.IsNullOrEmpty(authoredSetIdentity) ||
            !string.Equals(authoredSetIdentity, packedSourceSetIdentity, StringComparison.Ordinal) ||
            authoredRows == null || packedRows == null || packedSourceOrdinals == null ||
            typedIds == null || authoredRows.Count != packedRows.Count ||
            packedRows.Count != packedSourceOrdinals.Count)
        {
            fault = "Missing or different authored asset identity or native row provenance.";
            return false;
        }

        var index = new Dictionary<string, int>(StringComparer.OrdinalIgnoreCase);
        for (int i = 0; i < authoredRows.Count; ++i)
        {
            string source = authoredRows[i];
            if (source == null || packedSourceOrdinals[i] != i ||
                !string.Equals(source, packedRows[i], StringComparison.Ordinal))
            {
                fault = $"Native animation row {i} is not the same authored row.";
                return false;
            }
            index[source] = i;
        }

        int[] staged = new int[typedIds.Count];
        for (int i = 0; i < typedIds.Count; ++i)
        {
            string id = typedIds[i];
            if (id == null)
            {
                fault = $"Missing typed animation reference at {i}.";
                return false;
            }
            // A serialized empty AnimationID is explicit absence, not
            // frame zero or a default clip. Unexpected unresolved IDs fail.
            if (id.Length == 0)
            {
                staged[i] = -1;
                continue;
            }
            if (!index.TryGetValue(id, out staged[i]))
            {
                fault = $"Typed animation reference {i} does not resolve.";
                return false;
            }
        }
        indices = staged;
        return true;
    }

    // One full unfiltered animation writer transaction only. The caller
    // first qualifies actual same-set identity and supplies complete source
    // clip counts, actual emitted clip starts/counts, and per-emitted-frame
    // source ordinals from the real writer. All lists must be stable and
    // immutable through validation and belong to that same transaction.
    // IReadOnlyList does not pin backing data. Matching counts, names or
    // shapes alone cannot substitute for the observed producer relation.
    internal static bool TryResolveObservedFrame(
        IReadOnlyList<int> authoredFrameCounts,
        IReadOnlyList<int> packedFirstFrames,
        IReadOnlyList<int> packedFrameCounts,
        IReadOnlyList<int> packedSourceFrameOrdinals,
        int authoredClip, int localFrame, out int packedFrame)
    {
        packedFrame = -1;
        if (authoredFrameCounts == null || packedFirstFrames == null ||
            packedFrameCounts == null || packedSourceFrameOrdinals == null ||
            authoredFrameCounts.Count != packedFirstFrames.Count ||
            authoredFrameCounts.Count != packedFrameCounts.Count ||
            authoredClip < 0 || authoredClip >= authoredFrameCounts.Count ||
            localFrame < 0)
            return false;

        int next = 0;
        int staged = -1;
        int extent = packedSourceFrameOrdinals.Count;
        for (int clip = 0; clip < authoredFrameCounts.Count; ++clip)
        {
            int frames = authoredFrameCounts[clip];
            if (frames < 0 || frames > extent - next ||
                packedFirstFrames[clip] != next || packedFrameCounts[clip] != frames)
                return false;
            if (clip == authoredClip)
            {
                if (localFrame >= frames)
                    return false;
                staged = next + localFrame;
            }

            for (int i = 0; i < frames; ++i)
            {
                int physicalFrame = next + i;
                if (packedSourceFrameOrdinals[physicalFrame] != physicalFrame)
                    return false;
            }
            next += frames;
        }

        if (staged < 0 || next != extent)
            return false;
        packedFrame = staged;
        return true;
    }
}
