# R71 – actual V24 normal source title music continuity

R70 selected once in the sole normal V24 build; no new source code in this
round. Original Game.exe MainMenu.StateTitleScreen method 1869 conditionally
calls PlayMusic(name,true,true,1.0f) at IL 0x160 for MenuSettings
PressAnyButtonMusic.ID when CurrentMusicName differs. Retained exact original
setting/event is MUS/Menus/MainMenu, GUID c8c4306c-ff33-44b2-b685-9e2b1ed991ff,
flags 0x1641, original source loop range [67765,2236235); R70 exact authorized
source file and source identity guards, prequeued actual physical title slots
only. R70 earlier host UBSan verified bit-exact source PCM including loop wrap;
that host wrap is not a guest wrap claim.

V24 actual live in-guest record, observed 22:41 ET Dec25, phase29 (strict
normal title frame gate reached), source Main context 2768 kind2, manager
state5, source original title state1, diagnostics Main [100,100,100,120,102,
388,6,100]. Logo milestone frame1237 checksum2147160773 /129600 pixels.
Original Video first completed custom frame2744 / checksum1341745738 /
230400 actual physical pixels; media transition marker485=1, actual 5755
source images read,13 uploads,5 render visits, full file verification and true
native natural EOF/Stop, exact 4787200 original PCM frames physically
completed. Actual completed Main title frame2935 checksum327396631 /
129600 pixels, title marker486=1. These are actual ordinary native title
frame receipts, not a class/screenshot-only diagnostic.

Native title stream diagnostic w560..575:
[100,100,0,100,100,100,491520,360448,15,11,0,1,2,282,0,50].
Actual native current source cursor491520, completed360448; 15 submitted
and11 completed slots, physical channel2, source not exhausted, actual native
IsPlaying=true, no Audio failure. The prior V23 source underflow was
cursor20480/completed20480, 5 submitted/DONE, exhausted0, playing0. R70
therefore passed the former native source gate under actual normal title
loading/rendering; no generic SFX/music change or synthetic clock. Stale
scalar SFX handle282 is not a music event identity. Guest record has not
established a title loop wrap: live cursor is below source loop end2236235.
No consent, real user input, selected Hero, or gameplay claim. No separate
guest or screen-only request, no output media committed. Terminal runner
artifact is separately owned by the native builder.
