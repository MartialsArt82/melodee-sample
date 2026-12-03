# Melodee / Verbal — Stop-hold quick menu

Development fork of **Melodee 0.11.0 by Kerem Kiliç (Ellic Studio)**, with Verbal Instrument **0.2.2** by Paul Weigl. Complete package **v0.11.0-verbal.4**.

Stop still stops transport immediately. Hold it for 0.5 seconds to open a latched **STOP MENU** with Melodee's native 4×4 pad tiles, typography, colours and matching pad lights. Release Stop, then press a pad, or turn/push the encoder. B3 OPEN opens the selection; B1 BACK cancels; B2 HERE opens contextual jobs. Pad 10 gives direct access to Voice MIDI on the selected instrument track. No synth or track is switched automatically.

Existing Shift+Stop panic and Seq+Stop operations remain. Other controls interrupt the pending hold; voice recording/analysis, loading, confirmations and modal sheets take priority. Menu-selection pad releases are consumed so they cannot trigger a destination-page note action. Basic mode retains its feature filtering. The encoder-hold menu remains available.

Inspired by the documented DFOS Stop-hold shortcut overview, independently implemented with Melodee's own code and graphics. No DFOS source or assets are copied. The pad assignments follow Melodee, not DFOS; no new blind Stop+pad shortcuts or editable mappings are added.

Includes updated illustrated German PDF/HTML and English guide. The Verbal 0.2.2 startup crash correction is retained. Plugin IDs, 31 parameter positions, project formats, core/base/SDK pins and firmware support remain unchanged: **1.3.0.12, 1.4.0.7 and 1.4.0.8**. Firmware 1.4 is not required for this feature.

Power down, back up your card, and copy this complete SD package to its root, replacing the previous package files and keeping your projects. No SSH, root commands or firmware flash. Manual SD package; not signed for the original automatic updater. Automated checks do not replace a physical MPC Sample test.

[Quick-menu controls and pad map](https://github.com/MartialsArt82/melodee-sample/blob/verbal-integration/docs/STOP-MENU.md) · [Full guide](https://github.com/MartialsArt82/melodee-sample/blob/verbal-integration/docs/VERBAL-USER-GUIDE.md)

[Support development on Ko-fi](https://ko-fi.com/paulweigl/tip)
