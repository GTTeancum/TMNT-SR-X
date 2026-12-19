# Terminal terrain runs and reused stage art

Static review only; stock output is unchanged.

- **Finish the measured terminal run.** The height generator can report a terminal sentinel while retaining a real run length and diagonal direction. Saturate height to the sentinel without skipping the existing run writes. A terminal slope preserves its first non-pit world cell's diagonal flag; a straight terminal wall only changes screen-space run writes. The normal fill handles the unconsumed world rows. Fixed-cell heights and raw masks stay the same; the diagonal can still change which cell native collision queries. Screen-space height is not a serialized Stage plane.
- **An Image cache key is not a source rectangle.** A raw requested name plus integer crop can hit an earlier image and bypass loading, cropping, and atlas insertion. The effective crop that actually created the reused Image is separate, especially around a whole-texture sentinel or a clipped slice. The optional proof must tie each retained Sprite's adopted material to that original input and effective rectangle, without changing deduplication. A decoded top-level texture array does not establish a complete mip chain or live material.
- **Keep lifetime protection scoped to the actual caller.** A direct, proven non-reentrant Active leaf for an already materialized pair could use the same owner without a new registry or version counter. That does not qualify SpawnIn, which can cross real callbacks and ownership changes. The current stock cache invalidation is a local queued write; stock body disable and a visual link are not proof of all physical child cleanup.

No implementation, test, build or recovered content accompanies these notes.
