# Vocal

Four synthetic singers in two leads. ALGORITHM has **VOCAL MALE** (a man or a boy) and **VOCAL FEMALE** (a woman or a girl). Press FX and turn **ALGORITHM** on the lead to choose between the two; each lead remembers its last choice until the power goes off. PRESETS changes the character of the present singer. K1 to K4 control diction, breath, warmth and opening. SELECT moves to the backing violin, where ALGORITHM sets its volume. Each singer keeps their own tone settings.

It was first called Swara Voice. This version replaces that one's sound; old saves open with the same singer. No recording is in the firmware or in this repository, and it copies no named singer.

## What it sings

* Alapana is mostly aa, one breath to a phrase: see below. The [Music Academy journal on Ragam Tanam Pallavi](https://musicacademymadras.in/catalogue/files/journals/Vol.68_1997.pdf#page=164) describes a wider range of syllables.
* Tanam uses ta, nam, tom, nom, na and aa in short and long notes: see [TANAM.md](TANAM.md).
* Kriti and pallavi lines without words use an open vowel. The aa is carried from note to note, and a breath is taken at the end of a held note where the line ends or after about 4 seconds; after 8 seconds without one, a quicker breath comes from a shorter note. In 48 one-minute runs a breath came every 6 seconds on average and the longest stretch was 17 seconds (it was 57 before). These times are design choices. Swaram names each note including the opening theme and its returns. The generated pieces have no attached sahitya. This approximation does not teach the lyrics or prosody of a particular kriti. See [Schachter on the roles of niraval, tanam and kalpana-svara](https://www.mtosmt.org/issues/mto.15.21.4/mto.15.21.4.schachter.html).
* Kalpanaswara, melodic korvai, keys and guided note exercises name the actual swara. During metered concert passages a larger right hand below the drummer shows the selected tala, including finger counts and outward turns. See [Darbar’s hand guide](https://darbar.org/carnatic-rhythms-101-how-to-slap-your-thigh-like-a-pro/). Swara Ear and Raga Quiz use an open vowel to avoid giving away the answer.

The woman, boy and girl sing one octave above the man at the same shruti.

## The alapana

The first try sounded like an instrument, and it was phrased like one: the flute's gaps between notes, then a bare aa begun again. Vocal concerts were measured beside it: R. Vedavalli's Kharaharapriya and two from Music@NCBS, nine passages of 50 seconds.

| | First try | Now | Singers |
| --- | --- | --- | --- |
| Breaks and syllables in a second of singing | 1.16 | 0.31 to 0.38 | 0.17 to 0.53 |
| Of those, the voice still hums through | 0 % | 44 to 69 % | 50 to 100 % |

The concerts have a violin and a drone behind the voice, so some of the singers' syllables were missed. Our figures are the voice alone, 55 seconds each: the first try in one raga, the present man and woman in three.

* **One breath.** Notes inside a phrase are held to the next one. Quick notes are marked by the throat, not cut.
* **Ta, da, ri and na.** They may open a phrase, mark a repeated swara or lean on a longer note, and are kept at least 0.9 seconds apart except where a phrase opens or a swara repeats. [Ramkumar](https://madhaviramkumar.blogspot.com/2015) says too many close together or too few far apart both hurt, and prefers these to tha and dha; [Rajagopalan](https://features-kalaparva.blogspot.com/2010/12/magic-of-da-ri-na.html) says they emphasise certain phrases. [Kamakshi and Mounika](https://naadnartan.in/wp-content/uploads/2025/02/T-S-Kamakshi-Mounika.pdf) also give aa the first place.
* **The mouth moves.** It opens as a note grows and as the pitch climbs. Ri opens into aa.
* **The end of a phrase** fades, sinks slightly, and in about two of five closes to a hum, as in nam. Then a breath is heard before the next phrase.

How often each syllable falls, the hum, the breath and the mouth's movement are design choices, not measurements.

## The voice: what was measured

Published lessons by two teachers, a woman and a man, singing swaras on known notes. Up to 60 examples of each swara were lined up on the moment its vowel opens, and 26 bands were read every 5 ms from 160 ms before it to 360 ms after.

| What | Teachers | Before | Now |
| --- | --- | --- | --- |
| Distance from the teacher, lessons not used in the fitting: man, woman | 2.9 dB (one half of the lessons against the other) | 5.7, 6.5 | 4.6, 5.1 |
| Voice above the hiss, 2 to 4 kHz: man, woman | 14 to 15, 16 to 18 dB | 5, 8 | about 19, 20 |
| Grain, the bright part's loudness shaking 20 to 110 times a second: man, woman | 4 to 7, 8 to 9 % | 18, 12 | 4, 6 |
| Swell, 3 to 10 times a second: man, woman | 5 to 7, 13 to 14 % | 7, 5 | 8, 10 |
| The mouth begins to close before the next vowel opens | about 200 ms (man), 130 ms (woman) | about 60 | about 150 at half a second a swara |
| Pitch on held notes, 3 to 9 Hz | 8 to 9 cents | 3 | 5 |

"Before" for the distance is the voice after its hiss was lowered and before the fitting. The pitch moves less than a singer's on purpose: a held Sa stays within 20 cents.

## The voice: how it is made

- **Source:** the Liljencrants-Fant model of the air through the vocal folds. Loud notes are more pressed and brighter, soft ones breathier. The push behind them swells slowly; anything faster than lungs move is heard as grain.
- **Throat:** a chest resonance and five formants, each never quite still. MAN is fitted to the man and WOMAN to the woman. BOY and GIRL are the woman's throat made 7 % and 14 % shorter, a design choice: no child was measured. A hum, a closed lip and an open aa are one tract moving.
- **Fitting:** a search on a computer sang the scale thousands of times and moved one number at a time towards half of the lessons; the other half judged it. The firmware holds only the numbers. Values no mouth could make (a puff before the lips open, a resonance narrow enough to ring) were set by hand.
- **Syllables:** the mouth closes for the next swara while this one still sounds, so its consonant leads the beat and the vowel opens near it, where [the beat of a sung syllable is heard](https://arxiv.org/pdf/2106.10045.pdf). The bright part opens about 20 ms after the dark. Man and woman have their own consonants. All are shortened for quick swaras.
- **Pitch:** the raga engine's. A phrase rises into its first note from just under it, and voiced consonants dip slightly. There is no Western vibrato. In an alapana the wander is half as large again.

## Limits

Two teachers' voices are a small sample, recorded as MP3. The amounts of breath, scoop and wander are choices. No Carnatic singer has judged the result. It sings swaras and syllables, not words.

`tools/gen_singer.py` makes `singer_data.h`. Only averages were taken from the lessons: no recording is in the firmware, and the singers imitate no one.
