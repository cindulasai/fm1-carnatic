# The players: who sits with the lead, and how loud

Press **FX** and turn SELECT one step left from the lead: **PLAYERS**. Knob 1 is the tanpura (ottu), 2 the mridangam (tavil), 3 the side drums (ghatam, kanjira or morsing) and 4 the lead. Reverb is with the rest of the room, on **HALL**, ALGORITHM.

**PRESETS** sets them all together, the reverb and the backing violin too. The line under the name says who plays, and the stage shows it. Turn a knob and it becomes **YOUR MIX**; try the presets freely, YOUR MIX stays at the end of the list until you make another or switch off. Choose another instrument and the same preset is worked out again for it.

| Preset | Who plays | For |
|---|---|---|
| Full concert | All | The usual levels |
| Chamber (house concert, studio) | Mridangam | A small room: drier, the drums further back |
| Voice + violin, Strings alone, Water alone, No drums, Open space | No drums | Hearing the raga by itself, in a larger hall |
| Veena kutcheri, With ghatam | Mridangam and ghatam | The ghatam a little forward |
| With kanjira, Bhajan (harmonium) | Mridangam and kanjira | A lighter, quicker feel |
| Laya feast (Groove) | All, the drums in front | Following the tala and the solos |
| Sing along, Play along | Tanpura in front, the lead only hinting | Your own practice |
| With morsing | Mridangam, ghatam and morsing | |

The nadaswaram has its own: Periya melam, One tavil, Temple dawn (ottu alone, a long echo), Two tavils, Tavil + talam, Procession (open air: dry, loud drums), Play along and Temple hall.

## How the levels were planned

The same knob positions do not suit every lead: at the usual levels the veena is 11 dB above the drums, the chitravina 7 dB (a kriti, measured). So a preset names a distance, and the levels are worked out for each instrument:

| The lead above the drums | Singers, winds, bows, keys | Plucked strings | Jalatharangam | Fusion | Nadaswaram |
|---|---|---|---|---|---|
| Mridangam (one tavil) | 11 dB | 13 | 14 | 10 | 9 |
| With ghatam (two tavils) | 10 | 12 | 13 | 9 | 7 |
| With kanjira (tavil + talam) | 9 | 11 | 12 | 8 | 8 |
| Drums in front (procession) | 4 | 6 | 7 | 3 | 4 |
| With morsing (temple hall) | 10 | 12 | 13 | 9 | 8 |

Plucked notes and bowls die away under the drums, so they are given more room. A test measures every preset by its sound and keeps it within 1.8 dB of this table.

Who plays follows practice: the violin and mridangam with a singer; [mridangam and ghatam, or kanjira or morsing, with a solo veena](https://www.jayanthikumaresh.com/?p=905); [two nagasvarams, two tavils, talam and a drone in the periya melam](https://oldaawmjournal.iftawm.org/articles/2015a/Tallotte_AAWM_Vol_4_1.pdf). No source gives a balance in decibels: the distances, the reverbs and the presets' names are choices, to be judged by ear.

## Players who change in a concert

Hold FX to choose: NEW PLAYERS (another lead for each raga, the usual), MANY PLAYERS (also within a long raga) or ONE PLAYER. It works in CONCERT and CONCERT RTP, with or without the ragamalika. AUTO and the single stages keep the instrument on ALGORITHM.

- **Who opens.** Your own instrument, always. It also returns for the closing mangalam and when the music stops, and it is the one SAVE keeps. Turning ALGORITHM during a concert makes that instrument yours, until the next change.
- **When.** Between two pieces a player changes in the breath before the music. Within a raga a player changes only where a phrase begins, at a new part (alapana, its middle, its end, tanam, pallavi or kriti, niraval, swaras), and only after at least 45 seconds.
- **Who comes.** Each lead has a mark from 0 to 3 for eight parts of a concert (`firmware/src/dsp/band.h`). Kalam 90 and faster favours flute and mandolin; 60 and slower favours veena, chitravina and nadaswaram. A low Sa favours the male voice, a high Sa the female voice. Players not heard yet come first, and nobody follows themselves. The rest is chance.
- **Who never comes by themselves.** Keyboard, harmonium, fusion, analog synth, slide and electric guitar, and the children's voices. Choose them on ALGORITHM. Jalatharangam skips ragas with much gamaka, since a bowl cannot slide between notes. Nadaswaram joins within a raga only during the alapana, since it brings its own drums.
- **Their clothes.** With a new raga and a new player the whole stage changes its silks. When the player changes within a raga, only the new lead wears another colour. Your own player opens and closes in the usual dress.
- **Songs.** A recorded concert plays back with the same players at the same places.

The marks are the author's judgment of what suits each instrument, not taken from a source. A musician should review them.
