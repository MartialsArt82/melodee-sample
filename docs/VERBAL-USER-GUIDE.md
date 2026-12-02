# Melodee Verbal integration — v0.11.0-verbal.1

An experimental development fork of **Melodee by Kerem Kiliç (Ellic Studio)**, with Verbal by Paul Weigl. The native Voice MIDI page captures microphone audio, monitors a selected plugin instrument, analyses the take after Stop and writes cleaned/quantized note events directly into that track's pattern. The piano roll opens automatically. There is no MIDI file import or another recording pass.

## Install on a separate card or keep your working autorun backup

This package targets MPC Sample with the same base firmware builds as Melodee 0.11.0: 1.3.0.12, 1.4.0.7 or 1.4.0.8. The new hardware workflow still needs a device test. Your current Melodee installation is not changed by building or downloading it.

1. Shut down the MPC Sample. Back up the card, especially `autorun` and your projects. A second card makes returning to your working version easiest.
2. Extract **Melodee-Verbal-v0.11.0-verbal.1-MPC-Sample.zip** onto the card's root. The root must contain `autorun/`, `autorun.sh` and `Melodee/Plugins/Verbal Instrument/VerbalInstrument.so`.
3. For an existing plain Melodee SD setup, move the old `autorun` folder aside before copying the extracted one, while keeping your `Melodee/Projects` and other data. Do not mix application binaries from different packages. For SampleBoot/multiple mods, use its existing procedure for the `autorun/mods` entry instead of replacing its boot launcher.
4. On firmware 1.4 keep **Developer Mode** enabled as for ordinary Melodee. No SSH, root commands or stock-app injection are required.
5. Boot the card and check About: **v0.11.0-verbal.1**. This fork has an original VERBAL boot screen. Original Melodee attribution remains in About and the documentation.

**Manual SD installation only:** this is not an update signed by the Melodee author. Do not feed this ZIP to the original app's automatic update dialog/web updater. The ZIP uses the published Melodee 0.11.0 runtime scripts, stem tools and licences unchanged; the app binary and boot art are rebuilt for this fork. The package checksum and SD runtime checksums are generated for these actual files.

## Create the synth track

1. Connect headphones. They must remain connected while the microphone page is active (line out also counts as a connected output; avoid speakers feeding the mic).
2. Select an empty track with **PAD BANK + pad**, then **SAMPLE** if necessary.
3. Select **Plugin**, push, and load `Melodee/Plugins/Verbal Instrument/VerbalInstrument.so`.
4. Play a pad to check sound. The instrument has four pages: Oscillator 1, Oscillator 2, Tone/Detune/Glide and Envelope. Encoder browse/push selects a page; K1–K3 edit it. Oscillator 2 Blend starts at zero.
5. Stop transport and leave normal SEQ RECORD off. For a first take use an empty pattern and the internal clock. A compatible instrument such as an installed Melodee synth can also be the selected target; Voice MIDI is host-side, not restricted to the Verbal synth.

## Sing into the Grid

1. On the instrument's Stage **hold the main encoder** to open MENU.
2. Select **HERE** (B2), then turn to **VOICE MIDI** and push.
3. The host chooses the internal mic, suppresses the raw-input monitor and plays detected notes through the selected synth. There is no effect insert or manual mic routing on a MIDI helper track.
4. **B2** cycles three control rows; K1–K3 edit the displayed row:

| Row | K1 | K2 | K3 |
|---|---|---|---|
| TIMING | Quantize: Off, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/32T, 1/64, 1/64T | Bars, 1–16 | ADD or REPLACE |
| PITCH | Root C–B | Chromatic / Major / Minor | Mono / Major / Minor / Fifth / Octave / Maj7 / Min7 |
| INPUT | Analysis gain −12…+24 dB | Gate −70…−20 dB | Cleanup minimum duration 20…150 ms |

Start with **1/16, 4 bars, ADD**, Chromatic/Mono, gain 0 dB, gate −48 dB and cleanup 60 ms. B2 cycles rows; the encoder also selects rows. The selected track and pattern are the destination; choose a different target before opening Voice MIDI.

5. Press **B3 RECORD** (or push the encoder). The host starts playback from the top and captures the configured number of bars. Sing while **SING NOW** is shown. This first build starts immediately, without a count-in.
6. Press **B3 STOP** or the physical **STOP** to end early; otherwise it stops after the chosen length. The progress bar shows **CLEANING + QUANTIZING**.
7. On success the target's **Roll/Grid** opens with the new notes. Press Play to hear them through the same instrument. Edit pitch, timing and lengths as usual.
8. **SHIFT + −** undoes the whole note insertion; redo restores it. Save the project normally to keep the notes and synth state.

**ADD** preserves existing notes. **REPLACE** replaces notes starting inside the chosen recording span; it is an explicit choice and is undoable. Short early stops keep the configured pattern length. No notes means the pattern is left unchanged.

## Behavior and limits

- Monophonic singing/humming: chords are generated from one detected root. This is not polyphonic transcription.
- The live monitor is provisional and has detector/audio latency. Offline analysis uses lookahead and source-frame timing, so stored events do not inherit that live-monitor delay. Audio-clock alignment is estimated at the first processing block; device measurements are still needed.
- Internal, fixed tempo only. A tempo change cancels the take. External clock/MTC recording is refused. Start with a straight pattern and no swing for timing checks.
- Capture is bounded to 120 seconds. Maximum 2048 generated notes per take. Analysis runs on a worker; audio rendering has no new allocations, file I/O or locks.
- Cleanup suppresses short pitch runs and bridges short detector dropouts while energy remains present. Quiet syllable gaps stay separate. It cannot guarantee that every incorrectly sung or detected pitch is corrected.
- Leaving the page, selecting another track/project, losing the input or unplugging headphones cancels capture safely. A target modified during analysis is not overwritten. Original input settings are restored on exit.
- A rear-input track/loop can occupy the shared ADC; release that input before opening Voice MIDI. The page reports input conflicts rather than secretly changing other tracks.
- This first host feature has its own pitch/recording settings. It does not expose a general sequencer API to other plugins and does not change stock MPC/Live III support.

## Return to ordinary Melodee

Power down, restore your original `autorun` backup (and original root launcher if using a different one), then boot normally. Your existing projects remain on the card. No device installation is performed remotely by this development task.
