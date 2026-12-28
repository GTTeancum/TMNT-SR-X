# Source-only restart from actual R108 PlayerManager / SaveGame prefix

R108 actual strict native PASS is the latest proven startup prefix. This anchor is the complete verified R100→R103→R105→R107→R108 source compose chain, using the already-pushed exact source freezes. It does not reconstruct any executable or private asset, so use it to recover after a cloud workspace outage without repeating source reverse engineering.

1. Recover the independently verified R100 source anchor from `xbox/restart-r100-popup-warning-root/README.md` and the pinned source-only Git blob inventory. Verify all 2,410 source paths and the exact build driver. Use only authorized private repo access. Restore the separate canonical source and build inputs, not private assets, into the R100 source root as directed there.
2. Materialize the source draft root from private `dot-b/marvel-re` at or after commit `066e9edc25e64dbb306cc2b6fdbfc27da41de0c0`. It contains the complete compose scripts and source manifests. The exact selected R108 source-only freeze was pushed as `d46b9f10841f19459f595c43999dae7de07fe258` and its terminal report as `66253845fa54f2bae36991286705d1f29f50acf9`.
3. Supply absolute paths to the verified R100 source root and local source-draft root. The output parent must not exist:

```sh
sha256sum -c SHA256SUMS
bash compose-r108-from-r100.sh /absolute/verified-r100-source /absolute/source-drafts /absolute/new-replay-parent
```

The script verifies each existing source freeze, runs the original compose scripts unchanged and validates every intermediate manifest and build driver. New `new-replay-parent/r108` must validate all 2,413 exact staged source paths, manifest SHA256 `2f62e0d72a3c65de7460b304bb878aae334aee6c96d061d98deafa9502694ddb`. Original R108 source freeze SHA256SUMS `a14b963c737aca22fe974d24f96b15fc31b960b7cc9357fc0c4b1d59340d0e12`. Exact selected build.py SHA256 `53c360ce2a402d64b09544711735bd45e6f2f5ee7ffc6c7ec85b48439e96e7a6`.

Independent empty-output full-chain replay ran successfully at 9:37 PM ET Dec27 with all four original compose gates and 2,413 final path validations. Source only; no compile, native product activation or emulator run occurred during this reconstruction. Native build requires the prior canonical official NXDK pin and exact platform COFF input seed (see R100 anchor); use selected `xbox/recovery-r108-source-ctor-identities/build-player-save-character-r108.sh` with fresh context objects. Actual private physical package is the original R147 635-file source/native inventory plus only newly built XBE; existing actual R108 independently extracted 636 file verification is documented by R109. Recover user-authorized private source assets/firmware separately; never commit them.

Actual R108 reached 15 original platform enumerated files and first original PhylaVell FileInfo, deliberately before typed source loading. See `xbox/recovery-r109-actual-player-save-character-pass/XBOX-R109-ACTUAL-PLAYER-SAVE-CHARACTER-PASS.md` for exact actual terminal receipt. This anchor is not source proof of the subsequent reader, completed SaveGame, normal gameplay, input or display. On resume continue actual R110 typed reader/cache source boundary, respecting every original constructor, lazy reader and list identity, not a raw-projection shortcut.
