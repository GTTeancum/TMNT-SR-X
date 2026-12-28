# R134 exact original SaveGame constructor collection allocation order

Fresh original Game.exe #394 and ParisEngine IL/metadata TypeSpec audit against authorized restored executables. Source-only, no new achievement functionality, user action or guest.

Original #394 has five distinct directly created game collection objects in literal order:
1. List<string> Cube ctor0x14.
2. List<Guid> Vault0x1f.
3. separate List<Guid> Corps0x2a.
4. LastStory empty string at0x3a, **not a collection**, then List<Paris.Game.HeroInfo> Heroes ctor0x40.
5. Dictionary<string,Paris.Game.StageCompletionInfo> Story0x4b.
Then actual base #13347→#13318→#13319 allocates distinct Dictionary<string,Paris.Engine.Save.LockState> at0x1d (empty mandatory original base constructor state only, no achievement-specific extension); actual #13318 GenerateStatList0x22 returns distinct List<Paris.Engine.Stats.Stat>, store0x27. Therefore **seven retained distinct collection identities** (five game and two base), plus actual nineteen individual Stats objects from already-published source stats. Do not infer collection identity from empty count or duplicate a shared collection.

PlayerManager #10343 genuine separate netSync dictionary and playerInfo list before source Manager publication. CharacterManager original #1099 genuine separate list before actual folder enumeration, reserved manager identity not yet public. Original #1106 real FileInfo snapshot objects and actual native enumeration order, not static sorted roster. Actual default typed CharacterInfo call remains next unsupported.

Original base #13361 Reset→#13320→#13405 volatile _saveUpdated=false then PlayerName default/LastStage empty; Game #407 actual Vibration=true then Cube/Vault/Corps Clears, #414 actual Heroes.Clear before nested CharacterManager. Final ResetStory remains later distinct source occurrence. Actual source capture must distinguish these pre-Hero stores/clears from completed SaveGame constructor or registration. No Save writer, user input or legal acceptance.
