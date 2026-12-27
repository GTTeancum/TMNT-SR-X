# Reached original managed source landmarks
Actual ParisEngine #16342 Shader.Load:
- IL 0x18 LoadContent<Effect> via default #20057, 0x1d store _effect, actual constructor/load is already complete.
- 0x29/0x2e/0x33 FindParameter("WorldViewProj") and store.
- 0x3f/0x44/0x49 FindParameter("DiffuseColor") and store.
- 0x55/0x5a/0x5f FindParameter("Timer") and store (null is valid only from actual complete FNA collection lookup; no source Timer.SetValue here).
- 0x6a Matrix.Identity then 0x6f EffectParameter.SetValue(Matrix); FNA #2896 actual 4x4 layout stores M11,M21,M31,M41,...,M14,M24,M34,M44 through retained value pointer.
- 0x7a Color.White, 0x82 ToVector4 (#1379 each actual byte divided by 255), 0x87 EffectParameter.SetValue(Vector4) #2908 actual XYZW stores.
- #16353 Indexed.Load calls base then PaletteTex and PaletteID lookups, stores.
- #16293 Font.Load calls base then TextColor,TextOutline,TextureSize lookups, stores.
- #16301 Gradient.Load calls Font base then TextColor2,GradientY,Smooth; #16309 InnerOutline.Load calls Font base then TextColor2,Is8Way; #16261 InnerGlow.Load calls Font base then TextColor2. Simple has no extra Load override.
- #16319 accesses Effect.Parameters then #16320 invokes exact collection indexer, catch returns null; FNA #2912 forwards ordered list using exact String.Equals and returns null if not found.
- FNA #4258 raw ReadAsset effect IL 0x359 actual GetGraphicsDevice, 0x361 newobj Effect #2810, 0x368 Name set after ctor returns. Effect.Name here is actual authored backslash arg1. #4255 normalizes only dictionary key loc1 at 0x3f, and calls ReadAsset with original arg1 at 0x62/0x64. Shader wrapper retains authored _path from #16338.
- FNA #2810 ctor samplerMap new before base GraphicsResource ctor, then GraphicsDevice setter, native FNA3D_CreateEffect, INTERNAL_parseEffectStruct #2817, CurrentTechnique=Techniques[0], alloc stateChangesPtr, render/sampler/vertex-sampler change counts zero; only after successful full ctor and Name store may FNA FileContentManager RecordDisposable/dictionary and Paris ObjectCacheItem publish.
- Source wrapper five construction/load chronology retained R80. Actual #15537 first Indexed construct+field store, UseGlobal=true, Load, false; next four wrappers constructed+fields stored before UseGlobal=true and ordered Load4, false.
