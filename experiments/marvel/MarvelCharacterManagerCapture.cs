using System;
using Paris.Engine.Context;
using Paris.Game.System;

// Opt-in prep only. Caller must already mount, verify and record the actual
// Marvel content/profile/runtime view. Never call after modifying the manager.
internal static class MarvelCharacterManagerCapture
{
    internal sealed class Row
    {
        public int CatalogIndex { get; private set; }
        public byte ListPriority { get; private set; }
        public string InternalName { get; private set; }
        public string ActorTemplate { get; private set; }
        public string AnimationSetPath { get; private set; }
        public Guid? SpecialAttackId { get; private set; }

        internal Row(int index, byte priority, string name, string actor, string anim,
                     Guid? specialAttackId)
        {
            CatalogIndex = index;
            ListPriority = priority;
            InternalName = name;
            ActorTemplate = actor;
            AnimationSetPath = anim;
            SpecialAttackId = specialAttackId;
        }
    }

    // Prep-side proof only. The caller must already have observed the actual
    // reserve CharacterInfo and the action returned by its virtual lookup.
    // Do not use this to choose a hero or action, or before a known-null
    // target makes the property's read necessary. The index is the caller's
    // verified native-to-managed catalog identity, not actor/seat position.
    internal static bool TryReadSelectedHelpTargetRequirement(int catalogIndex,
        object reserveCharacterInfo, object selectedSettings, out bool requiresTarget)
    {
        requiresTarget = false;
        if (reserveCharacterInfo == null || selectedSettings == null)
            return false;

        var context = ContextManager.Singleton;
        if (context == null || context.GlobalContentManager == null ||
            !Object.ReferenceEquals(context.ContentManager, context.GlobalContentManager))
            return false;

        var manager = CharacterManager.Singleton;
        if (manager == null)
            return false;
        var characters = manager.Characters;
        if (characters == null || catalogIndex < 0 || catalogIndex >= characters.Count)
            return false;

        var row = characters[catalogIndex];
        if (row == null || row.Disabled || !Object.ReferenceEquals(row, reserveCharacterInfo))
            return false;
        var action = row.TeamHelpSpecialAttackAction;
        if (action == null || !Object.ReferenceEquals(action, selectedSettings))
            return false;

        requiresTarget = action.RequiresTarget;
        return true;
    }

    internal static Row[] Snapshot()
    {
        var context = ContextManager.Singleton;
        if (context == null || context.GlobalContentManager == null ||
            !Object.ReferenceEquals(context.ContentManager, context.GlobalContentManager))
            throw new InvalidOperationException("Requires the verified global product content view.");

        var characters = CharacterManager.Singleton.Characters;
        if (characters == null || characters.Count == 0)
            throw new InvalidOperationException("Original character loader returned no catalog.");
        var rows = new Row[characters.Count];
        for (int i = 0; i < rows.Length; i++)
        {
            var c = characters[i];
            if (c == null || c.Disabled ||
                (i != 0 && c.ListPriority < rows[i - 1].ListPriority))
                throw new InvalidOperationException("Unexpected catalog row at original index " + i);
            // Capture the reference without resolving or initializing an attack.
            var special = c.SpecialAttack;
            Guid? specialId = special == null ? (Guid?)null : special.ID;
            rows[i] = new Row(i, c.ListPriority, c.InternalName, c.ActorTemplate,
                              c.AnimationSetPath, specialId);
        }
        return rows;
    }
}
