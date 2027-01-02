# The analog synth

ALGORITHM, **ANALOG SYNTH** (first in the list). A thick single voice in the manner of the three-oscillator synths of about 1970. It is not a Carnatic instrument, so it never joins a concert by itself (docs/PLAYERS.md). Chosen, it plays the raga's own swaras, gamakas and phrases, like every other lead.

## How the sound is made

1. **Three oscillators, none locked to another.** Two saws, 8 to 11 cents apart, beat slowly against each other. A square an octave below them gives the weight. In FAT LEAD, BRASS and WHISTLE the saws sing an octave above the raga's line and the square holds the line itself; in DEEP BASS and GROWL the saws hold the line. One saw lies as far above the swara as the other lies below, so the raga stays in tune.
2. **A mixer that is driven.** The sum is a little too loud for the next stage, which rounds it.
3. **The ladder.** A low-pass filter of four stages, 24 dB an octave, with the last fed back to the first (the emphasis). The stages are not quite even, which adds a little of the second partial. The signal enters below their knee: driven flat out, a ladder sounds like an organ. It is held short of whistling by itself, since that note would not belong to the raga.
4. **The contour.** Each stroke opens the filter, quickly in the lead and the bass, slowly in the brass, and it closes again.

## How it is played

A soloist on such a synth strikes each note and lets the pitch glide into it. So each swara opens the filter anew while the pitch, gamaka and all, runs on unbroken. In the alapana only the longer swaras do (0.32 s or more), and in quick runs every second one. The first version slid nearly everything, and in 50 seconds of a kriti it was struck 4 times. Now it is about 78.

| Knob in FX | What it does |
| --- | --- |
| CUTOFF | how bright |
| EMPHASIS | the vowel-like peak |
| CONTOUR | how far each stroke opens the filter |
| FAT | the octave below, the distance between the saws, the drive |

The five sounds (ALGORITHM in FX): FAT LEAD, DEEP BASS (an octave lower), BRASS, WHISTLE, GROWL.

## Measured

Within a cent of the swara in every sound (the middle of its two saws). As loud as the fusion keyboard, to 1.5 dB. What digital saws fold back is more than 50 dB under the note with the filter wide open. No position of the four knobs runs away.

## What was learned from, and what is ours

Read for the design: FMini-1, github.com/ruppert/fmini-1. Its published sound demos were measured, note by note (seven bands, at 0 to 350 ms after each stroke), and FAT LEAD, DEEP BASS and BRASS were brought near them. **No code, table, patch, picture or recording was taken from it.** The code here was written for this firmware from the general design of such instruments. The picture on the stage has the walnut case, the raised black panel, the rows of knobs, the coloured switches and the two wheels of the period, and no maker's name. This firmware is not affiliated with any maker of synthesizers.
