# Singing practice on FM-1

Press **ENV** to start a tanpura. Match **PITCH** to your comfortable Sa, sing a long Sa, then use **FINE** if you need to meet a teacher or a second instrument. **SPEED** changes the spacing of the plucks without moving Sa. **LEVEL** sets loudness. It stays that way, after a power-off too.

Press **LFO** for talam by itself or over the drone. Each button toggles its own layer. With both running, **SCL** swaps the controls without restarting either layer. **PLAY** pauses or resumes. **HOME** goes to the stage; a concert waiting there goes on. Entering practice makes the concert wait, and stops any held notes. Saved settings return silently at power-on.

## The drone

Turn **PRESETS** on the first page to move through three synthesized sounds.

| Sound | What to listen for |
|---|---|
| Tanpura | A string attack, a changing buzz and overlapping tails. The hand follows the pluck clock. |
| Shruti box | A continuous reed reference. Knob 3 controls the bellows swell. Set PUMP to zero for steady pressure. |
| Analog tanpura | A smoother oscillator tone with very regular attacks. Try it for long exercises. |

**ALGORITHM** changes the first string. AUTO follows the concert raga's Pa or Ma rule. Choose Pa (3/4), Ma (2/3), Ni 2 (8/9), Ni 3 (15/16) or OFF explicitly as appropriate for your repertoire. These are starting ratios relative to middle Sa. Check the interval with your teacher. The remaining strings are Sa, Sa and lower Sa. To remove the slight beating between the middle strings set both to zero cents and, for the box, BEATS to zero.

**FX** opens the sound controls. Press it again to return from any detail page, and once more for the page you were on. **SELECT** walks through the available pages. The tanpura, the shruti box and the talam each open at the page you left, until power-off.

| Page | Knobs from left to right |
|---|---|
| Tanpura / analog | G2–E4, ±50 cents, 30–180 counts per minute, level |
| String tone | Jawari, pluck position, brightness, decay. PRESETS selects Classic, Deep, Bright, Warm, Soft or Rich. This page is shared with the concert tanpura. |
| String levels / cents | First, Sa 1, Sa 2 and lower Sa, each with level 0–100 and tuning ±50 cents |
| Plucking | SOUTH (2+1+1+2 counts), LONG (1+1+1+3) or EVEN (1+1+1+1), touch, string noise, variation. Analog uses a smoother envelope instead of string noise. |
| Resonance | Body, warmth, stereo width and room send |
| Concert | Turn LINK on, or in the concert choose **MY ENV** as the tanpura's sound in **FX** (one step left of CLASSIC): the raga's tanpura then takes your string tuning, balance, articulation, timing and body settings. It keeps its own sound type, and the concert keeps its own mix, hall and the nadaswaram's ottu. Off to begin with. Apart from the link, turning **PITCH** here sets the raga's sruti and **LEVEL** its tanpura level. |
| Bellows | Pressure, reed brightness, pressure variation and extra beating. The box also has the four level and tuning controls and resonance page. |

## Talam

Set **BPM**, **TALA**, **NADAI** and **LEVEL** on the first page. Turning TALA also sets the raga's tala, for the seven the concert plays (the first seven below); **ALGORITHM** on the main page still changes the raga's tala alone. **BPM** likewise sets the raga's kalam, as far as the kalam goes (40 to 120). Start with Adi and one pulse per beat. The bright marker follows the beat, gold marks the groups, and the display indicates clap, finger count or wave. The first seven options use the existing concert patterns, including Misra Chapu counted 3+2+2 and Khanda Chapu 2+3. BPM counts these individual units.

The next seven are Dhruva, Matya, Rupaka, Jhampa, Triputa, Ata and Eka. **ALGORITHM** sets the laghu length to 3, 4, 5, 7 or 9. This gives the 35 Suladi combinations. **NADAI** offers 1 or 2 for slow counting and 3, 4, 5, 7 or 9 for subdivision work. Changing the pattern, jati or subdivision restarts the cycle. Changing tempo preserves position. **FX** sets wood, bell or visual-only mute, accent strength, subdivision loudness and click tone.

## Research and design decisions

* The [Miraj Plus manual](https://www.manualslib.com/manual/3670829/Radel-Miraj-Plus.html) describes a six-count southern pattern with space after Pa. The exact gap allocation above is our interpretation. Compare [Raagini's controls](https://www.raaginidigital.com/pdf/Raagini-Digital-Instruction-Manual-Printer-Friendly.pdf) and the [Dhruva Nano Zx manual](https://www.radel.in/wp-content/uploads/2024/10/Dhruva-Nano-Zx-New-2024.pdf). We put tuning and tempo ahead of timbre because they need to be reachable during practice. This is a design judgment, pending user trials.
* [IIT Kanpur's acoustic study](https://home.iitk.ac.in/~ag/papers/tanpura.pdf) explains how the thread, bridge and displacement affect grazing contact. [DAFx research](https://dafx16.vut.cz/dafxpapers/25-DAFx-16_paper_08-PN.pdf) explores numerical contact modelling. FM-1 approximates it with a shortening fractional delay, a loss filter and changes in the force above a threshold. A bounded residual from the last excitation helps plucks overlap. Two broad body resonances at 182 and 735 Hz are listening choices.
* [IIT Bombay's recording analysis](https://www.cse.iitb.ac.in/~hvs/ToolsOfTechnology.html) found strong upper partials and a weak bass fundamental in one instrument. A bank of phase-related harmonics shifts emphasis from the sixth and seventh toward the fourth and fifth as each note fades. The delay lines also produce higher partials. The balance will differ from one acoustic instrument to another.
* An [early electronic tambura circuit discussion](https://www.matrixsynth.com/2007/11/raj-musicals-saarang.html) describes capacitor-controlled amplitude changes. The analog-style voice uses oscillators and separate exponential charge and discharge envelopes. The box uses continuous phase, adjustable paired reeds and slow pressure modulation. All three are original DSP, without recorded loops or proprietary device data.
* The [Talometer ZX manual](https://www.radel.in/wp-content/uploads/2015/12/Talometer-ZX.pdf) informed the separate tempo, grouping, subdivision and mute controls. The [Kerala music textbook](https://samagra.kite.kerala.gov.in/files/samagra-resource/uploads/tbookscmq/Class_XI/Music/Music.pdf#page=46) describes the laghu variations. Audio and drawing share the same cycle description.

For a listening check, hold the same Sa across the three voices, then compare slow and fast plucks and listen through the end of the bass note. Check again on a small speaker. Emulator measurements establish timing and frequency. Matching a particular acoustic instrument or commercial unit needs a level-matched reference recording and musician review.
