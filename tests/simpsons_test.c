/* SPDX-License-Identifier: GPL-3.0-only */
/* fm1-simpsons: the reference (firmware/src/simpsons.c) on the editor's harness (tests/editor_host.c: the real UI,
 * storage, projects and audio on a RAM image of the flash):
 *   first boot     nothing of yours saved: SIMPSONS starts in the reference, sections A B C, the song A B A C
 *   the score      the tune's first notes where the score puts them, held notes as TIE steps, the sounds found
 *   it plays       PLAY in song mode: the whole tune, sound, no clipping, and it stops at its end
 *   locked         SAVE + a section key, a project save, an erase, the song's save: refused; nothing of it in flash
 *   your song      SAVE + key 9: your sections and working loop back as you left them; again: the reference as built
 *   warm reset     a reset while the reference is loaded: your sections come back from flash, never the reference
 *   power cycle    an edit in your working loop autosaves; switched off and on, it and your section are there, in MINE
 *   the sounds     the PRESETS knob: the reference's three sounds, D'OH, HA-HA (no more); D'OH at two pitches
 *   the look       the SIMPSONS palette, the splash, the TRACKS screen with REF / MINE, the CLOUDS visualiser
 * Screens to DIR/simpsons-*.ppm. Run by tests/run_tests.sh. */
#include "editor_host.c"

static int fails;
static void check(int ok, const char *what) { printf("simpsons: %-70s %s\n", what, ok ? "ok" : "FAIL"); fails += !ok; }
static const char *outdir = "build/host";
static void ppm(const char *name)
{
    char path[512];
    FILE *f;
    unsigned i;
    snprintf(path, sizeof path, "%s/simpsons-%s.ppm", outdir, name);
    if (!(f = fopen(path, "wb")))
        return;
    fprintf(f, "P6\n240 240\n255\n");
    for (i = 0; i < 240u * 240u; i++) {
        uint16_t p = swap16(screen[i]);
        uint8_t rgb[3] = {(uint8_t)((p >> 11) * 255 / 31), (uint8_t)(((p >> 5) & 63) * 255 / 63), (uint8_t)((p & 31) * 255 / 31)};
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}
static uint32_t BT(uint32_t b) { return 1u << panel.btn[b]; }
static void frames(uint32_t n) { while (n--) ui_frame(); }
static void press(uint32_t b) { edges_btn |= BT(b); fm1_in.buttons |= BT(b); ui_frame(); }
static void release(uint32_t b) { fm1_in.buttons &= ~BT(b); ui_frame(); }
static void tap(uint32_t b) { press(b); release(b); }
static void save_key(uint32_t white)        /* SAVE held, a white key (1..16), SAVE let go */
{
    press(B_SAVE);
    frames(24);
    fm1_in.notes |= 1u << key_of_white(white - 1u);
    frames(2);
    fm1_in.notes &= ~(1u << key_of_white(white - 1u));
    frames(2);
    release(B_SAVE);
    frames(4);
}

/* an object's bytes in flash, to compare: its length, and a hash */
static uint32_t obj_sig(uint32_t obj)
{
    static uint8_t b[ST_PAYLOAD_MAX];
    int n = st_load(obj, b, sizeof b);
    return n < 0 ? 0xFFFFFFFFu : proj_hash(b, (uint32_t)n) ^ (uint32_t)n;
}
static uint32_t mine_sig(void)
{
    uint32_t k, h = obj_sig(OBJ_AUTOSAVE);
    for (k = 0; k < 4u; k++)
        h = h * 31u + obj_sig(OBJ_PROJECT0 + k);
    return h;
}

int main(int argc, char **argv)
{
    uint32_t i, n, sig, played;
    if (argc > 1)
        outdir = argv[1];
    harness_init();
    settings.palette = PALETTE_SIMPSONS;
    palette_set(settings.palette);
    sloop_splash();
    ppm("splash");
    frames(30);

    /* ---- first boot: the reference */
    ref_first_boot();
    frames(10);
    check(ref_on == 1u, "first boot, nothing saved: in the reference");
    check(proj_ok(&proj_slot[0]) && proj_ok(&proj_slot[1]) && proj_ok(&proj_slot[2]) && !proj_ok(&proj_slot[3]),
          "sections A, B, C built; D empty");
    check(arrangement.count == 4u && arrangement.entry[0].scene == 0u && arrangement.entry[1].scene == 1u &&
              arrangement.entry[2].scene == 0u && arrangement.entry[3].scene == 2u && arrangement_enabled,
          "the song: A B A C, song mode on");
    check(arrangement.entry[0].bars == 3u && arrangement.entry[1].bars == 4u && arrangement.entry[3].bars == 1u,
          "the bars: A 3, B 4, C 1");
    ppm("reference");

    /* ---- the score, as SLOOP steps */
    {
        const proj_trk_t *m = &proj_slot[0].t[0];
        check(m->step[0].time == ST_NOTE && m->step[0].n == 1u && m->step[0].note[0] == 60u && m->step[1].time == ST_TIE,
              "A: the tune starts on C4, an eighth (a note, then a TIE)");
        check(m->step[2].note[0] == 64u && m->step[4].note[0] == 66u && m->step[6].note[0] == 69u,
              "A: then E4, F#4, A4 (the climb)");
        check(pt_get(m, P_SLEN) == 48 && pt_get(m, P_SDIV) == REF_DIV, "A: 48 steps of a sixteenth");
        check(pt_get(&proj_slot[1].t[0], P_SLEN) == 64 && pt_get(&proj_slot[2].t[0], P_SLEN) == 16, "B: 64 steps, C: 16");
        check(proj_slot[0].t[2].step[0].n == 3u && proj_slot[0].t[3].dstep[0].on[0] != 0u,
              "A: a three-note chord on track 3, drums on track 4");
        check(str_eq(ENGINES[proj_slot[0].t[0].engine % NENGINES]->presets[proj_slot[0].t[0].preset].name, "BRASS SECT"),
              "track 1 plays BRASS SECT");
        check(proj_slot[0].g[G_BPM] == REF_BPM, "160 BPM");
    }

    /* ---- the sounds: the PRESETS list is the short one, and D'OH is an instrument (the sample at every pitch) */
    {
        static const char *const WANT[] = {"BRASS SECT", "BASS GTR", "JAZZ ORGAN", "D'OH", "HA-HA"};
        uint32_t total, k, e, ok = 1, j;
        int32_t peak60, peak72;
        uint32_t zc60 = 0, zc72 = 0;
        static int32_t o[CTL * 2];
        song.sel = 0;
        preset_pos(&total);
        ok = total == 5u + up_count();
        for (j = 0; j < 5u; j++) {
            e = preset_at(j, &k);
            ok &= e < NENGINES && str_eq(ENGINES[e]->presets[k].name, WANT[j]);
        }
        check(ok, "PRESETS: BRASS SECT, BASS GTR, JAZZ ORGAN, D'OH, HA-HA, and nothing else");
        e = preset_at(3, &k);                         /* D'OH on track 1 */
        set_engine_of(&trk[0], e);
        apply_preset_to(&trk[0], k);
        trk[0].engine = trk[0].eng_req;
        check(str_eq(ENGINES[trk[0].eng_req]->presets[trk[0].preset].name, "D'OH"), "D'OH loaded on track 1");
        for (j = 0; j < 400u; j++)                    /* (the old sound's fade, as a player waits a moment) */
            mix_block(o, CTL);
        {                                             /* C3, C4 (as recorded), C5: the same length, the pitch moves */
            static const uint32_t NOTE[3] = {48u, 60u, 72u};
            uint32_t len[3], zc[3];
            int32_t pk[3];
            for (j = 0; j < 3u; j++) {
                uint32_t q, i, last = 0;
                int32_t prev = 0;
                char fn[256];
                FILE *f;
                snprintf(fn, sizeof fn, "%s/doh_%u.raw", argc > 1 ? argv[1] : ".", NOTE[j]);
                f = fopen(fn, "wb");                  /* (to listen: sox -r 44100 -e signed -b 32 -c 2 doh_60.raw x.wav) */
                pk[j] = 0;
                zc[j] = 0;
                trk_note_on(&trk[0], NOTE[j], 110u);
                for (q = 0; q < 1400u; q++) {        /* ~2 s held: longer than the clip (0.64 s) */
                    mix_block(o, CTL);
                    if (f)
                        fwrite(o, sizeof o[0], CTL * 2u, f);
                    for (i = 0; i < CTL; i++) {
                        int32_t v = o[2u * i];
                        if (v > pk[j]) pk[j] = v;
                        if (-v > pk[j]) pk[j] = -v;
                        if (v >= 600 || v <= -600)
                            last = q;
                        if (q < 300u) {
                            if (prev < -200 && v >= 200) zc[j]++;
                            if (v >= 200 || v <= -200) prev = v;
                        }
                    }
                }
                if (f)
                    fclose(f);
                trk_note_off(&trk[0], NOTE[j]);
                for (q = 0; q < 400u; q++)
                    mix_block(o, CTL);
                len[j] = last * CTL * 1000u / 44100u;
            }
            peak60 = pk[1], peak72 = pk[2], zc60 = zc[1], zc72 = zc[2];
            check(peak60 > 2000 && peak72 > 2000 && pk[0] > 2000, "D'OH sounds on C3, C4 and C5");
            check(zc72 * 4u > zc60 * 5u && zc60 * 4u > zc[0] * 5u, "C5 plays it higher than C4, C4 than C3");
            check(len[0] > 450u && len[0] < 800u && len[1] > 450u && len[1] < 800u && len[2] > 450u && len[2] < 800u,
                  "D'OH lasts its own length (0.64 s) on every key");
            printf("simpsons: (D'OH: C3/C4/C5 %u/%u/%u ms, peaks %d/%d/%d, crossings %u/%u/%u)\n", len[0], len[1], len[2],
                   pk[0], pk[1], pk[2], zc[0], zc[1], zc[2]);
        }
        section_load(0);                              /* (the reference's section A back) */
        frames(10);
    }

    /* ---- it plays: the whole song, then stops */
    sig = mine_sig();
    audio_peak = 0;
    audio_bad = 0;
    tap(B_PLAY);
    frames(5);
    check(song.playing && arrangement_clock.running, "PLAY: the song plays");
    played = 0;
    for (i = 0; i < 1400u && song.playing; i++) {   /* 11 bars at 160 BPM: 16.5 s, about 1030 frames */
        ui_frame();
        played++;
        if (i == 200u)
            go_home();
        if (i == 300u) {
            ui.force = 1;
            ppm("tracks");
            vis_style = 11;                           /* CLOUDS */
            tap(B_HOME);
        }
        if (i == 480u)
            ppm("clouds");
    }
    check(!song.playing && played > 900u && played < 1300u, "it ends by itself after the 11 bars");
    check(audio_peak > 3000 && !audio_bad, "it sounds, and never clips");
    check(str_eq(VIS_NAME[11], "CLOUDS") && str_eq(PALETTES[PALETTE_SIMPSONS].name, "SIMPSONS"),
          "the CLOUDS visualiser, the SIMPSONS palette");
    tap(B_HOME);                                      /* (the visualiser closed) */
    frames(200);                                      /* (idle: autosave and the section flush would run) */

    /* ---- locked: nothing of it reaches the flash */
    project_save(0);
    project_erase(1);
    arrangement_save();
    save_key(6);                                      /* SAVE + key 6: store into B */
    frames(400);
    check(mine_sig() == sig, "saves, an erase, SAVE + key 6, idle time: nothing written to your sections");
    {   /* every other save: a sound into a user preset slot (SAVE > USER), its erase, the FM6 bank, the editor's writes */
        uint32_t u0 = obj_sig(OBJ_UPRESET0), u1 = obj_sig(OBJ_UPRESET0 + 1u), f6 = obj_sig(OBJ_FM6BANK);
        uint8_t pk[FM6_PACKED];
        memset(pk, 0, sizeof pk);
        up_ui(2, 0);                                  /* SAVE > USER > SAVE into slot 1 */
        up_ui(1, 0);                                  /* .. ERASE */
        check(up_store(5, "MY LEAD") != 0 && fm6_bank_put(0, pk) != 0 && ed_flash_busy(),
              "in the reference: a sound save, an FM6 patch, the editor's writes: refused");
        frames(400);
        check(obj_sig(OBJ_UPRESET0) == u0 && obj_sig(OBJ_UPRESET0 + 1u) == u1 && obj_sig(OBJ_FM6BANK) == f6 &&
                  mine_sig() == sig,
              "and nothing of them in flash");
        project_load(3);                              /* (slot D: empty in the reference; never one of yours) */
        check(!proj_ok(&proj_slot[3]), "a section load in the reference never fetches one of yours");
    }
    check(proj_slot[1].t[0].step[0].note[0] == 59u, "B is still the reference's (B3)");

    /* ---- your song: SAVE + key 9 */
    save_key(9);
    frames(10);
    check(ref_on == 0u, "SAVE + key 9: your song");
    check(!proj_ok(&proj_slot[0]) && !proj_ok(&proj_slot[1]), "your sections: none yet");
    ppm("mine");
    /* make a section of your own: a note on step 1 of track 1, stored as A */
    fm1_irq_off();
    memset(&trk[0].step[0], 0, sizeof trk[0].step[0]);
    trk[0].step[0].time = ST_NOTE;
    trk[0].step[0].n = 1;
    trk[0].step[0].note[0] = 72;
    fm1_irq_on();
    save_key(5);                                      /* SAVE + key 5: store A */
    frames(400);                                      /* (written when quiet) */
    check(proj_ok(&proj_slot[0]) && proj_slot[0].t[0].step[0].note[0] == 72u, "your section A: your note (C5)");
    n = (uint32_t)st_load(OBJ_PROJECT0, &proj_tmp, sizeof proj_tmp);
    check(n == sizeof(project_t) && proj_tmp.v6.t[0].step[0].note[0] == 72u, "and it is in flash");

    /* back to the reference and back again: yours as it was */
    save_key(9);
    frames(10);
    check(ref_on == 1u && proj_slot[0].t[0].step[0].note[0] == 60u, "SAVE + key 9 again: the reference, as built");
    check(trk[0].step[0].note[0] == 60u, "its working loop is section A");
    fm1_irq_off();
    trk[0].step[0].note[0] = 61;                     /* an edit in the reference: forgotten */
    fm1_irq_on();
    save_key(9);
    frames(10);
    check(ref_on == 0u && proj_slot[0].t[0].step[0].note[0] == 72u, "and back: your section A as you left it");
    save_key(9);
    frames(10);
    check(ref_on == 1u && trk[0].step[0].note[0] == 60u, "an edit in the reference is not kept");

    /* ---- a warm reset while the reference is loaded: the slots (.noinit) held it; yours come back */
    persist_boot();
    check(ref_on == 0u && proj_ok(&proj_slot[0]) && proj_slot[0].t[0].step[0].note[0] == 72u && !proj_ok(&proj_slot[1]),
          "a reset in the reference: your sections from flash, not the reference");
    n = (uint32_t)st_load(OBJ_PROJECT0 + 1u, &proj_tmp, sizeof proj_tmp);
    check(n == 0u || (int)n < 0, "and the reference never reached your section B in flash");
    ui.force = 1;
    frames(4);

    /* ---- an update (or UBOOT) while the reference is loaded, then a firmware that knows nothing of it (SLOOP) boots:
     * the slots were emptied before the reset, so it reads your sections from flash, and writes nothing of the reference */
    save_key(9);
    frames(10);
    check(ref_on == 1u, "the reference again");
    persist_flush_now();                              /* (main.c: before an update's reset) */
    check(!proj_ok(&proj_slot[0]) && !proj_ok(&proj_slot[1]) && !proj_ok(&proj_slot[2]),
          "before an intentional reset in the reference: the slots in RAM are empty");
    ref_noinit = 0;                                   /* (as a firmware without ref_boot sees it) */
    sig = mine_sig();
    persist_boot();
    frames(400);
    check(proj_ok(&proj_slot[0]) && proj_slot[0].t[0].step[0].note[0] == 72u && !proj_ok(&proj_slot[1]) &&
              mine_sig() == sig,
          "the next firmware: your section A from flash, nothing of the reference written");

    /* ---- another sitting: an edit in your working loop, the autosave, the FM-1 switched off and on */
    check(ref_on == 0u, "in your song");
    fm1_irq_off();
    memset(&trk[1].step[3], 0, sizeof trk[1].step[3]);
    trk[1].step[3].time = ST_NOTE;
    trk[1].step[3].n = 1;
    trk[1].step[3].note[0] = 65;                      /* F4 on step 4 of track 2 */
    fm1_irq_on();
    frames(1500);                                     /* stopped, untouched: 24 s (AUTOSAVE_IDLE, AUTOSAVE_GAP) */
    n = (uint32_t)st_load(OBJ_AUTOSAVE, &proj_tmp, sizeof proj_tmp);
    check(n == sizeof(project_t) && proj_tmp.v6.t[1].step[3].note[0] == 65u, "the edit autosaved to flash");
    memset(proj_slot, 0xA5, sizeof proj_slot);        /* switched off: what survives a reset is garbage after a power-off */
    ref_noinit = 0xA5A5A5A5u;
    fm1_irq_off();
    memset(trk[1].step, 0, sizeof trk[1].step);
    fm1_irq_on();
    persist_boot();                                   /* power-on, as main.c: the settings and slots, the working project */
    autosave_resume();
    ref_first_boot();                                 /* (yours is saved: it stays in your song) */
    frames(10);
    check(ref_on == 0u && trk[1].step[3].note[0] == 65u, "switched off and on: your working loop as you left it, in MINE");
    check(proj_ok(&proj_slot[0]) && proj_slot[0].t[0].step[0].note[0] == 72u, "and your section A");

    printf(fails ? "simpsons: FAILED (%d)\n" : "simpsons: all ok\n", fails);
    return fails != 0;
}
