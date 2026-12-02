# Verbal integration validation — 2 December 2026

Experimental integration into **Melodee by Kerem Kiliç (Ellic Studio)**, based on tag `v0.11.0`. Verbal Instrument source is pinned to `MartialsArt82/verbal-sample` commit `20f9a1a`. Base, core and plugin SDK revisions are unchanged.

## Desktop results

- Application compiled with `-Wall -Wextra -Werror`.
- Application suite: 64 tests, successful; five platform-dependent plugin-host checks skipped on the x86-64 desktop.
- Actual host integration test passed three consecutive runs, as well as within the suite: synthetic microphone frames enter the engine input, the worker captures and analyses the take, quantized A3/C4 notes appear in the pattern and Roll opens automatically. Undo/redo and project save/reload preserve the expected events. Closing a subsequent session releases its worker.
- Portable analysis checks: pitch, onset timing, all eight straight/triplet quantize grids, generated chords, note bounds, silence and cancellation. Additional cases cover a held note with vibrato and a brief octave error, plus two separate same-pitch syllables.
- Unchanged core suite: four tests passed with a 64 MiB test-process stack. Its standalone desktop executable overflows the default 8 MiB stack; no core source or application runtime stack setting was changed.
- Audio self-test: finite output, peak 0.630017, RMS 0.0789268, silent release tail.
- Random interaction test: 12 seeds × 3,000 operations, no failures; motion script: 23 checks, no failures.
- UI previews: 433 pages, zero text issues and zero control breaks.

The host test checks the real microphone-input-to-pattern code path with synthetic input. It does not substitute for a physical microphone or device CPU test. Verbal Instrument's MIDI-to-audio behavior is also tested in its separate plugin repository.

## ARM64 results

GitHub ARM64 run [46898779319](https://github.com/MartialsArt82/melodee-sample/actions/runs/46898779319), source commit `c31585d`, passed compilation, all 64 application tests (one optional Zig test skipped), four core tests, host capture-to-Grid checks before and after stripping, audio self-test, randomized interactions and all 433 UI previews. Package construction and its checksum checks also passed. That run failed only while uploading preview images with restrictive file permissions; the workflow corrects their read permissions before publication. This is native ARM64 testing on a Linux runner, not a physical MPC Sample test.

## First MPC Sample acceptance test

Use a spare SD card or preserve the working autorun backup. Follow [the user guide](VERBAL-USER-GUIDE.md); do not use the original automatic updater for this fork.

1. Connect headphones, load Verbal Instrument on an empty Plugin track and check pad playback.
2. Open **MENU → HERE → VOICE MIDI**. Confirm that singing moves the input meter and plays the selected synth, without raw microphone monitoring.
3. Use internal tempo 87 BPM, four bars, 1/8 quantize, Chromatic/Mono and ADD. Sing two clearly separated pitches, then a held pitch. Stop and wait for analysis.
4. Confirm that Roll opens, notes have the expected pitch and rhythm, and Play reproduces them through Verbal. Inspect both note starts and lengths; real mic timing has not yet been calibrated.
5. Undo and redo the insertion. Save, reload and verify the notes and synth state.
6. Test ADD with existing notes. Test REPLACE only on a disposable pattern, then undo it.
7. Cancel a take, leave the page and unplug headphones during capture. Confirm there are no stuck notes or unintended pattern changes and that original input settings return.

Report base firmware version, sample rate, tempo, quantize/cleanup settings and the failing step for any device issue. No hardware validation is claimed before these checks are completed.
