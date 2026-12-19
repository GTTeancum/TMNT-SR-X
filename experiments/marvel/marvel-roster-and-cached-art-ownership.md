# Roster identity and cached texture ownership

Static review only. No runtime path or format change.

- **Keep the original seat through registration.** The pre-pool choice between creating and appending a seat persists across callbacks. A replacement seat can have the same key and count, so rechecking those two values is not enough. The scoped native path must retain its real room, protect the original seat registration and retain the materialized actor through publication. Reject unsupported scope before pool work; if effects already happened, do not retry as if nothing happened.
- **Read actual roster use, not attached actor presence.** The original uses the fixed hero record's signed character index against the live ordered character catalog count. That count is distinct from hero-list length. An unused slot cannot become eligible just because an actor exists. A failed provider is not a real unused slot, and the independent KO cue rereads the actual record after callbacks rather than reusing readiness.
- **Texture wrappers and pixel backing can have different owners.** The texture path setter adopts the returned wrapper. The wrapper's nested loader chooses and adopts the actual Texture2D separately; cache hits can reuse already-loaded backing without opening a new stream. A real receipt therefore ties the successful typed loader result or its known live cache provenance to the exact wrapper adopted by the retained object. Manifest membership, headers, or matching resource names cannot establish that chain.

No implementation, build, test, or recovered content accompanies this note.
