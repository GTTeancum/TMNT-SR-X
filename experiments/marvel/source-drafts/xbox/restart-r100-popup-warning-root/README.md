# Exact R100 original Popup Warning source prefix restart anchor
This source-only anchor reconstructs exact R100 2,410 staged C/H/etc files independently of intermediate R79–R99 transforms. Pinned private branch ref fbcab39db42b4dc0d4a39619ef8a717582ff4125; exact original staged source manifest SHA256 87f4437880027143d74457f2429d43e473d7afc3e9c7ca47658a80154c9288e9. The anchor has 2,127 known exact pinned source Git blobs and 283 literal UTF-8 source deltas in 29 chunks; every SHA256/Git blob/extent/mode verified. The exact prior source build driver is separately retained as build-r100-exact.py (SHA256 9eeec5f99240c57b460caaf928b4884e5a4aeb2bf85da99f420d6028d3be08cc). Exact original PWP1 no-input/no-writer runner and flags remain in sibling recovery-r100-popup-warning-root; ordinary FUT1 hard failure unchanged. No original/converted user assets, firmware, objects, executables, XISO, private receipts, logs or gameplay data included.

Reconstruct source in a new empty output:
```sh
sha256sum -c SHA256SUMS
python3 materialize_restart_anchor.py --anchor . --blob-cache /path/to/pinned-blob-cache --output /path/to/new-r100-source --plan-only
# Fetch only missing exact pinned source bytes via authorized GitHub connector,
# storing by Git blob SHA. Never use unauthorized auth/workarounds.
python3 materialize_restart_anchor.py --anchor . --blob-cache /path/to/pinned-blob-cache --output /path/to/new-r100-source
(cd /path/to/new-r100-source && sha256sum -c /absolute/path/to/POPUP-WARNING-R100-STAGED-SOURCE-SHA256SUMS)
```
Actual independent empty-directory reconstruction from 2127 separately recovered canonical/proven-pinned source blobs and literal text chunks validated 2410/2410, missing0/differing0, same exact previous manifest. No native artifact is an input to this source materialization.

Native compile additionally requires exact historical R50 canonical native root (2940 verified source/build-input Git blobs, sibling recovery-r50-exact-r47-source-closure), official NXDK pin848bc0e9b4cfbc07905b95acd63d7a08f82f89dc + all11 original recursive Gitlinks, LLVM19.1.7 and the actual platform COFF seed produced by archived restore_base_archive_sdk_verified.sh. Supplement the materialized source with the separately verified canonical original experiments/include/source, Xbox non-staged files and auxiliary tools; do not overwrite any staged Xbox manifest path. Copy exact build-r100-exact.py to build.py and independently reverify all 2410 manifest paths. Use original build-popup-warning-native-r100.sh only with the actual independently recovered platform object seed and fresh context-obj. Exact private R135 immutable approved physical package620 and separate original Xemu inputs required for later actual guest; reconstruct independently, never commit them. Native source or link validation is not evidence of actual Popup, normal boot, user input/consent or gameplay.
