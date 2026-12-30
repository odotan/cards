/* get.c: main/speech_get.c with a flash of its own: every byte lands where hear.c looks for it, nothing else is touched, neither Jonemo's own program nor what is kept, and only what is whole counts. make get */
#include "main/speech_get.c"
static uint8_t flash[1 << 24], was[1 << 24], file[2][8 << 20]; static int bad, fetched, kept, open_, guarded = 1; static bool cut, spoil, unmarks, dies; static newer_t nw; static volatile bool stop; void *esp_flash_default_chip; long release_number(const char *v) { return 1001555; }
static void is(bool ok, const char *w) { if (!ok) { bad++; printf("BAD %s\n", w); } }
static bool free_place(uint32_t a, uint32_t n) { return (a >= 0x3B0000 && a + n <= 0x610000) || (a >= 0x9B0000 && a + n <= 0xC10000) || (a >= 0xC20000 && a + n <= 0x1000000) || (unmarks && a == 0x3AF000 && n == 4096); }   /* in numbers, as partitions.csv has them, with 0x3A0000 for Jonemo in each slot */
void esp_flash_set_dangerous_write_protection(void *c, bool on) { guarded = on; }
int xTaskCreatePinnedToCore(void (*f)(void *), const char *n, int s, void *a, int p, void *h, int c) { f(a); return pdPASS; }
int esp_flash_read(void *c, void *b, uint32_t a, uint32_t n) { memcpy(b, flash + a, n); return 0; }
int esp_flash_erase_region(void *c, uint32_t a, uint32_t n) { is(!guarded, "guard"); is(free_place(a, n) && a % 4096 == 0, "erases only its own"); memset(flash + a, 0xff, n); if (dies && a >= 0xD00000) stop = true; return 0; }
int esp_flash_write(void *c, const void *b, uint32_t a, uint32_t n) { is(free_place(a, n), "writes only its own"); for (uint32_t i = 0; i < n; i++) { if (flash[a + i] != 0xff) { is(false, "writes only where it erased"); break; } flash[a + i] = ((const uint8_t *)b)[i]; } return 0; }
void setting_save_int(const char *k, int v) { kept = v; } int setting_int(const char *k, int v) { return kept; }
const newer_t *newer(void) { return &nw; } bool newer_online(void) { return false; } bool newer_start(int how) { if (speech_packed()) speech_unpack(&stop); else speech_line(&stop); return true; }
const char *newer_fetch(const char *name, int size, int from, int to, bool (*take)(const uint8_t *b, int at, int n, void *arg), void *arg, volatile int *got) {
    const uint8_t *f = file[strstr(name, ".tlm") != NULL]; static uint8_t b[65536]; enum { piece = 65536 }; const int was_got = *got; fetched++;
    for (int at = from; at < to; at += piece) { const int n = to - at < piece ? to - at : piece; memcpy(b, f + at, n); if (cut && at > (from + to) / 2) { stop = true; return "cut"; } *got = was_got + at - from + n; if (spoil && at - from == 65536) b[7] ^= 1; if (!take(b, at - from, n, arg)) { is(false, "takes all"); return "no"; } is(guarded, "guarded in between"); } return NULL;
}
static void load(int k, const char *p, uint32_t n) { FILE *f = fopen(p, "rb"); is(f && fread(file[k], 1, 8 << 20, f) == n, p); if (f) fclose(f); }
/* one file for the cable (tools/speech_pack.py): over a puck that is in use, and not a byte is fetched */
static int packed(const char *p) {
    static uint8_t f[0xC10000]; FILE *o = fopen(p, "rb"); is(o && fread(f, 1, sizeof f, o) == sizeof f && fgetc(o) == EOF, "ends before the settings"); if (o) fclose(o); for (int i = 0; i < 1 << 24; i++) flash[i] = (uint8_t)(i * 7 >> 3); memcpy(flash, f, sizeof f); memcpy(was, flash, sizeof was); unmarks = true;
    is(speech_packed() && !speech_there(), "packed"); speech_look(); is(st.state == SPEECH_AWAY && here[0] && here[1] && !here[2] && !here[3], "half of it in place"); dies = true; speech_load(); is(st.state == SPEECH_IDLE && speech_packed() && !speech_there(), "cut in the middle"); dies = stop = false; is(guarded, "guard after the cut");
    speech_look(); is(speech_load() && st.state == SPEECH_THERE && speech_there() && !speech_packed() && st.got == st.total, "all of it"); is(!fetched, "nothing fetched"); bool same = true; for (uint32_t i = 0; i < SPEECH_MODEL_SIZE; i++) same &= flash[speech_at(SPEECH_MODEL_AT + i)] == file[0][i]; for (uint32_t i = 0; i < SPEECH_LM_SIZE; i++) same &= flash[speech_at(SPEECH_LM_AT + i)] == file[1][i]; is(same, "every byte in its place");
    is(!memcmp(flash, was, 0x3AF000), "Jonemo untouched"); is(!memcmp(flash + 0xC10000, was + 0xC10000, 0x10000), "settings and seed untouched"); st.state = SPEECH_IDLE; is(speech_there(), "known after a restart"); printf("%d BAD\n", bad); return bad != 0;
}
int main(int c, char **v) {
    load(0, "../../../release/speech/oido_v2a.tnm", SPEECH_MODEL_SIZE); load(1, "../../../release/speech/oido_v2.tlm", SPEECH_LM_SIZE); for (int i = 0; i < 1 << 24; i++) flash[i] = (uint8_t)(i * 7 >> 3); memcpy(was, flash, sizeof was);
    if (c > 1) return packed(v[1]);
    is(!speech_there(), "not there"); is(speech_look() && st.state == SPEECH_AWAY && speech_missing() == SPEECH_MODEL_SIZE + SPEECH_LM_SIZE, "nothing there"); is(speech_load() && st.state == SPEECH_THERE && fetched == SPEECH_PARTS && speech_there(), "gets all"); is(st.got == st.total && st.total == SPEECH_MODEL_SIZE + SPEECH_LM_SIZE, "counts to the end");
    for (uint32_t i = 0; i < 1 << 24; i++) if (flash[i] != was[i] && !free_place(i, 1)) { is(false, "something else changed"); break; }
    bool same = true; for (uint32_t i = 0; i < SPEECH_MODEL_SIZE; i++) same &= flash[speech_at(SPEECH_MODEL_AT + i)] == file[0][i]; for (uint32_t i = 0; i < SPEECH_LM_SIZE; i++) same &= flash[speech_at(SPEECH_LM_AT + i)] == file[1][i]; is(same, "every byte in its place");
    st.state = SPEECH_IDLE; is(speech_there(), "known after a restart"); kept--; is(!speech_there(), "a new version looks for itself"); is(speech_look() && st.state == SPEECH_THERE && speech_there(), "and finds it");
    for (int f = 0; f < SPEECH_PARTS; f++) { flash[speech_at(SPEECH_FILES[f].at + 5000)] ^= 4; is(speech_look() && st.state == SPEECH_AWAY && !kept && speech_missing() == (int)parts(f), "one wrong bit"); fetched = 0; is(speech_load() && fetched == 1 && st.state == SPEECH_THERE, "gets only that part again"); }
    flash[speech_at(9)] ^= 4; speech_look(); cut = true; is(speech_load() && st.state == SPEECH_IDLE && !speech_there(), "stopped"); cut = stop = false; flash[speech_at(9)] ^= 4; speech_look(); spoil = true; speech_load(); is(st.state == SPEECH_FAILED && !speech_there(), "one bit wrong on the way"); spoil = false;
    nw.state = NEWER_READY; st.state = SPEECH_AWAY; is(!speech_load(), "not beside a new version that waits"); nw.state = 0; is(speech_load() && st.state == SPEECH_THERE, "and there again"); for (uint32_t i = 0; i < 1 << 24; i++) if (flash[i] != was[i] && !free_place(i, 1)) { is(false, "something else changed later"); break; }
    is(!ours(0x3AF000, 4096) && !ours(0xC10000, 4096) && !ours(0x60F000, 8192) && ours(0x3B0000, 4096), "its borders"); printf("%d BAD\n", bad); return bad != 0;
}
