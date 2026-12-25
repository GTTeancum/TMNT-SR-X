# R43 — exact normal original AudioManager SoundSettings source read

Actual normal boot worker composition review found a source gate before
first native full run: High PreloadAssembly's reached-asset authority
covers actual TLS source visits and CharacterManager worker only.
Original ProductAudio's actual AudioManager.LoadSettings callback
reads global typed Audio/SoundsSettings after all 2790 source
events (2746 SFX, 44 music), 3 banks, 8 global parameters and before
source settings rows/writes. The actual root delegates global source
read authorization to PreloadAssembly, so that exact source read would
fail unless actual Audio worker owns it.

Apply this two-file opt-in to coherent recovered normal native source.
No-fuzz and actual NXDK i386 native syntax PASS. ProductAudio header
ABI grows one flag, so rebuild actual clients.

Public `marvel_original_product_audio_owns_sound_settings_read`
requires same actual source generation, exact canonical source key,
actual registered original Audio worker, actual physical prefix ready,
all original published events/bank/global receipt, zero source settings
rows/initialization and the new explicit synchronous actual source
read-inflight flag. The flag is set only around true original
LoadSettings global file read, source pointer membership and exact
previously qualified original decoded bytes, then cleared. Recovered
immutable raw data proof is not actual original source LoadSettings;
only actual read accepted sets actual_settings_loaded.

High is integrating the exact AUDIO-role callback in same genuine
PreloadAssembly, passing its actual AppAudio ProductAudio object.
No broad content allowlist, additional worker/endpoint, fabricated
source setting values or FMOD DSP claim. Actual normal guest audio
occurrence remains pending. Earlier AIN1/AUD1 scoped guest results
remain separate. RCF2 actual original second camera/Fader guest frame
has already passed independently.
