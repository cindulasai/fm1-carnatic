# FM1 Carnatic

Free, open-source hobby project. No affiliation. Made with ❤️ for the love of music.

**A Carnatic concert in a box for the M-VAVE FM-1.**

### ▶ [Play FM1 Carnatic in your browser](https://cindulasai.github.io/fm1-carnatic/)

Click **Start** in the emulator, then **GLO** on the panel for a whole concert, or **PLAY** for one raga. Nothing to install.

[Play in your browser](https://cindulasai.github.io/fm1-carnatic/) · [Download firmware](https://cindulasai.github.io/fm1-carnatic/fm1-carnatic-2.0.0.fwsc) · [Beginner's guide](docs/GUIDE.md) · [Ragas](#the-154-ragas)

[![FM1 Carnatic in the browser emulator: a concert in raga Todi, with veena, mridangam, ghatam and tanpura on stage](docs/img/concert.png)](https://cindulasai.github.io/fm1-carnatic/)

Press Play and the musicians take the stage: the tanpura first, then alapana, tanam, a kriti, kalpanaswaram and the drummers' own turn, closing on Sa. Play a few keys and the lead takes up your phrase and develops it. Turn a knob and you have another raga, another tala, another voice.

Use it to listen to a concert, to learn what a raga sounds like, to practise with a tanpura and talam, or just to have good company for an evening.

**154 ragas · 42 varnams · 18 lead voices · 7 talas.** Every sound is made by the synth itself: no recordings are inside.

**On your FM-1:** installed and played on one real FM-1 (newer flash chip `B36014`), from the official V15 and from FM1 Dark, and back again. Timing and battery life have not been measured on the device. Installing any custom firmware is at your own risk, without warranty ([LICENSE](LICENSE), sections 15 and 16). [How to install it and go back](docs/INSTALL.md).

## Try these first

In the browser, click the panel or use your computer keyboard. Drag a knob to turn it.

| To hear or see | On the panel | Computer key |
| --- | --- | --- |
| **A whole concert**, from varnam to mangalam | **GLO** | `6` |
| **One raga**, from alapana to the drums | **PLAY** | `Space` |
| **Another raga** | turn **PRESETS** | drag |
| **Another instrument or singer** | turn **ALGORITHM** | drag |
| **A concert for your mood or the hour** | hold **GLO** | hold `6` |
| **A ragam-tanam-pallavi** | **EDIT** | `5` |
| **Your own phrase, turned into music** | a few white keys, then pause | `A` `S` `D` `F` … |
| **The raga's signature phrases** | black keys | `W` `E` `T` `Y` … |
| **What this raga is**: its scale, feeling and songs | **SEL** (SCL), twice | `2` `2` |
| **Lessons**, from sarali varisai onwards | **SEQ** | `0` |
| **A tanpura to sing with** | **ENV** | `3` |
| **Back to the stage** | **HOME** | `7` |

## A look inside

<table>
<tr>
<td width="50%"><img src="docs/img/raga.png" alt="Raga Todi: its melakarta, arohana, avarohana and tala"><br><b>The raga</b>: scale, tala and what is playing</td>
<td width="50%"><img src="docs/img/guide.png" alt="Raga guide: what to imagine, time and feeling, a concert song and its composer"><br><b>Its guide</b>: feeling, hour and songs</td>
</tr>
<tr>
<td><img src="docs/img/practice.png" alt="Practice studio: first lessons such as sarali, janta, alankara and gamaka"><br><b>Practice studio</b>: lessons step by step</td>
<td><img src="docs/img/tanpura.png" alt="Tanpura page with pitch, fine tune, speed and level"><br><b>Tanpura and shruti box</b></td>
</tr>
<tr>
<td><img src="docs/img/sound.png" alt="Sound page for the veena: jivari, pluck, ring and side"><br><b>Shape each instrument's sound</b></td>
<td valign="middle"><b>Go further</b><br><br>
<a href="docs/CONCERT.md">Concerts</a> · <a href="docs/FEELING.md">Ragas by feeling and hour</a><br>
<a href="docs/SCHOOL.md">First lessons</a> · <a href="docs/STUDIO.md">Practice studio</a><br>
<a href="docs/RAGA_LISTENING.md">Listening exercises</a> · <a href="docs/DRONE_PRACTICE.md">Tanpura and talam</a><br>
<a href="docs/PLAYERS.md">Who plays</a> · <a href="docs/RECITAL.md">Instruments</a> · <a href="docs/VOCAL.md">Singers</a></td>
</tr>
</table>

## The musicians

- **Leads:** veena, violin, flute, acoustic guitar, nadaswaram with its temple ensemble, electric mandolin, chitravina, saxophone, keyboard, viola, slide guitar, jalatharangam, harmonium, fusion synth, [analog synth](docs/SYNTH.md), electric violin, and two singers, [female and male](docs/VOCAL.md).
- **Percussion:** mridangam, ghatam, kanjira or morsing; the tavil with the nadaswaram.
- **With them:** the tanpura, and an accompanying violin that echoes a flautist or singer and takes turns with them.

They play as their families do: the flute breathes, the violin bows, the guitar picks quick swaras in pairs, the singers sing akaram in the alapana and sa ri ga ma in kalpanaswaram.

## Controls

<details>
<summary><b>Every button and knob</b></summary>

**Practice on FM-1** — Press **ENV** for tanpura and turn PRESETS for shruti box or analog-style tanpura. Press **LFO** for talam. Use both together and press SCL to switch controls. Tala Master (all 35 Suladi talam and jati pairs) is in SEQ, under Rhythm. SAVE keeps the settings. [Singing practice, controls and research](docs/DRONE_PRACTICE.md)

| Control | What it sets |
|---|---|
| **Play** | Starts Auto (or the part Select chose), pauses it, and goes on from the same beat, on whatever page you are: the page stays. It pauses a concert, a lesson and the drone too; in a quiz it checks your answer. Hold it for a second to end the music: Auto and the concerts close with a short *mangalam* in raga Madhyamavati, then stop by themselves; Play during the mangalam stops at once. The tanpura plays alone for about 3 s, then the music begins (with the nadaswaram, the ottu sounds and the tavil plays its opening). Every start is new music |
| **GLO** | [Concert](docs/CONCERT.md): an opening (mostly a varnam), contrasting pieces, your raga as the long main piece, two light ones and the mangalam. It starts from anywhere. Press again for the mangalam, once more to stop at once. Hold it to choose [a feeling or a time of day](docs/FEELING.md). |
| **EDIT** | Concert RTP: the same, with a ragam-tanam-pallavi as the main piece. Pressed during a Concert it changes the main piece without starting again. It has ragamalika swaras; held: off, or on again |
| **Presets** | Browse in either direction. One step left from 01 reaches 154. |
| **Knob 4** | Tala: Adi (8), Rupaka (6), Misra Chapu (7), Khanda Chapu (5), Misra Jhampa (10), Khanda Triputa (9), Adi 2-kalai (16) |
| **Select** | Stage: Auto (the whole concert arc), Alapana, Tanam, Kriti, Swaram (kalpanaswaram, then the tani and its mohara) or Pallavi (a one-cycle line with its arudi, niraval, trikalam, swaras, the tani) |
| **Knob 1** | Kalam: tempo in aksharas per minute, 40 to 120 |
| **Knob 2** | Gamaka depth, 0 to 100 % |
| **ALGORITHM** | Lead voice, in alphabetical order: [analog synth](docs/SYNTH.md), chitravina, electric violin, flute, [fusion](docs/RECITAL.md), acoustic guitar, harmonium, jalatharangam, keyboard, mandolin, nadaswaram (with its temple ensemble), saxophone, slide guitar, veena, viola, violin, VOCAL FEMALE and VOCAL MALE ([how they sing tanam](docs/TANAM.md)). Every screen shows its place in that list (1 to 18) before the name, for example 4 FLUTE, so a favourite is easy to find again; SAVE keeps it. In FX, ALGORITHM selects Man or Boy for VOCAL MALE, Woman or Girl for VOCAL FEMALE |
| **Knob 3** | Sruti: Sa on any note from C to B (C3 to B3), shown with its kattai: C 1, C# 1.5, D 2 … B 7 |
| **SCL** (SEL) | Two pages to read: the raga's scale, then its [guide](docs/LISTENING.md). The knobs change nothing there except PRESETS, which turns to another raga. Hold SCL and turn SELECT to set **Memory**, how long the line you play is kept: OFF (the lead only answers it), 1 KRITI, 3 KRITIS, or KEEP (until you stop; the start). SAVE keeps the setting. Hold SCL and turn PRESETS to jump through the ragas by letter. The guide has the raga's [time and feeling](docs/FEELING.md) (and says when they are by likeness, no source found), songs with their composers, six phrases (each on a black key) and resting notes; SELECT turns its pages. Once more returns. |
| **FX** | Open TONE where you left it, even after a power-off; a lead newly chosen with Knob 4 opens on its own sound. All the sound settings are here. Hold FX to choose who leads in the concerts: [new players](docs/PLAYERS.md#players-who-change-in-a-concert) at each raga (the start), many within one, or one throughout. The top line shows the stage's own knobs: kalam, gamaka, sruti and lead. PLAY starts and pauses the music and FX stays open. Press FX again to return to the concert. |
| **SELECT** in FX | Cycle through the lead, backing violin where present, tanpura where present, Hall, Effects and Players. One step left from the lead is [Players](docs/PLAYERS.md): who plays and how loud, with eight presets planned for each instrument. |
| **PRESETS** in FX | Turn either way to choose the highlighted instrument’s sound. For the original six leads, one step left from the original selects its [Aisling sound](docs/LEAD_TONES.md#aisling-sounds). |
| **Knobs 1–4** in FX | Each numbered row shows its control and value. Start at 50. See flute and singer, [violin](docs/VIOLIN_TONE.md) and [other leads](docs/LEAD_TONES.md). |
| **ALGORITHM** in FX | On a vocal lead, select the singer: Man or Boy, Woman or Girl. Select the backing violin to change its level. With the flute or a vocal lead, adjust the backing violin from mute at 0 to double its original gain at 100. 50 restores the original balance. SAVE keeps a separate violin sound and level for each lead. |
| **SEQ** | HELP & SECRETS, one SELECT step left of the first lesson: touch any button, knob or key and it says in simple words what it does. All practice: the [practice studio](docs/STUDIO.md), in five groups, starting with the [first lessons](docs/SCHOOL.md) (Sarali, Janta and Dhatu): Foundations, Ear, Rhythm, Repertoire and More. SELECT moves through the lessons, OCT− / OCT+ jumps to the next group, PLAY starts, and a line under the list says what each lesson is. Every practice reopens where you left it, in the same raga, even after a power-off: nothing to save. After a power-on SEQ opens the one you were in. Scores and flowers are kept too; SAVE adds a bookmark. Under More, [**MY MUSIC**](docs/GUIDE.md#my-music) shows the ragas, players, feelings and lessons you spend most time with, and a raga to hear next; the counts never leave the synth. **RESET** clears one raga, all ragas, the lessons' scores and flowers, MY MUSIC, or everything, and **ABOUT** says what this is, whom it thanks, the disclaimer, and shows a QR code to the source. |
| **ENV** | The [tanpura and shruti box](docs/DRONE_PRACTICE.md), on and off |
| **LFO** | The talam, on and off, alone or with the drone |
| **REC** | Records what you play as a song, from the moment you press it: knobs, buttons, sounds and keys. REC again ends it, SAVE keeps it. With the music stopped or paused, REC starts it too |
| **ARP** | [My songs](docs/GUIDE.md#songs), as many as fit. SELECT chooses, PLAY plays, OCT− deletes; you can play along on top. ARP goes back |
| **Home** | The stage, from anywhere. Always this and nothing else: the music goes on, or stays paused, as it was. SEQ returns to the lesson you left |
| **Save** | After REC, keeps the song. Otherwise keeps the setup of the raga you are in, for that raga alone: tala, kalam, gamaka, instrument, sruti, the FX sound and the levels (tanpura, mridangam, lead, reverb), the keyboard octave, Memory and the notes you played. Turn PRESETS back to it and it all returns (a gold tick shows beside its number). A raga you have not saved plays with your usual settings. Power-on returns to the raga you were in last, saved or not. See [saving and resetting](docs/GUIDE.md#saving-and-resetting) |
| **Oct− / Oct+** | Move the keys a raga octave: mandra, madhya, tara |
| **White keys** | The raga's swaras in order, one a key, each with its gamaka; no key is outside the raga. The C key, the fifth white key, is madhya Sa. While Play is on, the lead steps aside for you |
| **Black keys** | The raga's own phrases, played for you and shown on screen: the first six are its signature phrases, the next two its arohana and avarohana. The last three do nothing |
| **Play a line, then pause** | Three swaras or more, or a black key, while Play is on. In **Kriti** and **Swaram** the piece starts again on your line: the lead sings it in tala, then its sangatis or kalpanaswaram, coming home to it. The kalpanaswaram rounds carry turns of your own line, three to six swaras at a time, among the raga's phrases. In **Auto** the lead answers now and keeps the line for the next kriti. In **Concert** it comes back later in the concert too. In the other stages the lead answers it, about 1.5 s after you let go. HOME or another raga lets your line go |

Changing the raga, tala or stage starts that music afresh. Kalam, gamaka, voice, sruti and the mix change while it plays, without restarting.

The [concert screen](docs/KUTCHERI.md) puts the raga title above the musicians. The swara appears over the lead, and the beat number appears over the drummer. The grouped markers below show the tala. Press SCL for the parent raga, arohana and avarohana, including vakra turns, and again for the guide.

</details>

## The 154 ragas

<details>
<summary><b>All 154, in the order PRESETS goes through them</b></summary>

In the order PRESETS goes through them; the number is the one on the screen. SCL held, PRESETS jumps by letter. New ragas are added this way. See [listening exercises](docs/RAGA_LISTENING.md) and [the practice guide and scale sources](docs/SCHOOL.md).

- **001–010** · Abheri, Abhogi, Ahiri, Amritavahini, Amritavarshini, Anandabhairavi, Andolika, Arabhi, Asaveri, Atana
- **011–021** · Bageshri, Bahudari, Balahamsa, Begada, Behag, Bhairavi, Bhoopalam, Bilahari, Bindumalini, Bowli, Brindavana Saranga
- **022–025** · Chakravakam, Chandrajyoti, Chandrakauns, Charukesi
- **026–033** · Darbar, Darbarikanada, Desh, Devagandhari, Devamanohari, Dhanyasi, Dharmavati, Dwijavanti
- **034–040** · Gamanashrama, Gambheeranattai, Garudadhwani, Gourimanohari, Gowla, Gowlipantu, Gundakriya
- **041–050** · Hamir Kalyani, Hamsabhramari, Hamsadhwani, Hamsanadam, Hamsanandi, Hamsanarayani, Harikambhoji, Hemavati, Hindolam, Huseni
- **051–053** · Jaganmohini, Janaranjani, Jayanthasri
- **054–073** · Kadanakuthuhalam, Kalyanavasantham, Kalyani, Kamalamanohari, Kambhoji, Kanada, Kannada, Kannadagowla, Kapi, Karnaranjani, Kedaragowla, Kedaram, Keeravani, Khamas, Kharaharapriya, Kokiladhwani, Kokilapriya, Kokilavarali, Kumudakriya, Kuntalavarali
- **074–075** · Lalitha, Latangi
- **076–088** · Maand, Madhuvanti, Madhyamavati, Malahari, Malavi, Malayamarutham, Mandari, Manirangu, Mayamalavagowla, Megharanjani, Mohanakalyani, Mohanam, Mukhari
- **089–100** · Nagagandhari, Nagaswarali, Nalinakanthi, Narayanagowla, Narayani, Natabhairavi, Natakapriya, Nattai, Nattaikurinji, Navarasakanada, Nayaki, Neelambari
- **101–105** · Pantuvarali, Poornachandrika, Poornashadjam, Poorvikalyani, Punnagavarali
- **106–114** · Ramapriya, Ranjani, Rasikapriya, Rathipathipriya, Reethigowla, Revagupti, Revati, Rishabhapriya, Rudrapriya
- **115–139** · Sahana, Salagabhairavi, Sama, Saramati, Saranga, Sarasangi, Saraswathi, Saveri, Shankarabharanam, Shanmukhapriya, Shubhapantuvarali, Simhendramadhyamam, Sindhubhairavi, Sivaranjani, Sowrashtram, Sri, Sriranjani, Suddha Bangala, Suddha Simantini, Suddhadhanyasi, Suddhasaveri, Sumanesaranjani, Sunadavinodini, Surutti, Surya
- **140–141** · Tilang, Todi
- **142–152** · Vachaspati, Vagadhiswari, Vakulabharanam, Valaji, Varali, Varamu, Vasantabhairavi, Vasantha, Vasanthi, Vijayanagari, Vijayashri
- **153–154** · Yadukulakambhoji, Yamuna Kalyani

</details>

<details>
<summary><b>Scales of the first nineteen</b></summary>

| Raga | Kind | Swaras |
|---|---|---|
| Hamsadhwani | janya of 29 (Dheerasankarabharanam) | S R2 G3 P N3 S' |
| Mohanam | janya of 28 (Harikambhoji) | S R2 G3 P D2 S' |
| Revati | janya of 2 (Ratnangi) | S R1 M1 P N2 S' |
| Hindolam | janya of 20 (Natabhairavi) | S G2 M1 D1 N2 S' |
| Kharaharapriya | melakarta 22 | S R2 G2 M1 P D2 N2 S' |
| Kalyani | melakarta 65 (Mechakalyani) | S R2 G3 M2 P D2 N3 S' |
| Shubhapantuvarali | melakarta 45 | S R1 G2 M2 P D1 N3 S' |
| Todi (Hanumatodi) | melakarta 8 | S R1 G2 M1 P D1 N2 S' |
| Sri | janya of 22 (Kharaharapriya), vakra | S R2 M1 P N2 S' · S' N2 P M1 R2 G2 R2 S |
| Begada | janya of 29 (Dheerasankarabharanam), vakra | S G3 R2 G3 M1 P D2 P S' · S' N3 D2 P M1 G3 R2 S |
| Anandabhairavi | janya of 20 (Natabhairavi), vakra | S G2 R2 G2 M1 P D2 P S' · S' N2 D2 P M1 G2 R2 S |
| Shankarabharanam | melakarta 29 | S R2 G3 M1 P D2 N3 S' |
| Mayamalavagowla | melakarta 15 | S R1 G3 M1 P D1 N3 S' |
| Abhogi | janya of 22 (Kharaharapriya) | S R2 G2 M1 D2 S' |
| Madhyamavati | janya of 22 (Kharaharapriya) | S R2 M1 P N2 S' |
| Shanmukhapriya | melakarta 56 | S R2 G2 M2 P D1 N2 S' |
| Keeravani | melakarta 21 | S R2 G2 M1 P D1 N3 S' |
| Charukesi | melakarta 26 | S R2 G3 M1 P D1 N2 S' |
| Saveri | janya of 15 (Mayamalavagowla) | S R1 M1 P D1 S' · S' N3 D1 P M1 G3 R1 S |

Each swara has its anchor in just intonation and its own characteristic ornament (kampita, nokku, or plain), shaped by the notes around it. Sa and Pa are never shaken, though a slide (jaru) or a stressed repeat (janta) may lead into them.

Sri, Begada and Anandabhairavi are *vakra* ragas: their scales turn back on themselves, so a melody may move between two swaras only where the arohana or avarohana does. In Sri, for example, Ga is heard only in the turn R G R, and Begada and Anandabhairavi climb S G R G M. The composer follows these moves in every stage. Begada and Anandabhairavi sing their occasional foreign swaras (anya swaras) sparingly, late in the alapana and only inside the phrases the tradition attests, and Sri is sung without Dha, as in its common arohana and avarohana. Saveri's arohana leaves out Ga and Ni ("arohe ga ni varjitah", Venkatamakhin), so it too moves only as its arohana and avarohana do: Ga and Ni are reached only on the way down.

</details>

## What is checked, and what is not

> Every generated note belongs to the selected raga, or to one of the anya phrases the tradition attests for it (Begada, Anandabhairavi); Sa and Pa are never shaken (no kampita), though a jaru or janta may lead into them and the nadaswaram's lips shade a long one by 24 cents at most, as the masters' do; and every korvai and kalpanaswaram lands exactly on samam/eduppu — machine-checked over thousands of generated pieces. Instrument tone is a physically modelled approximation that still needs review by a Carnatic musician.

No musician has reviewed it yet. A good ear is the judge, and corrections are welcome.

<details>
<summary><b>What the tests check</b></summary>

The project's tests check these properties over thousands of generated pieces:
- every note sounds a swara of the selected raga, or an anya swara inside one of its attested phrases;
- in the vakra ragas and in Saveri, every move between two swaras is one the raga's arohana or avarohana makes (a korvai's phrase restarting after its held note is a new phrase, not a move);
- Sa and Pa are never shaken: no kampita (a jaru or janta may lead into them; the nadaswaram's lips shade a long one by 24 cents at most, as the masters' do);
- every korvai and every kalpanaswaram round lands exactly on samam or the eduppu;
- kalpanaswaram rounds of a cycle or more carry one of the raga's signature phrases (98 % of rounds in the ragas that move freely; 85 % in the vakra ragas and Saveri, whose moves leave fewer ways to fit one; some of Khanda Chapu's short rounds have no room);
- the lead's closing korvai is one phrase sung three times onto the eduppu, with the mridangam striking every swara of it;
- the tani's layout: mridangam 4 cycles (the last 2 in tisra nadai), ghatam 2, kanjira 2 (beside the keyboard, where the kanjira rests, ghatam 4), a 6-cycle koraippu whose turns rotate and shorten (a cycle, half, then a quarter or one akshara), then all three together;
- the mohara keeps its form (A B A C, A B A C, A B A 1, A 1, A and the muktayi) over exactly four cycles, and the korvai after it lands on samam;
- the mridangam keeps the tala's cycle; the ghatam and kanjira accompany it only in the kriti, swaras and pallavi (never the alapana or tanam), only on its strokes, at least 6 dB softer (about 12–15 dB in the test pieces), and join it on every korvai's held notes and the tani's korvai landing;
- the pallavi's line lasts one cycle from its eduppu, its arudi (a resting note held at least a beat) falls on the tala's second section at the same point in every statement; each niraval keeps its rhythm and arudi with at least a third of the other swaras new, and no two niravals are alike: there are three in at least 95 % of pieces, fewer only where the raga's moves allow no more different walks in that rhythm (in the test pieces, Begada in Rupaka or Khanda Chapu, and one Anandabhairavi piece); the trikalam runs at half, single, double and tisra speed over exactly six cycles; the mridangam marks every statement's eduppu and arudi;
- the first eight ragas play exactly as they did before the vakra ragas were added, and every stage before the Pallavi exactly as before it was added (event-for-event); the eleven ragas through v6 play and are ornamented exactly as reviewed then, now that eight more are added.

</details>

<details>
<summary><b>Known limits</b></summary>

Limits:
- **Tone.** The instrument sound is a physically modelled approximation. It still needs a Carnatic musician's ear. The flute's and the violin's follow measurements of published recordings; no recording is in the firmware, and no artist is imitated. The violin and viola play one-cycle shapes rebuilt from harmonics measured on a [CC0 solo violin](https://github.com/sgossner/VSCO-2-CE) (a Western player).
- **Phrase grammar.** The phrases and gamaka shapes are original work from standard theory. No composition is copied. A knowledgeable musician should review them before anyone calls this an authentic performer.
- **Tani avartanam.** About 19 cycles in all, much shorter than a concert's. There is one change of nadai (tisra). The morsing plays only if you choose it, in the kanjira's place.
- **Ghatam and kanjira.** Physically modelled (a clay shell with the pot's air; a skin bent by the left hand, with jingles), playing the mridangam's solkattu on their own strokes. Their tone needs a percussionist's ear.
- **Mohara.** Its form follows a practitioners' formula (rasikas.org) and its sollu were written for this project. A mridangam player should review them.
- **Vakra ragas.** Sri, Begada and Anandabhairavi follow their arohana and avarohana strictly. Real singers bend these rules in places. A musician should listen for whether the phrases sound natural.
- **Anya swaras.** In Anandabhairavi and Begada the lead sometimes borrows a swara from outside the scale (an *anya swara*), but only in the phrases where the tradition uses it: Anandabhairavi's Ga3 (ma pa ma ga ga ma), Dha1 (ga ma pa da pa) and Ni3 (sa da ni sa), and Begada's kaisiki Ni2 (pa da ni da pa). These phrases come late in an alapana, in about half of them, at most twice each. They are sung plainly. The screen then names the borrowed swara, for example Ni2. Scholars differ on how freely these swaras are used (Dikshitar's school avoids Ga3 and Ni3 in Anandabhairavi), so a musician should judge them.
- **Signature phrases.** Six per raga, written from standard teaching material. Phrases that repeat a pair of notes (a b a b) are left out of kalpanaswaram, because the swara passages never trill.
- **Velocity.** Key velocity is not used yet.

</details>

<details>
<summary><b>Processor and memory</b></summary>

The application uses 553,892 of 581,564 bytes. Static main memory uses 59,504 of 98,304 bytes and the separate pool uses 332,108 of 344,064 bytes.

In the emulator's chip-timing test at 240 MHz, a singer in fast kalpanaswaram reaches 82 % of the audio deadline at its peak and 55 % on average, with no late audio. Timing on a physical FM-1 has not been measured.

</details>

## Run it on your computer

```sh
./tools/play_carnatic.sh
```

This opens `build/fm1-carnatic-2.0.0.fwsc` in Joakim Eriksson's [`fm1-live`](https://github.com/joakimeriksson/fm1-emu) emulator. Put `fm1-live` on your PATH, or set `FM1_EMULATOR` to it. See [EMULATOR.md](EMULATOR.md).

## Build

```sh
python3 -m venv .venv
.venv/bin/python -m pip install Pillow
./tools/build_carnatic.sh --release 2.0.0
```

Output: `build/fm1-carnatic-2.0.0.fwsc`. The toolchain and SDK it needs, and what the build checks, are in [BUILDING.md](BUILDING.md).

## A gentle note

This is a hobby project by Sai Cindula, made with the help of coding agents, out of love for Carnatic music and in thanks for all it has given since childhood. It is free forever and open source, and has no affiliation with M-VAVE or with any artist or organisation. It may have mistakes, and it cannot replace a guru or a live concert: nothing in this world is perfect, and a good ear is the judge. It is shared as is, without warranty, under [GPL-3.0](LICENSE), to be used at your own risk. Please fork it and improve it.

## Credits

- Carnatic music itself, and its composers, gurus, artists and listeners.
- The FM-1 base (screen, sound output, USB, storage, updates) comes from [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita (Hügelton Instruments) and the projects built on it.
- The fifth sound character on the leads, and the idea of your phrase becoming the theme, come from [AISLING](https://github.com/stephencummins/fm1-aisling) by Stephen Cummins.

## Source and notices

FM1 Carnatic is GPL-3.0-only. It reuses the FM-1 platform layer (USB, audio, storage, screen, update loader) from the FM1 Dark base, and that code keeps its upstream copyright and license notices. See [LICENSING.md](LICENSING.md) and [LICENSE](LICENSE).

The Carnatic engine, composer, voices, phrase material and interface are original project work by **cindulasai**.
