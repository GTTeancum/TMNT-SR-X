# Local same-seat Team Special target gate

Static source review only. This records the order for the local player tick, not a new combat system or the network handler.

1. The passive-action check uses the live seat selection for reserve readiness, checks both costs, and consumes Special slot 2 on a successful reason-6 return. The ordinary tick then clears Swap slot 5. This is not an energy debit.
2. Read the current swap target. Only a known null starts the existing enemy-in-front search. Publish its result through the existing target setter, including a known null result. Read the live reserve and reread the target for that reserve's virtual action selection. Reason 6 selects the reserve's authored `TeamHelpSpecialAttackAction` for entry, not the separate action used for the earlier cost check.
3. Reread the target after action selection. If present, do not read the setting's `RequiresTarget`. If the target is known null, use that property on the exact selected settings. When the property requires a target, stop without starting either special; neither consumed buffer is restored. An unavailable target read or a missing settings object at the property read is not a gameplay miss.
4. If allowed, the existing help operation resolves its own target and actual reserve again. Only after it returns does the primary attempt `StartSpecial(true)`. The call sites do not combine the two activations or their charges into a transaction.

Reuse the existing target and partner-action interfaces only where the live native owner can supply their exact values and ordering. A previously captured reserve, cached target, global actor search, or guessed settings property does not qualify. This note does not connect a live owner or change the default game.

## Typed settings import

The owned CharacterInfo reader uses the typed registry for the actual reserve action settings object. The object reader consumes `RequiresTarget` as a required Boolean between `RelativeTo` and `State`; its getter returns that field, and the writer preserves it. Keep the exact setting object selected by the live virtual action lookup. The readiness/cost record is a different setting and cannot supply this property.

The current character-catalog exporter does not project it. An extension must bind the Boolean to the exact selected settings identity and distinguish a present false field from a missing or unqualified object. Do not evaluate it earlier in the player tick or turn unavailable evidence into false.
