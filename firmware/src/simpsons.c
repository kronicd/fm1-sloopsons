/* SPDX-License-Identifier: GPL-3.0-only */
/* fm1-simpsons: THE REFERENCE. The Simpsons theme, built into the firmware as an ordinary SLOOP song (sections A..C and
 * the song order A B A C), to learn it from. SAVE + key 9 switches between it and your own song:
 *
 *   REFERENCE  loaded into the section slots and the working loop in RAM, and never written to flash: you may play it,
 *              open every pattern (SEQ > NOTES), change things to hear what they do; nothing you do there is kept, and
 *              each time you come back it is as it was.
 *   MY SONG    your sections, your song order and your working loop, as SLOOP keeps them (flash). Switching away
 *              saves them first; switching back loads them again.
 *
 * The score below is plain data: each line a list of {note, length in sixteenths}, R a rest. A section's tracks are
 * built by SLOOP's own code: its presets for the sounds, its steps (a note, then TIE steps while it is held), and
 * proj_capture for the section. Included by felucca.c after project.c. */
#ifndef UI_SMALL
#define UI_SMALL
#endif

/* ------------------------------------------------------------------------------------------------ the score --- */
enum {                                   /* the notes by name: C4 = middle C = MIDI 60; Cs4 = C sharp 4 */
    R = 0,
    C2 = 36, Cs2, D2, Ds2, E2, F2, Fs2, G2, Gs2, A2, As2, B2,
    C3, Cs3, D3, Ds3, E3, F3, Fs3, G3, Gs3, A3, As3, B3,
    C4, Cs4, D4, Ds4, E4, F4, Fs4, G4, Gs4, A4, As4, B4,
    C5, Cs5, D5, Ds5, E5, F5, Fs5, G5, Gs5, A5, As5, B5
};
enum { N16 = 1, N8 = 2, N8D = 3, N4 = 4, N4D = 6, N2 = 8, N1 = 16 };   /* lengths, in sixteenths (one step each) */
typedef struct { uint8_t note, len; } ref_note_t;
typedef struct { uint8_t note[3], len; } ref_chord_t;                  /* up to three notes together (0: none) */

/* section A, 3 bars: the climb C E F# A, down G E C; low A and F# F# F# G; again, to a long A# */
static const ref_note_t MEL_A[] = {
    {C4, N8}, {E4, N8}, {Fs4, N8}, {A4, N4}, {G4, N8}, {E4, N8}, {C4, N8},
    {A3, N4}, {Fs3, N8}, {Fs3, N8}, {Fs3, N8}, {G3, N4}, {R, N8},
    {Fs3, N8}, {Fs3, N8}, {Fs3, N8}, {G3, N8}, {As3, N2},
};
/* section B, 4 bars: down a semitone to B and climb B D# F, up to D#5 and down; then E G# A# C#, landing on A# */
static const ref_note_t MEL_B[] = {
    {B3, N8}, {Ds4, N8}, {F4, N8}, {Ds5, N4}, {Cs5, N8}, {B4, N8}, {A4, N8},
    {F4, N8}, {Cs4, N8}, {Cs4, N8}, {Cs4, N8}, {Ds4, N4D}, {R, N8},
    {E4, N8}, {Gs4, N8}, {As4, N8}, {Cs5, N4}, {B4, N8}, {Gs4, N8}, {E4, N8},
    {As3, N2}, {R, N2},
};
/* section C, 1 bar: the ending, three hits on C */
static const ref_note_t MEL_C[] = {{C4, N4}, {C4, N8}, {C4, N8}, {C4, N2}};

/* the bass: root and fifth, a beat each */
static const ref_note_t BASS_A[] = {
    {C3, N4}, {G2, N4}, {C3, N4}, {G2, N4}, {C3, N4}, {G2, N4}, {C3, N4}, {G2, N4},
    {C3, N4}, {G2, N4}, {C3, N4}, {G2, N4},
};
static const ref_note_t BASS_B[] = {
    {B2, N4}, {Fs2, N4}, {B2, N4}, {Fs2, N4}, {B2, N4}, {Fs2, N4}, {B2, N4}, {Fs2, N4},
    {E3, N4}, {B2, N4}, {E3, N4}, {B2, N4}, {As2, N2}, {R, N2},
};
static const ref_note_t BASS_C[] = {{C3, N4}, {C3, N8}, {C3, N8}, {C3, N2}};

/* the chords, a bar each (our own simple harmony under the tune) */
static const ref_chord_t CHO_A[] = {{{E3, G3, B3}, N1}, {{D3, Fs3, C4}, N1}, {{E3, G3, As3}, N1}};
static const ref_chord_t CHO_B[] = {
    {{Ds3, Fs3, B3}, N1}, {{Ds3, Fs3, B3}, N1}, {{E3, Gs3, B3}, N1}, {{D3, F3, Gs3}, N2}, {{0, 0, 0}, N2},
};
static const ref_chord_t CHO_C[] = {{{E3, G3, C4}, N4}, {{E3, G3, C4}, N8}, {{E3, G3, C4}, N8}, {{E3, G3, C4}, N2}};

/* the drums, a bar: kick, snare, hats on the eighths (the lanes: drums.c LANE_NOTE) */
enum { DL_KICK = 0, DL_SNARE = 2, DL_HAT = 4, DL_CRASH = 11 };
static const uint8_t DR_KICK[16] = {1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0};
static const uint8_t DR_SNARE[16] = {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0};

#define REF_BPM 160
#define REF_DIV 2                        /* P_SDIV: 1/16 (params.c N_SDIV) */
#define NREFSEC 3
static const struct {
    const ref_note_t *mel, *bass;
    const ref_chord_t *cho;
    uint8_t nmel, nbass, ncho, bars;
} REF_SEC[NREFSEC] = {
#define N(a) (uint8_t)(sizeof(a) / sizeof((a)[0]))
    {MEL_A, BASS_A, CHO_A, N(MEL_A), N(BASS_A), N(CHO_A), 3},
    {MEL_B, BASS_B, CHO_B, N(MEL_B), N(BASS_B), N(CHO_B), 4},
    {MEL_C, BASS_C, CHO_C, N(MEL_C), N(BASS_C), N(CHO_C), 1},
#undef N
};
static const uint8_t REF_ORDER[] = {0, 1, 0, 2};   /* the song: A B A C */

/* the sounds: track 1 the tune, 2 the bass, 3 the chords (a preset by name, the first one found); the drum kit */
static const char *const REF_SOUND[NPART][3] = {
    {"BRASS SECT", "CZ BRASS", "SYN BRASS"},
    {"BASS GTR", "FUNK BASS", "SUB BASS"},
    {"JAZZ ORGAN", "SOUL ORGAN", "WARM PAD"},
};
#define REF_KIT 0                        /* ACOUSTIC */

/* -------------------------------------------------------------------------------------------- building it --- */
UI_SMALL static int ref_preset_find(const char *name, uint32_t *eng, uint32_t *pi)
{
    uint32_t e, i;
    for (e = 0; e < NENGINES; e++)
        for (i = 0; i < ENGINES[e]->npresets; i++)
            if (str_eq(ENGINES[e]->presets[i].name, name)) {
                *eng = e;
                *pi = i;
                return 1;
            }
    return 0;
}

/* one line of notes into a synth track's steps: a note on its first step, TIE steps while it lasts; returns its length */
UI_SMALL static uint32_t ref_line(track_t *t, const ref_note_t *n, uint32_t count)
{
    uint32_t i, k, at = 0;
    for (i = 0; i < count && at < NSTEP; i++) {
        for (k = 0; k < n[i].len && at + k < NSTEP; k++) {
            step_t *s = &t->step[at + k];
            memset(s, 0, sizeof *s);
            if (!n[i].note) {
                s->time = ST_REST;
            } else if (k == 0) {
                s->time = ST_NOTE;
                s->n = 1;
                s->note[0] = n[i].note;
            } else {
                s->time = ST_TIE;
            }
        }
        at += n[i].len;
    }
    return at;
}

UI_SMALL static void ref_chords(track_t *t, const ref_chord_t *c, uint32_t count)
{
    uint32_t i, k, j, at = 0;
    for (i = 0; i < count && at < NSTEP; i++) {
        for (k = 0; k < c[i].len && at + k < NSTEP; k++) {
            step_t *s = &t->step[at + k];
            memset(s, 0, sizeof *s);
            if (!c[i].note[0]) {
                s->time = ST_REST;
            } else if (k == 0) {
                s->time = ST_NOTE;
                for (j = 0; j < 3u && c[i].note[j]; j++)
                    s->note[s->n++] = c[i].note[j];
            } else {
                s->time = ST_TIE;
            }
        }
        at += c[i].len;
    }
}

UI_SMALL static void ref_drums(track_t *t, uint32_t sec, uint32_t steps)
{
    uint32_t i;
    for (i = 0; i < steps && i < NSTEP; i++) {
        dstep_t *d = &t->dstep[i];
        uint32_t b = i % 16u, on = 0;
        if (sec == 2u) {                 /* the ending: kick and crash with the hits */
            if (i == 0u || i == 4u || i == 6u || i == 8u)
                on = 1u << DL_KICK | 1u << DL_CRASH;
        } else {
            on = (DR_KICK[b] ? 1u << DL_KICK : 0u) | (DR_SNARE[b] ? 1u << DL_SNARE : 0u) | (!(b & 1u) ? 1u << DL_HAT : 0u);
            if (i == 0u)
                on |= 1u << DL_CRASH;    /* a crash where each section starts */
        }
        d->on[0] = (uint8_t)on;
        d->on[1] = (uint8_t)(on >> 8);
    }
}

/* the reference's sections into proj_slot[0..2] (slot D empty), built in the working tracks; stopped only */
UI_SMALL static void ref_build(void)
{
    uint32_t s, k;
    project_new();                       /* (ui_input.c: the default sounds, empty patterns, every global at its default) */
    for (k = 0; k < NPART; k++) {
        uint32_t e = 0, pi = 0, j;
        for (j = 0; j < 3u && !ref_preset_find(REF_SOUND[k][j], &e, &pi); j++)
            ;
        if (j < 3u) {
            set_engine_of(&trk[k], e);
            fm1_irq_off();
            apply_preset_to(&trk[k], pi);
            fm1_irq_on();
        }
    }
    TDRUM->p[P_E0] = REF_KIT;
    song.g[G_BPM] = REF_BPM;
    song.sel = 0;
    for (s = 0; s < NREFSEC; s++) {
        uint32_t steps = REF_SEC[s].bars * 16u;
        fm1_irq_off();
        for (k = 0; k < NTRK; k++) {
            steps_clear(&trk[k]);
            trk[k].p[P_SLEN] = (int16_t)steps;
            trk[k].p[P_SDIV] = REF_DIV;
        }
        ref_line(&trk[0], REF_SEC[s].mel, REF_SEC[s].nmel);
        ref_line(&trk[1], REF_SEC[s].bass, REF_SEC[s].nbass);
        ref_chords(&trk[2], REF_SEC[s].cho, REF_SEC[s].ncho);
        ref_drums(TDRUM, s, steps);
        proj_capture(&proj_slot[s]);
        fm1_irq_on();
    }
    memset(&proj_slot[3], 0, sizeof proj_slot[3]);
}

/* ----------------------------------------------------------------------------------------- the switch --- */
#define REF_MARK 0x53494D52u             /* "SIMR": the section slots (.noinit) hold the reference, not your sections */
static uint32_t ref_noinit __attribute__((section(".noinit")));

/* power-on (persist_boot, before the slots are read): after a warm reset in the reference, the slots held it, so they
 * are read from flash again (never written back as yours) */
UI_SMALL static void ref_boot(void)
{
    if (ref_noinit == REF_MARK)
        memset(proj_slot, 0, sizeof proj_slot);
    ref_noinit = 0;
    ref_on = 0;
}

UI_SMALL static void ref_enter(void)
{
#if FELUCCA_FLASH
    persist_flush_now();                 /* yours into flash first: the sections, the song, the working loop */
    if (sec_dirty) {
        ui_message("SAVE ERROR");
        return;
    }
#endif
#if FELUCCA_ARRANGER
    mine_arr = arrangement;
    mine_song_mode = arrangement_enabled;
#endif
    ref_noinit = REF_MARK;
    ref_on = 1;
    ref_build();
#if FELUCCA_ARRANGER
    {
        uint32_t i;
        memset(&arrangement, 0, sizeof arrangement);
        arrangement.count = (uint8_t)sizeof REF_ORDER;
        for (i = 0; i < sizeof REF_ORDER; i++) {
            arrangement.entry[i].scene = REF_ORDER[i];
            arrangement.entry[i].bars = REF_SEC[REF_ORDER[i]].bars;
        }
        arrangement_enabled = 1;         /* PLAY plays the whole tune */
    }
#endif
    section_load(0);
    ui_message("REFERENCE: LOCKED COPY");
}

UI_SMALL static void ref_leave(void)
{
    uint32_t i;
    ref_on = 0;
    memset(proj_slot, 0, sizeof proj_slot);
    sec_dirty = 0;
    live_sec = -1;
#if FELUCCA_FLASH
    if (flash_ok) {
        int n;
        for (i = 0; i < 4u; i++)
            proj_fetch(i);
        n = st_load(OBJ_AUTOSAVE, &proj_tmp, sizeof proj_tmp);
        if (proj_import(&autosave_buf, &proj_tmp, n)) {
            autosave_hash = autosave_buf.sum;
            project_apply(&autosave_buf);
        } else {
            project_new();
        }
    } else
#endif
        project_new();
    (void)i;
#if FELUCCA_ARRANGER
    arrangement = mine_arr;
    arrangement_enabled = mine_song_mode;
#endif
    ref_noinit = 0;
    ui_message("MY SONG");
}

/* SAVE + key 9 */
UI_SMALL static void ref_toggle(void)
{
    if (song.playing || transport_req
#if FELUCCA_ARRANGER
        || arrangement_clock.running || srec
#endif
    ) {
        ui_message("STOP FIRST");
        return;
    }
#if FELUCCA_FLASH
    if (!flash_ok) {
        ui_message("NO FLASH: NO SWITCH");
        return;
    }
#endif
    if (ref_on)
        ref_leave();
    else
        ref_enter();
    ui.force = 1;
}

/* power-on: nothing of yours yet (no section, no working loop saved): start in the reference */
UI_SMALL static void ref_first_boot(void)
{
#if FELUCCA_FLASH
    uint32_t i;
    if (!flash_ok || st_load(OBJ_AUTOSAVE, &proj_tmp, sizeof proj_tmp) > 0)
        return;
    for (i = 0; i < 4u; i++)
        if (proj_ok(&proj_slot[i]))
            return;
    ref_enter();
#endif
}
