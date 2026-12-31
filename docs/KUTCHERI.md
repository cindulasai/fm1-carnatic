# The kutcheri screen

Press **Play** and listen for the four tanpura strings. **Knob 4** changes the lead. Choose **Swaram** with **Select** to see the percussion and tala right away after the drone introduction. In **Alapana** the musicians play in free time, so the beat number stays hidden. **SCL** (SEL on some panels) shows the raga's scale, then its guide, then the stage again. FX has the sound page.

The note above the lead is white during a composed phrase and green for a key you play. A dot above or below marks the octave. Blue marks a responding accompanist when the lead rests. The beat number at the left and the grouped squares along the front of the carpet refer to the same akshara. With a singer, the tala hand has its own corner below the mridangam player. The number advances with the tala even when the drum is silent. During a tani, watch the ghatam and kanjira players trade strokes with the mridangam.

## The ensemble

The seating follows [Sruti’s guide to the kutcheri](https://www.sruti.com/articles/spotlight/pocket-guide-to-carnatic-music-the-kutcheri) and the [Carnatic Student glossary](https://www.carnaticstudent.org/wp-content/uploads/Glos_E2004-5_1.pdf). The mridangam sits on the audience’s left. The violin sits on the audience’s right when accompanying flute or voice. The drone player and smaller percussion instruments occupy the raised carpet. The number of players reflects the parts in this firmware. It is one arrangement among many.

- The veena rests across the lap with the large resonator on the artist’s right. One hand plucks near the bridge and the other moves along the frets. See [Holding the Saraswati veena](https://www.southindianveena.net/holding.html).
- The violin angles down toward the ankle. The bow travels across the strings. See [Darbar on Carnatic violin technique](https://darbar.org/the-violin-a-western-instrument-takes-centre-stage-in-carnatic-classical/).
- The singer shapes the phrase with one hand and marks time with the other. The transverse bamboo flute has moving fingers. The guitar uses a separate soundbox and a fretting hand.
- Nadaswaram changes the stage to the periya melam. A second reed, ottu, two tavils and talam replace the sabha ensemble. See the [Chennai Government Museum catalogue](https://govtmuseumchennai.org/uploads/topics/16527880231204.pdf) and the project’s instrument research.

## Every player has an own face

Each lead instrument, the tanpura, the mridangam, the ghatam, the kanjira, the morsing, the accompanying violin and the temple band has its own player: dark hair (parted, curly, long, in spikes, a quiff, a tuft, a bun, a plait, jasmine, a bob, or hardly any), nobody grey; the synth player is a modern one, with headphones, dark glasses and a denim jacket; the male singer is a man of about fifty, with a receding hairline and lines in his face; the mridangam player's bushy mane flies up with his strokes; clean-shaven, a moustache or a beard; glasses; vibhuti, a namam, a tilak or a pottu; four or five shades of skin. In a concert with changing players the newcomer is told by the face as well as by the silk. The faces are invented from what one meets at any kutcheri. **None is a portrait**: no artist agreed to be in this firmware, and it is affiliated with none. The table is `people` in `kutcheri.h`.

## Animation and limits

The stage sits between a 26-pixel title, always the raga sounding: its number, then its name in white, as large as fits, and a 36-pixel footer in the larger letters (the small ones when a line is too long). The first row shows the selected section and the tala. Auto adds the current section in white. The second row shows the four knobs in panel order: KAL, GAM, the sruti and the lead. Here and in the button hints of a stopped concert, gold is the control and white is what it does or its value.

The battery is at the top right and a gold tick beside the raga number marks a saved setup, coral while something in it is changed and not saved. Each lead instrument is drawn as large as the space between its neighbours allows; `tests/stage_room_test.py` plays every one and checks that it never reaches another player.

The artists are original pixel drawings rendered in C. The stage reads the current note, accompaniment, pluck envelopes, drum events and tala from the engine. Bow travel, breathing, facial expressions and individual finger positions are stylized gestures. The display does not simulate exact fingering, reproduce any particular performer or use photographs. The scene belongs to the firmware display. The phone app keeps its touch layout.

## Watching the artists listen

Try Vocal with Swaram and Khanda Chapu at 120. Watch the singer's gaze when the violin takes a phrase. During the tani, the singer can open a palm toward the player who has just finished. A second, smaller nod follows from that musician. For a quieter comparison, hold Ri in Revati and Mayamalavagowla during alapana. The firmware gives Ri extra emphasis in Revati.

The display uses a local rule-based model in `ensemble.h`. The singer follows the bent pitch in cents, including slides between swaras. Bow changes follow the articulation counters. A rapid run settling on a resting note, a sustained ending, a violin reply or an exchange between percussionists can prompt acknowledgement. Short overlaps between violin and lead are ignored. The musicians have independent blink timing. The listener, delay, depth, small secondary nods and occasional third response vary with performance timing and event history. A cooldown leaves room between exchanges. Each seat has its own temperament, and the mood rises from a quiet alapana to a lively tani. A listener may nod, shake the head from side to side, close the eyes or raise a brow. Percussionists who trade strokes grin at each other, and everyone lands the korvai together. When you play a line on the keys, the musicians turn to you and nod once it settles.

The movement design draws on [Gesture–vocal coupling in Karnatak music performance](https://nyaspubs.onlinelibrary.wiley.com/doi/full/10.1111/nyas.14806) and [Sing Rāga, Embody Bhāva](https://digital.library.unt.edu/ark%3A/67531/metadc1505144/m2/1/high_res_d/HOLALKEREKRISHNAMURTHY-THESIS-2019.pdf#page=75). These gestures are artistic interpretations. They have no influence on the notes or the composer's random state.

## The mridangam's strokes

The strokes are fitted to the [Mridangam Stroke Dataset 1.5](https://zenodo.org/records/4068196) (Akshay Anantapadmanabhan; CC BY 3.0): 6,976 single strokes in six tunings. The recordings were measured on a computer; none is in the firmware, which holds six resonances and a click for each stroke.

- **Pitch.** The right head rings Sa's 2nd, 3rd, 4th and 5th harmonics. Before, the model had only the even ones.
- **Nam.** Its loudest resonance is Sa's 5th harmonic (Ga3, in every raga), as on the recorded drums: 2-3 dB under the whole stroke in its first 50 ms, against 3 dB here.
- **Distance.** Over 14 frequency bands and the first 0.4 s, on a tuning kept out of the fit (D#), the strokes were 10.3 dB from the typical real one and are now 5.7 dB. One real stroke is about 3.2 dB from the typical one. Thom is closest (3.3 dB); dheem is weakest (about 9 dB).
- **No two alike.** Equal real strokes differ by 1-2 dB in their low resonances and more in the high ones. Each stroke now moves by about that much, from its own dice, so a performance started again is the same.
- **Force.** In these recordings a harder stroke is not brighter, so the model does not make it so.

Gumki, the ghatam and the kanjira are not from these recordings; the last two borrow only the difference between strokes. A percussionist has not reviewed the result.
