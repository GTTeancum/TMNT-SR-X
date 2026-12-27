# R94 fresh original Prologue DialogBubble notice source boundary after recovery

Fresh exact original ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805,
authorized original recovered by Asset. Fresh pinned dnfile 0.18.0,
dncil 1.0.2, pefile 2024.8.26 ordinary managed metadata read. No
native playback, guest, source user action, or new media. Prior
R93 private host outputs were lost and are not claimed verified here.

Game.exe GameSoundEventInstance.OnPlay #1389: call base OnPlay
0x0d, read actual _bubbleLoc.IsValid at0x18, only on true actual
MessageSystem.GetSingleton, sender null, ID29, actual typed payload
CharacterID.ID, retained bubbleLoc, actual event Name and actual original
Duration, both network flags false at0x4b. Do not infer from waveform
duration or use a generic no-op. Existing GameSoundEventInstance parser
uses actual Loc validity and source character identity.

ParisEngine CutsceneContext.ProcessMessage #19700 base MenuContext
0x05 then actual instance _dialogBubble.ProcessMessage 0x13 with same
sender/id/param. #19847 DialogBubble.ProcessMessage switches ID25..29;
actual ID25 typed SoundMessageParam Contains("VOBubble_") branch,
not a universal show. Actual ID29 typed DialogMessageParam via isinst
at0x12f, actual Character, DialogText, SoundName, Duration getters,
ShowDialogBubble #19842 at0x157. Actual three named narration events
must route same existing current registered Prologue ContextInfo and
dialog instance, not a detached preview or Main-only source branch.
Actual #19847 ID26 stops matching sound/hides bubble, ID27 marker
specific path, other source branch must retain original meaning.

Fresh #19835 Init assigns actual typed menu objects DialogBubbleHUD
(sets hidden), DialogBubbleText, DialogBubblePortrait. #19836 Reset
shouldShow=false, timer0, actual HUD hidden, actual guest speaker set
cleared; no invented fresh context. #19842 direct non-marker source:
1. Store actual speaker and sound. If OldText null or !ShouldShow,
   set ShouldShow true and FadeTimer0.
2. Read actual existing DialogControl.Text to OldText.
3. Set actual HUD.Visible from actual original SubtitlesEnabled.
4. Set actual typed DialogControl.Text to supplied LocID; actual Dialog
   ClearOnDone=false. Read actual parsed Lines.Count; if >1 call
   SetAutoAdvancePerBlock with original event description Duration.
5. UpdatePortrait #19844: literal Portrait+speaker, actual retained
   Animator.HasAnimationByName, set exact animation + Visible=true
   only when present; otherwise actual Visible=false.
6. RefreshDialogBubbleSpeakerActive #19839: if sound and speaker
   nonempty, read actual SFX index. If >=0, invoke actual
   ResetSFXParameters then SetSFXParameter("CharActive", activity).
   Activity #19840 checks actual guest speaker set then actual
   PlayerManager.Players forward IsCharacterActive, not selection
   inference. No implicit source fallback or created speaker.

Actual ResetSFXParameters #20344 and SetSFXParameter #20349 verify index
against real _sfxEvents then invoke same source event. #20398 enumerates
actual parameter list and writes each default; #20402 dictionary
TryGetValue and if found actual setParameterByID. Thus a truly empty
event parameter list and absent CharActive produce no backend write,
but still genuine source method occurrence. Prior source MADP for three
named Prologue narration events had parameter_slot=-1; that private
metadata must be regenerated/reverified after recovery before claiming
actual parameter absence for a new candidate.

#19837 Tick refreshes speaker and actual UpdateTextPosition, increments
timer, when !ShouldShow and actual HUD visible hides at .86s and clears
OldText; actual Clamp expression at.8/.06 has discarded result. #19846
Hide clears sound/marker names, reads existing DialogControl.Text,
sets ShouldShow false and timer0. #19838 Render sets actual HUD Visible
to original SubtitlesEnabled ? ShouldShow : false; #19703 context
render still calls actual CutscenePlayer then base MenuContext. Do not
insert extra render invocation merely because method exists.

Native source integration remains fail-closed: pinned original
ProductMessageTails only supports Main/Mission/Character current
source kinds. Prologue virtual dispatch must prove same actual
registry/ContextInfo/object/dialog owner, authenticate original in-flight
typed audio Message25/29, execute actual base MenuContext then actual
dialog owner. Actual HUD/dialog parser/portrait and parameter owners,
and later actual stop/marker callbacks remain concrete dependencies.
No enum-only bypass or fabricated registered source owner.
