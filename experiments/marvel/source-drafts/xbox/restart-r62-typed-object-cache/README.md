# R62 source-only restart anchor: actual process serializer and first typed cache
Exact incremental delta across R61/R62 from independently verified R60. Parent 2329 sources manifest fe8f4aea9173d5d82d02050a69f4ff35b54323a4ff21e52455d85b7279faa1ed; target 2331 sources manifest 1337ee01a7c3d721395fabca6c67518662585d88fc761b48b33ed5fe94326295; seven transformed, two new, 2322 unchanged. Source-only, no assets/SDK/binary/log or guest state. R62 full native compile-only 549/549 independently verified; no link or native Scene. Actual original ParisObject serialization field/Monitor and first physical typed ObjectCacheItem (EngineSettings) source owners compile. Subsequent real typed cached content, root and physical Scene providers still mandatory; no fake cache miss or gameplay.
```sh
python3 materialize_typed_cache_delta.py --anchor . --base-anchor ../restart-r60-diagnostic-constructor --base-stage /path/to/verified-r60 --output /path/to/empty-r62-stage
```
Validates exact parent and target manifest, hashes, mode and all source output files; does not alter previous source stage.
