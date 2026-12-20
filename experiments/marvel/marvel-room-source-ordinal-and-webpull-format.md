# Exact source occurrence and lossless WebPull storage

Static findings only. No shipped room, texture or renderer change.

- **Source occurrence:** Keep the original serialized StageList ordinal distinct from the authored index, a name lookup, and the live list after removal of debug entries. A raw occurrence accessor should return the chosen record only after the entire typed list passes its end check. Identical names are not proof of identical room ownership. The expected flag comparison still needs the actual retained full-room collision layer and a contiguous row-major projection, not a pointer to the first flag member of a larger cell struct.
- **Texture storage:** The checked Spider-Man WebPull texture header declares 60×60 RGBA8, and the verified tip clip rectangles fit. The native direct RGBA8 route can represent these dimensions with padded backing. Stock packing can trim, quantize or alter RGB, so it is not a byte-preserving substitute without further proof. Preserve the authored rectangle and verify the actual blend and sampler separately; choosing a storage format does not prove the draw. No texture pixels were decoded or rendered in this review.
