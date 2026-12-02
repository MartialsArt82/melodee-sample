# Melodee Verbal integration — experimental ARM64 build

Development fork of **Melodee by Kerem Kiliç (Ellic Studio)**, based on 0.11.0, with Verbal by Paul Weigl.

- Native **MENU → HERE → VOICE MIDI** on Plugin instrument tracks.
- Internal microphone capture and live MIDI monitoring through the selected synth, including the bundled two-oscillator Verbal Instrument. No effect-channel/helper-track setup.
- After Stop: background pitch analysis, short-error cleanup, optional scale/chords and all requested straight/triplet quantize grids through 1/64T.
- Automatic, undoable pattern insertion and opening of the piano roll. ADD preserves existing notes; REPLACE is explicit. Normal project save/reload retains the notes.
- Bounded capture, cancellation and target validation. Core/base/SDK pins remain at the upstream 0.11.0 versions.

**First hardware test build.** Desktop integration tests use synthetic mic frames; they do not prove physical MPC Sample latency, CPU headroom or accuracy for every voice. Follow the included guide and use headphones.

**Manual SD-card installation only, no SSH/root commands.** This custom ZIP is not signed for the original Melodee auto-updater. Keep your working card/autorun backup. The package reuses public upstream 0.11.0 runtime/stem assets and includes their licences; the fork has its own boot art. No stock firmware or paid plugins are included. Your existing MPC installation has not been changed remotely.

[Guide](https://github.com/MartialsArt82/melodee-sample/blob/verbal-integration/docs/VERBAL-USER-GUIDE.md) · [Verbal source](https://github.com/MartialsArt82/verbal-sample)

[Support development on Ko-fi](https://ko-fi.com/paulweigl/tip)
