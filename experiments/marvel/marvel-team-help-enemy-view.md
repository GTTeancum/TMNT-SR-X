# Enemy view for Marvel team help

Static recovery, not runtime validation. The missing-target search uses the Scene's typed Enemy view, including subclasses. It does not walk an attack cache or sort enemies. On the first query after invalidation, the shared typed cache walks the current ordered scene-object records, skips null and nonmatching objects, and keeps the membership order. Active, alive, and visible-on-screen are evaluated live by the search, not when the view is built.

The same typed list survives subsequent same-type queries. Ordinary gameplay insert/remove does not force it to rebuild mid-tick. The Scene invalidates before ordinary Tick and during Reset and Uninit. Editor removal and editor addition outside base-scene loading also invalidate it. Freeze Tick itself does not independently invalidate. Invalidation clears the existing list and its updated flag.

The search calls the original facing check, then uses strict X/Y/Z distances under 80/32/32 in world coordinates. It chooses by squared distance, keeping the first result on a tie. A genuinely empty result can clear the target; an unavailable or retired view cannot.

Reuse the product's ordered scene actor records and lifetime-safe identities if their membership and type derivation can be qualified. Existing TMNT attack-target caches do not provide this typed order. Native gameplay removal must not leave a dangling pointer in a retained view. This note does not install a provider, replace Scene scheduling, or change native target selection.
