# Verbal / Melodee v0.11.0-verbal.4 — validation

Integration fork of **Melodee 0.11.0 by Kerem Kiliç (Ellic Studio)**, with Verbal Instrument 0.2.2 by Paul Weigl. Core/base/SDK pins and plugin IDs/31 parameter slots remain unchanged.

## Desktop checks

- Build uses `-Wall -Wextra -Werror`.
- Actual VST2 host loads the bundled instrument, negotiates native Melodee UI instead of the SDK custom screen, sends MIDI and verifies audible finite synth output.
- Actual host capture test: synthetic microphone frames -> capture -> offline analysis -> quantized A3/C4 notes -> automatic Grid -> undo/redo -> save/reload -> cancellation before queued Play. Live mixer gain/mute and source-input independence are checked.
- Pure monitor checks verify a 0.5 voice level, complete mute and unchanged input samples. The app adds this monitor after rendering, so it cannot change the captured source.
- Application suite: 65 tests, five architecture-dependent skips on x86-64. The old five-type/Chord-first fixture expectations were updated for the requested sixth type and Voice-first menu, then the affected shell suite passed. The release workflow repeats the full suite on native ARM64.
- Unchanged core: four tests pass with a 64 MiB test-process stack.
- Audio self-test: peak 0.630017, RMS 0.0789268, silent tail.
- Random interaction checks: 12 seeds x 3,000 operations, no failures; motion script 23 checks, no failures.
- UI rendering: 443 pages, zero text issues and zero control breaks. All twelve Verbal documentation states are also checked separately.
- Plugin tests: guarded SDK drawing/strides, native ABI, detector/DSP regressions, instrument note-on/off and release silence. Lowering Express to 0.25x measurably lowers instrument energy. Both plugin roles cross-build for ARM64.
- Illustrated handbook: Illustrated PDF with embedded Rubik font, plus self-contained HTML. Source images are rendered examples of the implemented interface, not claimed physical-device captures.

## Release gates

The ARM64 workflow builds the real host and instrument, runs application/core tests, capture/audio/interaction checks, UI audits and the stripped-binary host test before packaging. The SD ZIP requires AArch64 ELFs, validates unchanged upstream assets, ZIP CRC and actual runtime checksums. Published assets carry SHA256SUMS. Guides are inside the ZIP and supplied separately.

## Physical test still required

Use a spare card or retain the working autorun backup. Connect headphones, choose Voice2MIDI after Audio, confirm automatic instrument loading and open MIXER. Check both crossfade ends, independent Voice/Synth levels and silent capture with both off. Open the four native synth pages, verify all K1–K3 controls and eight-octave/chord highlights. Confirm VOICE MIDI is first in HERE. Then record two sustained notes, stop, inspect the Grid and test undo/redo plus project reload.

Device microphone routing, new dry-monitor behaviour, accuracy for real voices, CPU headroom and physical latency remain unverified. Dry voice is headphone/line monitoring only; it is not in USB stems or recorded audio. Session mixer/capture values are not per-project synth parameters. Internal fixed tempo only; no count-in, maximum 120 seconds/2048 notes. Offline cleanup cannot guarantee perfect recognition.

## Startup crash correction

The uploaded report locates the fault in the released instrument at offset 0x2004: a right-input read in Plugin::process. The instrument declares zero audio inputs. Its old adapter nevertheless accessed in[1], beyond the host's one-slot dummy array. The plugin now entirely skips input-pointer inspection in instrument builds. The two-input effect retains its input path. Firmware 1.4 is not needed to correct this defect.

The protected-page test reproduces the pre-fix native SIGSEGV (exit 139) and passes against the corrected plugin. The same test also accepts nullptr inputs and runs in the ARM64 host release workflow. The targeted native analysis, guarded-input and actual host-to-Grid tests pass. No private crash report/action history is published. Physical verification on the affected unit remains pending.

## Stop-hold quick menu

v0.11.0-verbal.4 adds a latched 500 ms Stop-hold destination map in the existing Melodee renderer. Regression checks cover the hold threshold and clock rollover; immediate transport Stop; short/released/interrupted holds; pad-to-Mixer and encoder-to-Voice-MIDI navigation; B1 cancellation; confirmation/loading ownership; Shift+Stop panic; and Seq+Stop sequence links. Consumed menu pad releases cannot act on the destination page. Existing encoder-menu navigation, Basic filtering and the guarded zero-input crash test remain in the release gates.

The `menustop` renderer example is added to the preview audit. Hardware pad/button feel and timing remain pending a physical MPC Sample test. No DFOS binary or source was used; only its public interaction documentation inspired the menu.
