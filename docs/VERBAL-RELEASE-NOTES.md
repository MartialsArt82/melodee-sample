# Verbal for Melodee — direct Voice2MIDI setup and native UI

Development fork of **Melodee 0.11.0 by Kerem Kiliç (Ellic Studio)**, with Verbal Instrument 0.2.1 by Paul Weigl. Host version **v0.11.0-verbal.2**.

- **Voice2MIDI** follows Audio in the new-track carousel. One push loads the bundled Verbal instrument and opens microphone recording.
- Native Melodee font, palette, parameter controls and hardware pickup replace the nested custom page selector. Synth pages are immediately editable; B2 returns to VOICE MIDI. SHIFT+B2 retains ARP access.
- RECORD, PITCH, INPUT and the new **MIXER** pages are directly visible. Synth/Voice crossfade, Voice Level and Synth Level provide independent headphone monitoring; the mixer remains adjustable during capture.
- **VOICE MIDI first** in the instrument track's HERE menu. Eight-octave C0–B7 keyboard, actual-register/chord highlights and removal of the old outside pot markers.
- Existing capture, offline cleanup/quantization and undoable automatic Grid insertion remain. Silent takes return to a usable ready state.
- Instrument Express now scales MIDI velocity amplitude; 1.00x preserves the previous default sound. Plugin IDs and all 31 parameter positions are retained. Core/base/SDK pins are unchanged.
- **Illustrated German PDF and self-contained HTML handbook**, plus an English illustrated field reference. Guides are inside the SD ZIP and available as separate release assets.

**Experimental physical-device test build.** Automated host/audio/ARM64 checks do not prove physical mic routing, every singing voice's accuracy or device latency. Use headphones and preserve your working card/autorun backup.

**Manual SD installation, no SSH/root commands.** This fork is not signed for the original automatic updater. Supported base firmware remains 1.3.0.12, 1.4.0.7 and 1.4.0.8. The package reuses public upstream runtime/stem assets and retained licences, with original Verbal fork boot art.

[English guide](https://github.com/MartialsArt82/melodee-sample/blob/verbal-integration/docs/VERBAL-USER-GUIDE.md) · [Source](https://github.com/MartialsArt82/melodee-sample/tree/verbal-integration)

[Support development on Ko-fi](https://ko-fi.com/paulweigl/tip)
