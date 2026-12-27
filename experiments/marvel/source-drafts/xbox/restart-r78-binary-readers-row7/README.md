# R78 exact source-only ButtonRender and first BinaryReadWriter closure
Exact incremental restart across R77/R78 from independently verified R76. Parent2360 sources manifest bf3a58492d10fa6f26ee182fb751da9b5bb2016ec08d126377d85d81e0495ec8, target2366 files manifest ee8cf81baa0bf4c77cfdb3c8d5e928bc16b536779b6080ba20cdba5982e42d1c, 16 transformed/6 new,2344 unchanged. Native compile-only 563/563, original ButtonRender 480 calls and original source 399 reader reflection registry, corrected original ordered diagnostic CamBlock getter and TriggerPoint setter. Actual source runtime cache, texture/diagnostic root and selected stage still unbound. No binary, assets, firmware, private logs or guest.
```sh
python3 materialize_binary_readers_delta.py --anchor . --base-anchor ../restart-r76-renderer-pixel-circle --base-stage /path/to/verified-r76 --output /path/to/empty-r78-stage
```
Verifier hashes the exact parent and target, checks Git blob/source extents/modes and independently copies all exact source rows to new empty output. No actual physical gameplay claim.
