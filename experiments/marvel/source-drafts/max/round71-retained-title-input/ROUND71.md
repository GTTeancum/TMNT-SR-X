# R71: optional exact retained Main input scope (not selected)

Actual V32 strict terminal LOAD29: the same retained Main first posthandoff frame
completed under the original no-input regression (Main context3003, ticket2996,
frame3170, source logical checksum3678875752, 129600 samples, source fixed977).
This is not physical input or acceptance. Current regression title_join still
rejects any real unexpected raw press before source RemoveAllPlayers.

Original Game.exe MainMenu.StateTitleScreen #1869 uses actual raw fresh
SomeonePressedSomething then actual controller selection/remove/add; source
Popup.Tick precedes Main Tick, original ParisEngine #10335/#10337 PlayerManager.Tick
comes afterward. Existing TitleInput fixed check alone did not explicitly bind
the posthandoff current source registry or differentiate these source phases.
This optional patch adds separate retained source scope, never broadens old
boot path. It requires actual already bound same PostbootRootBinding before
handoff, same registered live Main root/context/ticket and synchronized source
state5/no loader/pending, actual source thread and current object. Independent
read-only source callback must authenticate Main Tick vs Popup Tick vs Player
Tick and exact current Paris input scan epoch (not an injected sample).
The existing raw-title press proof still rereads all actual native pad rows,
requires same scan and exact original fresh buttons, input seat/type and
attachment generation. Joined source frame reads require actual same attached
controller generation and genuine current source phase. Earlier Popup frame
and later Main or PlayerManager Tick may share the same actual fixed scan;
neither obtains a newly invented edge.

Root must provide the optional new callback and explicit bind after original
postboot root registration, before handoff, with Mission's distinct actual
source phase predicates and same ParisRuntime.last_input_fixed/source_scan.
No root joins activated; Save/Progress/real repeated native writer, real
physical transport and active legal modal result/persistence remain separate
mandatory dependencies. No fixture/patch acceptance, no Story/hero selection,
no renderer or audio changes. V32 active native candidate untouched.

Validation: exact V32 predecessor two-file patch no-fuzz dry-run and actual
NXDK i386 COFF compile of modified native TitleInput C unit pass. No link,
guest, or simulated physical input tests for this optional patch.
