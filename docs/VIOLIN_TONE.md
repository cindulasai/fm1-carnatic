# Violin · Bow and body

Select **VIOLIN** with ALGORITHM on the main page. Start an alapana, open **FX** and turn **PRESETS** one step right for **Concert**. Try a held note, then a few short strokes. FX takes you back to the main page. SAVE remembers the violin separately and loads older flute and singer settings.

| Sound | Listen for |
|---|---|
| Classic | The starting sound: built from measured slices of a real solo violin. |
| Concert | More presence in the middle of a note and a swell as the bow settles. |
| Mellow | A softer start and less edge on held notes. |
| Brisk | A quicker bite and more texture on short strokes. |
| Deep | A darker, larger body. |
| Duet | Two violins a hair apart. |
| Old violin | The modelled bowed string that was the starting sound before. |

CLASSIC uses one-cycle slices of the solo violin in [VSCO 2 Community Edition](https://github.com/sgossner/VSCO-2-CE) (Versilian Studios, CC0), at nine pitches, with the bow's noise added. The other sounds are the modelled bowed string. The viola uses the same slices with its body a fifth lower.

| Knob | What to try |
|---|---|
| 1 · Bow | Turn it down for a gentle entry or up for clearer attacks. Play a new stroke to hear it. |
| 2 · Bright | Raise the upper harmonics, or back them off if a high note sounds sharp. |
| 3 · Rosin | Change the fine roughness of the bow hair. At 100 it is a texture, not a hiss. |
| 4 · Body | Bring out the resonance of the instrument on a sustained note. |

Knobs run from 0 to 100. Each character's own settings are at 50. Changing character keeps the knob positions. With flute or vocal leading, press FX and turn SELECT right to edit its backing violin. PRESETS chooses any of the same seven sounds. ALGORITHM controls the violin level, including mute at zero. Turn SELECT left to return to the lead. Each backing violin has its own saved settings, separate from the solo violin.

## Design

In Carnatic violin playing, the fourth and fifth harmonics measured near −5 and −3 dB relative to the strongest harmonic, and the noise between harmonics −51.8 dB. These guided the direction; no player is imitated. The new characters are synthesized interpretations.

In the modelled sounds the bowed string keeps its friction, pitch tracking and gamakas. A resonator around 1.35 kHz colours the sound leaving the bridge. A low-pass blend softens the top end. The stroke has a short attack and a slower swell whose timing varies with bow placement. Edits ease in over about 12 ms. No periodic vibrato is added.

## Listening build of the modelled string

These figures are for the bowed string (Classic below is today's Old violin).

Six held notes from 196 to 440 Hz gave the following averages. Harmonics 4 and 5 are measured relative to the fundamental. Noise is measured between partials relative to the strongest harmonic. The bow test flags notes where the second harmonic exceeds the fundamental by more than 8 dB. The existing limit is one flag per 480 strokes.

| Character | H4/H5 | Noise | Bow flags |
|---|---:|---:|---:|
| Classic | −9.98 dB | −54.63 dB | 0 |
| Concert | −5.93 dB | −51.73 dB | 1 |
| Mellow | −8.29 dB | −53.65 dB | 1 |
| Brisk | −5.47 dB | −51.15 dB | 1 |

At 160 MHz, the 120-second Kalyani Swaram emulator runs peaked at 75.69% of the block budget for Concert and 79.86% for Brisk with all four controls at 100, Misra Chapu and kalam 120. Neither run had late blocks or events. Brisk leaves little margin below 80%. Of the held frames detected in the mix, 98.1% and 99.1% respectively were in Kalyani.

The emulator recordings used package SHA-256 `5dd433ec398348b371cc6726528562a3abc707ba4e0d1ed8dff8ca5f6cfe8fa6`. These measurements do not establish how close the violin sounds to a player in concert. Listen to the same phrase with each character before choosing a favourite.
