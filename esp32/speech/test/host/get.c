/* get.c: main/speech_get.c with a flash of its own: every byte lands in its place, nothing else is touched, and only what is whole is started. make get, in esp32/speech/test/host */
#include "main/speech_get.c"
static uint8_t flash[1 << 24], was[1 << 24]; static esp_partition_t other; static int bad, boots, starts, fetched; static bool cut, spoil; static newer_t nw; static volatile bool stop;
static void is(bool ok, const char *w) { if (!ok) { bad++; printf("BAD %s\n", w); } }
static bool ours(uint32_t a, uint32_t n) { return (a >= other.address && a + n <= other.address + 0x600000) || (a >= 0xC20000 && a + n <= 0x1000000); }
int xTaskCreatePinnedToCore(void (*f)(void *), const char *n, int s, void *a, int p, void *h, int c) { f(a); return pdPASS; }
int esp_flash_read(void *c, void *b, uint32_t a, uint32_t n) { memcpy(b, flash + a, n); return 0; }
int esp_flash_erase_region(void *c, uint32_t a, uint32_t n) { is(ours(a, n) && a % 4096 == 0, "erases only its own"); memset(flash + a, 0xff, n); return 0; }
int esp_flash_write(void *c, const void *b, uint32_t a, uint32_t n) { is(ours(a, n), "writes only its own"); for (uint32_t i = 0; i < n; i++) { if (flash[a + i] != 0xff) { is(false, "writes only where it erased"); break; } flash[a + i] = ((const uint8_t *)b)[i]; } return 0; }
const esp_partition_t *esp_ota_get_next_update_partition(void *x) { return &other; } int esp_ota_set_boot_partition(const esp_partition_t *p) { boots++; return 0; } void esp_restart(void) { starts++; } void setting_save_int(const char *k, int v) {}
const newer_t *newer(void) { return &nw; } bool newer_online(void) { return false; } bool newer_start(int how) { speech_line(&stop); return true; }
const char *newer_fetch(const char *file, int size, int piece, bool (*take)(const uint8_t *b, int at, int n, void *arg), void *arg) {
    char p[200]; snprintf(p, sizeof p, "../../../release/%s", file); FILE *f = fopen(p, "rb"); if (!f) return "no file"; static uint8_t b[4096]; fetched++; for (int at = 0; at < size; at += piece) { const int n = fread(b, 1, size - at < piece ? size - at : piece, f); if (cut && at > size / 2) { fclose(f); stop = true; return "cut"; } if (spoil && at == 40960) b[7] ^= 1; if (!take(b, at, n, arg)) { fclose(f); return "write"; } } fclose(f); return NULL;
}
static bool lies(uint32_t a, const char *file, uint32_t from, uint32_t n) { FILE *f = fopen(file, "rb"); fseek(f, from, SEEK_SET); uint8_t *b = malloc(n); const bool ok = fread(b, 1, n, f) == n && !memcmp(flash + a, b, n); free(b); fclose(f); return ok; }
int main(void) {
    for (int s = 0; s < 2; s++) {
        other.address = s ? 0x10000 : 0x610000; for (int i = 0; i < 1 << 24; i++) flash[i] = (uint8_t)(i * 7 >> 3); memcpy(was, flash, sizeof was); memset(&st, 0, sizeof st); memset(here, 0, sizeof here); fetched = boots = starts = 0; stop = cut = spoil = false;
        is(speech_look() && st.state == SPEECH_AWAY, "nothing there"); is(!speech_go(), "doesn't start"); is(speech_load() && st.state == SPEECH_THERE && fetched == 3, "gets three"); is(st.got == st.total && st.total == SPEECH_PROGRAM_SIZE + SPEECH_MODEL_SIZE + SPEECH_LM_SIZE, "counts to the end");
        for (uint32_t i = 0; i < 1 << 24; i++) if (flash[i] != was[i] && !ours(i, 1)) { is(false, "something else changed"); break; }
        is(lies(other.address, "../../../release/speech/jonemo-speech-1.bin", 0, SPEECH_PROGRAM_SIZE), "program"); is(lies(other.address + PLACE_MODEL, "../../../release/speech/oido_v2a.tnm", 0, PLACE_FIRST), "model, first"); is(lies(PLACE_REST, "../../../release/speech/oido_v2a.tnm", PLACE_FIRST, PLACE_MODEL_SIZE - PLACE_FIRST), "model, rest"); is(lies(PLACE_REST + PLACE_LM, "../../../release/speech/oido_v2.tlm", 0, PLACE_LM_SIZE), "language model");
        is(speech_go() && boots == 1 && starts == 1, "starts"); st.state = SPEECH_THERE; flash[other.address + 500] ^= 1; is(speech_go() && boots == 1 && st.state == SPEECH_AWAY, "one wrong bit: doesn't start"); fetched = 0; is(speech_load() && fetched == 1 && st.state == SPEECH_THERE, "gets only that one again");
        memset(flash + other.address, 0x55, 0x330000); is(speech_look() && st.state == SPEECH_AWAY, "a new version lay over it"); fetched = 0; cut = true; is(speech_load() && st.state == SPEECH_IDLE, "stopped"); cut = stop = false; speech_look(); fetched = 0; is(speech_load() && fetched == 2 && st.state == SPEECH_THERE, "gets the two");
        flash[PLACE_REST + 9] ^= 4; speech_look(); spoil = true; speech_load(); is(st.state == SPEECH_FAILED, "one bit wrong on the way"); spoil = false; nw.state = NEWER_READY; st.state = SPEECH_AWAY; is(!speech_load(), "not over a new version that waits"); nw.state = 0;
    }
    printf("%d BAD\n", bad); return bad != 0;
}
