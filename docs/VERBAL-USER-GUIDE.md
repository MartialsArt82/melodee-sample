# Verbal for Melodee — illustrated guide

**v0.11.0-verbal.4**, based on **Melodee 0.11.0 by Kerem Kiliç (Ellic Studio)**, with Verbal Instrument 0.2.2 by Paul Weigl. MPC Sample only. The integrated host captures the microphone, monitors the synth, analyses the take after Stop and inserts MIDI notes directly into the selected Melodee pattern. Its Grid opens automatically.

## Crash fix in this release

Firmware 1.4 is not required for this fix; 1.3.0.12 remains a supported target. Verbal Instrument 0.2.2 fixes an out-of-bounds read of a nonexistent second audio input in the zero-input synth adapter. Replace the old instrument binary even if you keep an existing project. All MIDI/Grid, mixer and UI features are retained.

## Stop-hold quick menu

Press Stop to stop transport immediately. Keep it held for **0.5 seconds** to open **STOP MENU**. Release Stop: the menu stays open. Press a pad to open its matching tile, or turn the encoder and press it / **B3 OPEN**. **B1 BACK** cancels. **B2 HERE** opens the current page's context jobs. Pad 10 opens **VOICE MIDI** on the selected plugin-instrument track; it does not change tracks or load a different synth. Other track types receive an explanatory notice.

The tiles follow the hardware pad layout (1–4 at the bottom, 13–16 at the top). Basic mode still hides Motion and Looper. Shift+Stop remains panic, Seq+Stop retains its sequence job, and active takes, loading, confirmations and other modal controls take priority. Another button, pad or knob used before the hold threshold cancels the long-press gesture. Only the displayed menu's pads select pages; there are no new blind Stop+pad shortcuts.

![Stop-hold quick menu](https://github.com/MartialsArt82/melodee-sample/releases/download/v0.11.0-verbal.4/Stop-Menu.png)

[All destinations and controls](STOP-MENU.md). This is an independent Melodee-style implementation of a shortcut overview, inspired by DFOS's documented Stop-hold map; no DFOS code or assets are used.

## Install and start

Power down and back up your working card/autorun, or use a spare card. Replace the backed-up autorun and Verbal Instrument folders with the complete matching release package at the card root; keep your projects. Both the Melodee binary and Verbal .so must be updated. It supplies `autorun/`, the root `autorun.sh`, and `Melodee/Plugins/Verbal Instrument/VerbalInstrument.so` with its native parameter-page sidecar. Retain the usual Developer Mode setting on firmware 1.4. No SSH or root commands are needed. This is a manual SD package, not an update signed for the original automatic updater. Supported base firmware remains 1.3.0.12, 1.4.0.7 and 1.4.0.8. For SampleBoot, retain its existing mod-entry procedure.

Connect headphones before starting. Check About for **v0.11.0-verbal.4**. Select an empty track, turn to **Voice2MIDI**, immediately after Audio, and push. The bundled Verbal instrument loads automatically and the recording page opens. Internally this remains a compatible Plugin track; it does not add a new project-file engine type.

![Voice2MIDI in track selection](images/verbal/new-track.png)

## Controls and navigation

- **VOICE2MIDI page:** turn the main encoder or press B2 NEXT PAGE to select RECORD, PITCH, INPUT or MIXER. K1–K3 edit that row. B3 RECORD starts; B3 STOP or physical STOP ends the take. Encoder push also starts/stops.
- **B1 SYNTH:** open the native synth controls. The microphone session remains live while editing Stage. Turn the encoder or use −/+ for the synth pages; K1–K3 edit immediately, without a separate page-confirm screen. B1 SYNTH also advances the synth pages.
- **B2 VOICE MIDI on the synth:** return to recording. SHIFT+B2 retains access to Melodee's ARP page. B3 FX opens the ordinary track effects; SHIFT+B1 is the ordinary instrument picker.
- Hold the encoder for MENU, select HERE: **VOICE MIDI is the first entry** on instrument Stage, Edit and Roll. This also opens recording for another compatible plugin instrument.
- The thin gauges and any takeover indicators belong to Melodee's normal physical-knob pickup. The old additional outside dots are removed. A physical pot may need to cross the saved value before changing it.
- The keyboard spans **C0–B7: eight octaves / 96 notes**. Only actual sounding/generated registers are highlighted, including chord notes. Notes outside that range still exist; the keyboard is a display, not an input control.

![Recording](images/verbal/record.png)

## RECORD — K1, K2, K3

| Field | Range | Meaning |
|---|---|---|
| QUANTIZE | Off, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/32T, 1/64, 1/64T | Snap analysed starts and ends to this timing grid. T means triplets. Off keeps estimated source timing, rounded to project ticks. This is not a live detector-latency setting. |
| BARS | 1–16, maximum 120 seconds | Capture length from the pattern top. Recording stops automatically at the limit; STOP can finish early. The configured span defines the target pattern length and the REPLACE region. |
| WRITE | ADD / REPLACE | ADD keeps existing notes and adds this take. REPLACE removes notes starting in the configured span before inserting the result. Both are one undoable edit. |

Use a new empty pattern, internal tempo, 1/16, four bars and ADD for a first test. Starts immediately: no count-in. Sing two sustained notes, stop, wait for analysis, then play the Grid. SHIFT+− undoes the insertion; redo restores it. Save the project normally.

## PITCH — K1, K2, K3

![Pitch](images/verbal/pitch.png)

| Field | Range | Meaning |
|---|---|---|
| ROOT | C–B | Tonic used by the selected scale. It does not transpose every sung note by a fixed interval. |
| SCALE | Chromatic / Major / Minor | Chromatic permits all semitones. Major/Minor move detected pitches to a nearby permitted scale tone. Start with Chromatic when testing recognition. |
| CHORD | Mono / Major / Minor / Fifth / Octave / Maj7 / Min7 | Mono writes one note. Other choices generate a fixed chord from the detected/corrected root. This is not recognition of several simultaneous singers; fixed chord intervals can include notes outside the selected scale. |

## INPUT — K1, K2, K3

![Input](images/verbal/input.png)

| Field | Range | Meaning |
|---|---|---|
| INPUT GAIN | −12 to +24 dB | Software gain before detection and in the dry headphone voice monitor. It cannot repair clipping that already happened at the ADC. Existing input gain remains part of the signal path. |
| GATE | −70 to −20 dB | Minimum signal energy for note detection. A more negative value admits quieter singing and more noise; a less negative value rejects more noise but can miss soft syllables. It does not gate the dry voice monitor. |
| CLEANUP | 20–150 ms | Minimum stable note-run length and suppression of brief detector errors/dropouts in offline analysis. Higher values smooth more but may remove deliberately short notes. Real quiet syllable gaps stay separate. |

Start at gain 0 dB, gate −48 dB and cleanup 60 ms. For missed soft notes lower Gate slightly. For short unwanted pitch runs raise Cleanup modestly; for fast deliberate syllables lower it. The meter is a relative input indicator, not a calibrated dBFS display. Live monitoring remains provisional; cleanup happens after Stop.

## MIXER — K1, K2, K3

![Mixer](images/verbal/mixer.png)

| Field | Range | Meaning |
|---|---|---|
| SYNTH/VOICE | Synth to Voice | 0: synth only. 100: dry microphone only. Between them both are heard. MIDI detection/recording continues at either end. |
| VOICE LEVEL | Off–100% | Independent dry microphone headphone level. Off mutes your voice without muting note recognition. |
| SYNTH LEVEL | Off–100% | Independent synth monitoring amount while the voice session is active, multiplied by the crossfade and normal track level. Off still permits recording MIDI notes. |

The MIXER row can be adjusted during capture. Other recording settings are fixed for the take. Both levels at Off give silent MIDI capture. Voice monitoring is added to the headphone/line output, outside the detector and recording buffer; it is not written as an audio track or added to USB stems. It is dry and bypasses the master effects. Avoid external speakers feeding the mic.

The session mixer is for auditioning a take. After insertion the microphone closes and the ordinary track level is restored for Grid playback. **Synth page LEVEL** sets the saved instrument output; use Melodee's regular track mixer for final playback volume. Voice-page capture/mixer settings stay in the current app session; they are not embedded in each saved synth patch.

## SYNTH — four native pages

The integrated host uses Melodee's own font, palette, parameter arcs, cards and takeover behavior. Older/unmodified hosts retain the SDK compatibility screen. Plugin IDs `VbSi`/`VbSm` and all 31 parameter positions remain unchanged.

### OSCILLATOR 1

![Oscillator 1](images/verbal/osc1.png)

| K | Field | Meaning |
|---|---|---|
| K1 | SOUND | Sine, Saw, Square, Triangle, Bass, Lead, Organ or FM Bell: the main oscillator's timbre. |
| K2 | LEVEL | Saved synth output, 0–80% linear gain. Independent of the live session crossfade. |
| K3 | EXPRESS | MIDI velocity-amplitude multiplier, 0.25–4.00x. 1.00x is neutral; high settings saturate the amplitude response at full strength. It does not change pitch sensitivity. |

### OSCILLATOR 2

![Oscillator 2](images/verbal/osc2.png)

| K | Field | Meaning |
|---|---|---|
| K1 | OSC2 | Second oscillator's waveform, the same eight choices. |
| K2 | OCT2 | −2 to +2 octaves relative to oscillator 1. |
| K3 | BLEND | 0–100% second-oscillator level relative to oscillator 1. 0 disables it; 100 gives equal oscillator contributions. The sum is normalized to avoid simply doubling volume. |

### TONE AND TUNE

![Tone](images/verbal/tone.png)

| K | Field | Meaning |
|---|---|---|
| K1 | TONE | Low-pass cutoff, 150–10,000 Hz. Lower values darken the synth; it is not a microphone high/low cut. |
| K2 | DETUNE | Oscillator 2 fine tuning, −50 to +50 cents. 100 cents equals one semitone. Most audible with Blend above zero. |
| K3 | GLIDE | Pitch smoothing, 0–250 ms. Higher values slide more slowly; this changes the sound, not MIDI note placement. |

### ENVELOPE

![Envelope](images/verbal/envelope.png)

| K | Field | Meaning |
|---|---|---|
| K1 | ATTACK | 1–100 ms: how quickly a synth voice rises after note-on. Longer attack can sound late even when its Grid note is correctly placed. |
| K2 | RELEASE | 10–800 ms: how long the sound fades after note-off. Does not extend stored MIDI-note lengths. |
| K3 | EXPRESS | The same velocity control as on Oscillator 1; both pages edit the same saved parameter. |

## Analysis, Grid and recovery

![Analysis](images/verbal/analysis.png)

The progress bar shows offline analysis, cleanup and quantization. Successful results open Roll automatically; edit pitch, starts and lengths there as usual. The detected mic input remains monophonic; chords are generated. No MIDI-file import, MMC or replay-to-record pass is used.

![Voice MIDI first in HERE](images/verbal/menu.png)

Use internal, fixed tempo and a straight pattern for timing tests. External clock/MTC is refused; tempo changes cancel a capture. Target/project changes discard stale results. A silent/unstable take keeps existing notes and returns to a usable ready state. Maximum 2048 generated notes. Leaving Stage/Voice2MIDI, changing tracks or unplugging headphones ends the live mic session and restores its previous input settings.

If there is no meter, check headphones, mic availability and gain. Rear-input tracks/loops can occupy the shared ADC. If the meter moves but notes are absent, hum longer notes, reduce Gate or Cleanup, and try Chromatic/Mono. If notes arrive but the synth is silent, check SYNTH/VOICE, SYNTH LEVEL, synth LEVEL, track mute and the main volume. If a pot does not move immediately, cross the saved value for normal Melodee takeover.

**Experimental hardware-test release:** desktop/native ARM64 tests do not establish device latency, every voice's accuracy or physical headphone routing. Preserve the previous working SD package until tested.
