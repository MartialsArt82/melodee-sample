# Verbal for Melodee — Voice2MIDI startup crash fix

Development fork of **Melodee 0.11.0 by Kerem Kiliç (Ellic Studio)**, with Verbal Instrument **0.2.2** by Paul Weigl. Complete package **v0.11.0-verbal.3**.

Fixes the reported SIGSEGV when Voice2MIDI loads/starts its synth. Verbal Instrument declares zero audio inputs, but its shared adapter still read a second input pointer. Melodee legally supplies a one-slot dummy input table, so the read went out of bounds. The instrument now never inspects audio input pointers; the two-input effect retains its normal audio path.

A guarded-page regression test reproduces the old crash (exit 139) and passes after the correction, including a nullptr input table. It is included in both plugin and integrated host test workflows. Earlier nullptr-only tests could not expose this memory-layout-dependent error.

**Firmware 1.4 is not required for this fix.** Supported base firmware remains 1.3.0.12, 1.4.0.7 and 1.4.0.8. No firmware flash, SSH or root commands are involved.

All v0.11.0-verbal.2 usability features remain: direct Voice2MIDI track creation, native Melodee controls, live Voice/Synth mixer, Voice MIDI first in HERE, eight-octave keyboard, offline cleanup/quantization and undoable automatic Grid insertion. IDs, 31 parameter slots, project states and core/base/SDK pins are unchanged. The illustrated German PDF/HTML and English guide are included.

For a complete update, power down, back up the card and replace the old autorun and bundled instrument folders with this SD package. For an existing v0.11.0-verbal.2 installation, replacing only the Verbal Instrument folder with [Verbal Sample 0.2.2](https://github.com/MartialsArt82/verbal-sample/releases/tag/v0.2.2) also applies the adapter fix; About will still show the older host version in that case.

Manual SD package, not signed for the original automatic updater. Automated native/ARM64 verification does not replace checking the correction on the user's physical unit. Keep your previous working card backup.

[Guide](https://github.com/MartialsArt82/melodee-sample/blob/verbal-integration/docs/VERBAL-USER-GUIDE.md)

[Support development on Ko-fi](https://ko-fi.com/paulweigl/tip)
