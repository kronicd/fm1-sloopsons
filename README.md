# fm1-simpsons

Firmware for the M-VAVE FM-1 for learning The Simpsons theme. The tune is built in as a locked reference song. You
can play it, take it apart pattern by pattern, then switch to your own song and build it again in the step sequencer,
over as many sittings as you like.

![The boot splash: THE SIMPSONS in yellow on a sky with clouds, and a donut](docs/simpsons-splash.png)

## Two songs: REF and MINE

**SAVE + key 9** switches between them: hold SAVE, press white key 9 (A4). The badge at the top of the screen shows
where you are: yellow **REF** or orange **MINE**. Stop the transport before you switch.

| | REF, the reference | MINE, your song |
| --- | --- | --- |
| What it is | the theme, built from the score in [firmware/src/simpsons.c](firmware/src/simpsons.c) | your sections, song order and working loop |
| Saving | **off**: every save on the FM-1 (sections, the song order, sounds) says *REFERENCE: LOCKED*, the web editor's writes are refused (it asks you to stop the song: switch to MINE instead), and nothing of REF ever reaches the flash | on, and automatic for the working loop |
| Changes | allowed, to hear what a change does; forgotten when you switch away. REF always comes back as built | kept |

The first time the firmware starts, with nothing of yours saved yet, it opens in REF. After that it opens in MINE
with your work as you left it.

## How the reference is built

The reference is an ordinary song for this firmware's sequencer, so everything in it can be opened and read on the
FM-1. It has **three sections** and a **song order**:

| Section | Bars | Steps | What it is |
| --- | --- | --- | --- |
| **A** | 3 | 48 | the opening phrase: the climb C E F# A, then the low F# F# F# G figure, landing on A# |
| **B** | 4 | 64 | the same shape a semitone lower, starting on B, climbing to D#5, landing on A# again |
| **C** | 1 | 16 | the ending: three hits on C |

**Song order: A (3 bars), B (4 bars), A (3 bars), C (1 bar)**, 11 bars in all.

The tempo is **160 BPM**. Every track's steps are **sixteenth notes** (DIV 1/16), four steps a beat, sixteen a bar.
A note lasts from its step until the next note or rest, so an eighth note is a note on one step plus one held
(TIE) step.

Each section has four tracks:

| Track | Sound | Plays | Range (to play it on the keys) |
| --- | --- | --- | --- |
| 1 | BRASS SECT | the tune | A3 to D#5: OCT 0 |
| 2 | BASS GTR | root and fifth, a quarter note each | F#2 to E3: OCT −1 |
| 3 | JAZZ ORGAN | a chord a bar, held | D3 to C4: OCT −1 |
| 4 | ACOUSTIC kit | kick, snare, eighth-note hi-hats, a crash at the start of A and B | the drum keys |

The FM-1's keys run from F3 to G5. OCT− moves them down an octave, to F2 to G4.

### Section A: the tune (track 1)

| Step | Bar.beat | Note | Length |
| --- | --- | --- | --- |
| 1 | 1.1 | C4 | 1/8 |
| 3 | 1.1+ | E4 | 1/8 |
| 5 | 1.2 | F#4 | 1/8 |
| 7 | 1.2+ | A4 | 1/4 |
| 11 | 1.3+ | G4 | 1/8 |
| 13 | 1.4 | E4 | 1/8 |
| 15 | 1.4+ | C4 | 1/8 |
| 17 | 2.1 | A3 | 1/4 |
| 21 | 2.2 | F#3 | 1/8 |
| 23 | 2.2+ | F#3 | 1/8 |
| 25 | 2.3 | F#3 | 1/8 |
| 27 | 2.3+ | G3 | 1/4 |
| 31 | 2.4+ | rest | 1/8 |
| 33 | 3.1 | F#3 | 1/8 |
| 35 | 3.1+ | F#3 | 1/8 |
| 37 | 3.2 | F#3 | 1/8 |
| 39 | 3.2+ | G3 | 1/8 |
| 41 | 3.3 | A#3 | 1/2 |

### Section B: the tune (track 1)

| Step | Bar.beat | Note | Length |
| --- | --- | --- | --- |
| 1 | 1.1 | B3 | 1/8 |
| 3 | 1.1+ | D#4 | 1/8 |
| 5 | 1.2 | F4 | 1/8 |
| 7 | 1.2+ | D#5 | 1/4 |
| 11 | 1.3+ | C#5 | 1/8 |
| 13 | 1.4 | B4 | 1/8 |
| 15 | 1.4+ | A4 | 1/8 |
| 17 | 2.1 | F4 | 1/8 |
| 19 | 2.1+ | C#4 | 1/8 |
| 21 | 2.2 | C#4 | 1/8 |
| 23 | 2.2+ | C#4 | 1/8 |
| 25 | 2.3 | D#4 | 1/4. (6 steps) |
| 31 | 2.4+ | rest | 1/8 |
| 33 | 3.1 | E4 | 1/8 |
| 35 | 3.1+ | G#4 | 1/8 |
| 37 | 3.2 | A#4 | 1/8 |
| 39 | 3.2+ | C#5 | 1/4 |
| 43 | 3.3+ | B4 | 1/8 |
| 45 | 3.4 | G#4 | 1/8 |
| 47 | 3.4+ | E4 | 1/8 |
| 49 | 4.1 | A#3 | 1/2 |
| 57 | 4.3 | rest | 1/2 |

### Section C: the ending (track 1)

| Step | Bar.beat | Note | Length |
| --- | --- | --- | --- |
| 1 | 1.1 | C4 | 1/4 |
| 5 | 1.2 | C4 | 1/8 |
| 7 | 1.2+ | C4 | 1/8 |
| 9 | 1.3 | C4 | 1/2 |

### The bass (track 2)

A quarter note on every beat (steps 1, 5, 9, 13 of each bar):

| Section | Bar 1 | Bar 2 | Bar 3 | Bar 4 |
| --- | --- | --- | --- | --- |
| A | C3 G2 C3 G2 | C3 G2 C3 G2 | C3 G2 C3 G2 | |
| B | B2 F#2 B2 F#2 | B2 F#2 B2 F#2 | E3 B2 E3 B2 | A#2 (half), rest |
| C | C3 (1/4), C3 (1/8), C3 (1/8), C3 (1/2): with the tune | | | |

### The chords (track 3)

One chord a bar, held for the whole bar (three notes on one step, then TIE steps):

| Section | Bar 1 | Bar 2 | Bar 3 | Bar 4 |
| --- | --- | --- | --- | --- |
| A | E3 G3 B3 | D3 F#3 C4 | E3 G3 A#3 | |
| B | D#3 F#3 B3 | D#3 F#3 B3 | E3 G#3 B3 | D3 F3 G#3 (half), rest |
| C | E3 G3 C4 on each of the four hits, with the tune | | | |

### The drums (track 4)

The same bar in A and B, with a crash on the very first step of each section:

| Sound | Steps |
| --- | --- |
| Kick | 1, 9, 11 |
| Snare | 5, 13 |
| Closed hi-hat | 1, 3, 5, 7, 9, 11, 13, 15 (the eighths) |
| Crash | 1, first bar only |

In C, kick and crash play together on steps 1, 5, 7 and 9, with the hits.

### Where the notes come from

The tune's pitches come from a published tab
([kalimbatabs.net](https://www.kalimbatabs.net/kalimba-tabs-tutorials/the-simpsons-theme-34-key/)), placed to fit the
FM-1's keys. The rhythm, the bass, the chords and the drums are a simplified arrangement written for this firmware.
It is recognisably the tune but not a note-for-note copy of the broadcast. To change a note, edit its line in
[firmware/src/simpsons.c](firmware/src/simpsons.c): each entry is `{note, length}`, lengths in sixteenths, `R` a
rest. Then build again.

## Learning it

1. **Listen.** In REF, PLAY plays the whole song once. HOME on the TRACKS screen opens the visualiser, and SELECT
   steps to **CLOUDS**: a cloud per track that swells with its level and flashes its colour on each note.
2. **Take it apart.** SAVE + keys 1–3 load sections A, B and C one at a time. Pick a track with ALGORITHM, then tap
   SEQ for the NOTES piano roll and step through its notes. Mute tracks with GLO + keys 1–4 to hear one line alone.
3. **Set up your section.** Switch to MINE (SAVE + key 9). For each track, pick the same sound with PRESETS and set
   the pattern to match: SEQ → PATTERN, LEN 48 for A (64 for B, 16 for C), DIV 1/16. Set the tempo to 160 with
   SELECT.
4. **Enter the notes.** Use the tables above with the step sequencer (hold SEQ: the white keys are the steps), the
   NOTES piano roll, or REC to record them as you play.
5. **Keep it.** SAVE + key 5 stores your loop as section A (key 6 for B, key 7 for C).
6. **Compare.** Switch to REF and back as often as you like. Your work is saved each time you leave MINE.
7. **Put the song together.** On the SONG screen (tap SAVE on the TRACKS screen), set the order A 3 bars, B 4 bars,
   A 3 bars, C 1 bar, and save it with SAVE.

[GUIDE.md](GUIDE.md) is the full manual for the controls: the step sequencer, NOTES, sections and the SONG screen.

## The sounds

The PRESETS knob offers what the tune needs, plus two voices from Springfield:

| Sound | What it is |
| --- | --- |
| BRASS SECT | the tune |
| BASS GTR | the bass |
| JAZZ ORGAN | the chords |
| D'OH | Homer, as an instrument: every key plays the clip at its pitch and at its own length (C4 as recorded). Hold the note for the whole clip (about 0.6 s) |
| HA-HA | Nelson, the same way (about 1.4 s) |

D'OH and HA-HA run on the GRAIN engine with POS at 100 %, which this firmware treats as PLAY: short grains follow the clip at its normal speed while the key sets the pitch. Turn POS down to freeze on one point of the clip instead. Released early, a note cuts the clip off.

Favourites (PRESETS page, KNOB 4) come first in the list. The drum track keeps its full choice of kits.

## Saving across sittings

MINE saves as you work, so nothing is lost when you switch to REF and back:

- **The working loop** (what you're editing) saves itself to flash when the transport is stopped and you haven't
  touched anything for 2.5 seconds (at most every 20 seconds). At power-on it comes back as you left it.
- **Sections** are kept when you store them with SAVE + key 5–8, written once the transport is stopped.
- **The song order** is kept when you save it on the SONG screen.
- **Switching to REF** writes all of the above first.

Before you switch off, stop the transport and leave it a few seconds, so the last change is written. The web
editor's Projects → Backup keeps a copy of everything on your computer.

## The look

- **The SIMPSONS palette**, the default: yellow on black. The tracks are Homer's yellow, Marge's hair blue, Marge's
  dress green and Bart's orange, with donut pink for the cursor and play head. (Not Lisa's red: red means
  recording.) MENU → COLOR picks another.
- **The boot splash**: the sky, the clouds, the logo and a donut, with a reminder of SAVE + key 9.
- **CLOUDS**, the last visualiser style.

## Clearing things

There is no single reset. In MINE: SAVE → TOOLS → NEW starts a new working loop, SAVE → SECTION → ERASE empties a
section, and holding REC for two seconds clears a track's pattern. (On the TRACKS screen a tap of SAVE opens the
SONG screen, so open another page first, for example ENV, then tap SAVE until TOOLS shows.) REF can't be changed.

## Build, test, install

The tools live in this folder and aren't in git: JieLi's toolchain and three files of the AC79 SDK in `.toolchain/`,
and a Python with Pillow in `.venv/`. The build runs the toolchain in Docker. `env.sh` points everything at them:

    . ./env.sh
    sh build.sh                    # build/felucca.fwsc
    sh tests/run_tests.sh          # the host tests; the reference's are tests/simpsons_test.c
    pip install mido python-rtmidi # once, for the installer
    python3 tools/fm1_install.py build/felucca.fwsc

To set the tools up again: `sh tools/get_toolchain.sh "$PWD/.toolchain"`, a sparse checkout of
`cpu/wl82/tools/{uboot.boot,cfg_tool.bin,cfg/eq_cfg_hw.bin}` from the
[AC79 SDK](https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK) (tag `AC79NN_SDK_V1.2.1_2023-12-13`) into
`.toolchain/ac79`, and `python3 -m venv .venv && .venv/bin/pip install Pillow`. The scripts are stored without the
executable bit, so run them with `sh`.

Supported flash chips: the Puya P25Q80 (`0x856014`) and the UC25HQ80 (`0xB36014`). The firmware nearly fills the
FM-1's app area (about 360 bytes are left), which is why the clips are stored at 11 kHz and 8 kHz.

| Where | What |
| --- | --- |
| `firmware/src/simpsons.c` | the reference: the score, how it is built, the REF / MINE switch |
| `tools/gen_simpsons_logo.py` | the boot splash |
| `assets/samples-simpsons/` | the D'oh and Ha-ha clips |
| `tests/simpsons_test.c` | the reference's tests: built, played, locked, the switch, resets, a power cycle, the sounds |

The changes to the code this is built on are marked "fm1-simpsons" in the sources.

## Licence and credits

GPL-3.0-only ([LICENSE](LICENSE), [LICENSING.md](LICENSING.md)). Built on SLOOP by isod89, itself built on Felucca by
Leo Kuroshita (Hügelton Instruments).

The Simpsons theme is by Danny Elfman, *The Simpsons* is a trademark of its owners, and the D'oh and Ha-ha clips are
from the show. This is a personal learning project, not affiliated with them. Keep the builds for your own use and
don't publish them.

---

If this brought you some joy, you can [buy me a coffee on Ko-fi](https://ko-fi.com/bonzitechnology).
