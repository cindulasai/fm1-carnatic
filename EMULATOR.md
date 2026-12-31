# Trying FM1 Carnatic in the emulator

The `.fwsc` runs in Joakim Eriksson's [fm1-emu](https://github.com/joakimeriksson/fm1-emu) (`fm1-live`), with nothing installed on an FM-1:

```sh
./tools/play_carnatic.sh
```

This runs `build/fm1-carnatic-2.0.0.fwsc` at 160 MHz with MIDI off. Put `fm1-live` on your PATH, or set `FM1_EMULATOR` to it.

1. Turn MASTER up.
2. Press Play. The tanpura starts, and after about 3 s the music begins.
3. Choose a raga with Presets, a tala with Algorithm, and a stage with Select.
4. Play a few keys, then let go. The lead answers with your phrase developed.

All the controls are listed in the [README](README.md#controls).

A run in the emulator does not show timing or sound on a physical FM-1. The firmware has been installed and played on one (see the [README](README.md)).
