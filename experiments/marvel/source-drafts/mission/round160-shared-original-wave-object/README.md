# Shared original CameraBlockTrigger.ShouldCountWaveObject

Independent original Game.exe MethodDef #759 (SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58), read-only source method 38 bytes IL0000–0025. Actual null object returns false, then isinst ICameraBlockWaveObject, actual null cast returns false, actual GameObject2d.Active checked, true short-circuits CanBlockCameraWhenInactive; only eligible reaches actual typed IsBlockingWaveCompletion. Callback failure preserves output. No actor/level/group ordinals or authored counts. Caller must qualify actual object/interface identity and original virtual source owner; no source root, actor, input, gameplay or forced activation.

Host C11 UBSan/warnings-errors PASS 110/110 isolated abstract callback/order/null/failure cases. No native compile or held verification.
