# Shared original CamBlock.SendEndOfCamblock

Independent source-only implementation of Game.exe #746 (151 IL bytes), actual original managed method. It reads the active Scene2d once, enumerates the actual Waves, for each wave obtains the actual group ID and authored group, enumerates the actual retained member pairs, and resolves each member GUID through the actual Scene2d.GetGameObjectDataByID (#13224). Null resolved data is skipped; a present data object yields its actual GameObject (recipient may be null). MessageSystem.SendMessageTo (#13793) is invoked directly with the same CamBlock sender, message 37, null argument, false, false. No broadcast, deduplication, sorting, synthetic wave members, actor dispatch implementation or network transport.

Both actual enumerators are disposed in source nested-finally order, including failed iteration/dispatch. A false adapter result denotes incomplete execution, not source-level success. Genuine retained providers for Scene2d, wave/group membership, lookup and message system remain unbound. This does not prove actual actor messages or native gameplay.

Verified isolated C11 warnings-as-errors/UBSan fixture: PASS 64 abstract callback-order and failure checks. No selected startup/root changes, native compile or guest run, no held verification. 
