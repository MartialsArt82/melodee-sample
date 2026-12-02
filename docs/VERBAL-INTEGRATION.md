# Implemented host integration

The native application feature is now implemented on this branch. See [the user guide](VERBAL-USER-GUIDE.md). It uses the existing Recall-ring and Context pattern-edit APIs, so core/base/SDK pins are unchanged. The earlier plan below is retained as design context; a general-purpose plugin sequencer API and direct audio input to arbitrary instrument plugins are not introduced. Instead, the host converts its mic stream to live MIDI and writes the post-analysed take into the selected instrument pattern.

# Verbal integration — development baseline

This is a development fork of **Melodee by Kerem Kiliç (Ellic Studio)**. Original copyright, SPDX and licence notices remain in place. Verbal Sample is developed separately in [MartialsArt82/verbal-sample](https://github.com/MartialsArt82/verbal-sample).

## Baseline and current status

- Branch: `verbal-integration`.
- Upstream tag: **v0.11.0**, commit `37b39d06a9641120c867a7e4d9be10f40e3e19d7`.
- Runtime/base: `da2f7482562a235c7e2876f04f9ddd55276c7429`.
- Shared engine/model core: `b1dd7d6633162a84dfbcac0ff815bb4f646f1b64`.
- Sample Plugin SDK: `c3244406f3ab97632895523c312f21d67c8daa23`.

At the initial baseline only fork documentation and submodule URLs had changed. The submodule commits, application behavior, audio engine and plugin contracts are unchanged. **No new microphone routing, MIDI recording or offline analysis is implemented in this baseline.** It is not a custom firmware download.

The submodule URLs explicitly name the original repositories. Relative `../...` URLs would otherwise resolve to missing repositories under the fork owner's account when cloning recursively.

## Intended workflow

1. Load a Verbal instrument track and choose the internal microphone as its input.
2. Hear the synth while singing and capture the source audio aligned to the project transport.
3. After Stop, analyse the captured audio away from the real-time thread, suppress short false transitions and quantize with the user's selected grid.
4. Commit the resulting note events directly to a chosen instrument track/pattern and show them in its piano roll, without manual MIDI-file import or another recording pass.

An existing Melodee SD-card installation/update should remain sufficient for users; no manual root/SSH commands or stock-app injection are part of the design. Timing compensation can correct the recorded event positions; it cannot eliminate physical live-monitoring latency or guarantee perfect pitch recognition.

## Work packages

### 1. Instrument input routing

Expose/persist input source, monitor and gain for audio-input-capable instrument plugins. Reuse Melodee's existing microphone/rear-input arbitration and speaker protection. Forward the selected input to the instrument instead of clearing it and ensure monitored microphone instruments run while transport is stopped or another page is open. Other synths keep their existing behavior.

### 2. Recording and note commit contract

Provide a versioned opt-in host interface for capture boundaries, transport alignment and target track/pattern identification. Analysis results must be validated and committed on the host control thread as one undoable edit, followed by engine/UI synchronization and normal project persistence. Reject stale results if the project or target changed. Never modify a live pattern directly from plugin/audio callbacks.

The existing shared core owns engine/model/file code. Follow the repository's submodule rules: core changes belong in a separate ellic-core branch/repository, then this fork updates its pin. This baseline does not invent an implementation by editing the checked-out core in place.

### 3. Verbal integration and user interface

Extend Verbal Sample with the agreed host contract, an instrument identity and playback of the same synth from recorded MIDI. Add background analysis with cancellation/progress and the requested quantize choices: Off, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/32T, 1/64 and 1/64T. Keep capture/analysis off real-time callbacks and bounded transfers between threads.

## Validation before a device build

Test routing/idle behavior, note conversion at multiple tempi and host block sizes, note lengths and quantization, undo/redo, save/reload, project switches, cancellation and repeated takes. Retain crash/exit/reboot recovery. Then test a real MPC Sample with the supported base firmware. No device validation has occurred for this integration.

Before a public fork release, replace the upstream boot logo/backdrop with the fork's own art as required by the upstream repository instructions. Keep attribution to Kerem Kiliç (Ellic Studio) in the README, About and release notes. Do not change the user's working Melodee installation while preparing the code.
