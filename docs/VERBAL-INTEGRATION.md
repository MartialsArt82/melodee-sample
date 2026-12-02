# Verbal host integration

Development fork of **Melodee by Kerem Kiliç (Ellic Studio)**, based on tag `v0.11.0` (`37b39d06`). Original copyright and licences remain. Verbal is by Paul Weigl.

## Unchanged dependencies and identities

Base `da2f7482562a235c7e2876f04f9ddd55276c7429`, core `b1dd7d6633162a84dfbcac0ff815bb4f646f1b64` and Sample Plugin SDK `c3244406f3ab97632895523c312f21d67c8daa23` remain pinned. Instrument ID `VbSi`, effect ID `VbSm`, 31 parameter slots and state-chunk format remain compatible. Voice2MIDI is a creation shortcut for an ordinary Plugin track, not a new serialized engine kind.

## Control and audio paths

- The Voice2MIDI carousel choice resolves the bundled instrument at the card's `Melodee/Plugins/Verbal Instrument/VerbalInstrument.so` and uses the normal plugin loading/undo path. Missing media or package assets leave the track unchanged.
- The host acquires the mic through existing input arbitration, reads bounded Recall-ring copies on its worker and sends provisional note-on/off messages to the selected instrument for live monitoring.
- After Stop the worker analyses the captured source frames, cleans short errors, applies scale/chord choices and timing quantization. The control thread validates the destination, commits one undoable pattern edit through existing Context APIs and opens Roll. Normal project save/reload retains MIDI notes and plugin state.
- The new dry voice monitor reads an atomic gain in the app audio callback and adds a smoothed, saturated mic signal to headphone/line output after host rendering. It allocates nothing and takes no locks. It cannot feed the detector, Recall buffer, exported take or USB stems. Main physical volume is applied. Synth monitor level uses existing track-level commands and is restored at session end. Session mixer values are not new project-file fields.
- A session stays live on instrument Stage while editing the synth; leaving Stage/Voice2MIDI, changing tracks or losing headphones releases it and restores previous input settings. Empty takes return to ready without a dead page.

## Native interface

The host advertises the optional `verbal.native-ui/1` VST2 capability. Updated Verbal declines its custom screen only when that capability is present. The host then draws the normal native parameter pages from the sidecar, with Melodee's selected font, palette, parameter arcs, cards and takeover behavior. Other plugins are unchanged; older SDK hosts retain Verbal's compatibility screen. This is a private opt-in UI preference, not a general new SDK sequencer or instrument-audio-input API.

Native Verbal pages add an eight-octave C0–B7 keyboard. Voice2MIDI exposes RECORD, PITCH, INPUT and MIXER; the first HERE action is VOICE MIDI. B2 on the synth returns to recording, and SHIFT+B2 retains ARP access.

## Validation and limits

See the [field guide](VERBAL-USER-GUIDE.md) and [test report](VERBAL-TEST-REPORT.md). Capture remains monophonic, bounded to 120 seconds and 2048 generated notes, with internal fixed tempo only. Offline cleanup cannot guarantee perfect recognition. First physical tests of the new monitoring/UI remain necessary. The fork uses original Verbal boot art; recovery scripts and runtime behaviour outside this integration remain unchanged.
