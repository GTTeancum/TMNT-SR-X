# R137 original CharacterInfo retained lists and serialized Add order

Fresh original metadata TypeSpec and IL, read-only, no implementation, input, guest or independent format work.

Original Game #2460 CharacterInfo constructor allocates five distinct lists, in this order:
- MoveList List<Paris.Game.Menu.MoveListInfo> at0x5a.
- Attack List<Paris.Game.Data.CharacterAttackInfo> at0x16e.
- PowerAttack separate List<Paris.Game.Data.CharacterAttackInfo> at0x1b5.
- ParryAttack separate List<Paris.Game.Data.CharacterAttackInfo> at0x237.
- CharacterCustomSwap List<Paris.Game.Data.CustomHeroSwapSound> at0x443.

ParisSerializers #911 original serialized Read appends to those same retained lists in a DIFFERENT order:
- Attack Add at0x179.
- CustomSwap Add at0x26c.
- MoveList Add at0x6ad.
- ParryAttack Add at0x71c.
- PowerAttack Add at0x7ab.

Each append follows the genuine nested typed value's return; preserve exact object/list identity, no collection reallocation or alias. CharacterInfo is plain System.Object, not ParisObject (no fake GUID/unlink or ParisObject editor-scope override). Base BinaryReadWriter BeginRead/EndRead are literal returns. Original noneditor path setter does not load hero Animator2dData or textures. These are next-source constraints only; current R108 first typed boundary deliberately stops before any read/publication.
