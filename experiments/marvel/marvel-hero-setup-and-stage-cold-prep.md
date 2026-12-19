# Fixed hero setup and cold Stage preparation

Static review only. No runtime path or format change.

- **Bind the fixed hero before activation.** The source assigns the actual fixed player index, installs the health wrapper and completes ordered typed attack setup before Activate. A native Player allocation or name-based attack lookup is not evidence of that binding. The earlier spawn-ID animation is a separate callback boundary; the actor and fixed hero record must remain valid even if the selected hero changes.
- **Keep the real roster sequence.** Two sequential AddPlayer attempts do not mean two hardcoded list reads. Each attempt takes its index from the actual seat list at that point. The final Active pass captures the chosen index once but gets live list count and each member, then invokes virtual Active. An absent key is not a present empty list, and pooled allocation alone does not authorize a raw Active store.
- **Do not merge the debit and start lookups.** Idle checks the cost of the attack resolved at its live current combo step, then resets the step on success. The state constructor resolves again for the attack it actually starts. Signed authored cost is carried through the resource gate unchanged; move selection is a separate responsibility.
- **A non-start spawn can still drop in.** The original samples actual floor height regardless. Entering at the start uses the ordered height comparison and the force flag; entering elsewhere drops in unless forced. Treating every non-start entry as grounded suppresses original behavior.
- **Keep prepared texture values separate from exporter mutation.** The existing Stage Texture-row projection can be reused as a value-only leaf. Ordered selection, deduplication, layout and writes stay with the existing owners. The full exporter can generate a heightmap on the Scene's Playfield and is not read-only. A cold input must already authenticate the effective retained Texture actor and the asset the packer will actually read.

No implementation, build, test or recovered content accompanies this note.
