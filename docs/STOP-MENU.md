# Stop-hold quick menu

In the Verbal integration fork of **Melodee by Kerem Kiliç (Ellic Studio)**, package **v0.11.0-verbal.4**.

Tap Stop: transport stops immediately. Hold Stop for 500 ms: STOP MENU opens. Release Stop and the menu stays open. Press a hardware pad, or turn the main encoder and press it / B3 OPEN. B1 BACK closes without navigating. B2 HERE shows the existing context jobs of the underlying page. The encoder-hold menu remains unchanged.

![Stop menu, rendered example](https://github.com/MartialsArt82/melodee-sample/releases/download/v0.11.0-verbal.4/Stop-Menu.png)

The menu and pad lights match the hardware: pad 1 is bottom left, pad 16 top right.

| Left | | | Right |
|---|---|---|---|
| 13 SONG | 14 PROJECT | 15 SETTINGS | 16 LEARN |
| 9 MIXER | 10 VOICE MIDI | 11 EFFECTS | 12 LOOPER |
| 5 SEQUENCE | 6 ROLL | 7 STEP EDIT | 8 MOTION |
| 1 STAGE | 2 BROWSER | 3 RECORD | 4 CHOP |

- VOICE MIDI opens recording on the selected plugin instrument. Select the track first; other track types receive a notice. No destination synth is replaced.
- RECORD is contextual, as in Melodee's existing GO menu: kit recording, audio-track input, or another instrument's Print sheet. CHOP similarly retains its existing applicability checks.
- Basic mode still hides Motion and Looper. These pads remain blank and do nothing.
- Shift+Stop retains panic, Seq+Stop retains its sequence action. Voice recording/analysis, confirmations, loading, exit/card access, modal sheets and lessons take priority.
- Another button, pad or control before the 500 ms threshold cancels the pending hold. Stop's transport action is never delayed. Pad-selection releases are consumed by the menu rather than interpreted as note actions on the destination page.
- This adds a visible menu, not an editable shortcut system. Stop+pad before the menu opens retains existing behaviour.

The interaction was inspired by [DFOS's publicly documented Stop-hold shortcut map](https://getdfos.com/quickstart/menu-settings/), by Damon Flores. This is an independent implementation using Melodee's own renderer and navigation; no DFOS code, graphics or binaries are used. Destinations follow Melodee's own GO layout.

No new firmware requirement: 1.3.0.12, 1.4.0.7 and 1.4.0.8 remain the supported base versions. Physical device verification is still required.
