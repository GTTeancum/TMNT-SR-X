# R58 reproducible original Prologue ContentManager and lifecycle source closure

Source-only delta from exact R56 independently materialized parent. Apply after verifying the R56 source anchor; no SDK, assets, executable, private run records, or guest state included. This is an incremental source restart anchor for compile-only R58 (547 native i386 COFF units verified), not a linked executable or a physical source Scene mount.

- Parent: 2319 sources, manifest 824fefd1f955ce47b15036cb597cf41508056fc7d153fbd1fc41ed552473c9c6.
- Target: 2327 sources, manifest 42f043e9dace23091c0646b8229c42287840ea662511690ff638908d7083d672.
- Five transformed and eight new source files, each exact SHA-256, Git blob identity, size and mode, 2314 unchanged.
- Use a distinct empty output directory:
```sh
python3 materialize_content_lifecycle_delta.py --anchor . --base-anchor ../restart-r56-scene-owners --base-stage /path/to/verified-r56 --output /path/to/empty-r58-stage
```
The materializer validates the exact parent anchor and every source file before copying, then verifies every resulting source file and mode. It makes no runtime assertion. Real #20055/#9777/#10502/#2307 original source content ownership, physical actors and Scene root are still required.
