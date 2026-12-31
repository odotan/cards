/* safe_test.c: main/safe.c on two slots, with the bootloader's rules: a version put on is NEW, then on trial, and one that stops while on trial is left for the other */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "version.h"

const char *cur;

#include "safe.c"
static struct { char k[16]; int v; } kv[200]; static int kn; static bool plain_;
int setting_int(const char *k, int d) { for (int i = 0; i < kn; i++) if (!strcmp(kv[i].k, k)) return kv[i].v; return d; }
void setting_save_int(const char *k, int v) { if (plain_) return; for (int i = 0; i < kn; i++) if (!strcmp(kv[i].k, k)) { kv[i].v = v; return; } strcpy(kv[kn].k, k); kv[kn++].v = v; }
void setting_erase(const char *k) { if (plain_) return; for (int i = 0; i < kn; i++) if (!strcmp(kv[i].k, k)) { kv[i] = kv[--kn]; return; } }
void settings_plain(bool on) { plain_ = on; }
enum { VALID, NEW, TRIAL, ABORTED }; static struct { const char *v; bool whole; int state, seq; } sl[2]; static int run_ = 0; static bool fell_; static jmp_buf out; static const esp_partition_t P[2] = { { 0x10000, 0x600000, 0 }, { 0x610000, 0x600000, 1 } };
const esp_partition_t *esp_ota_get_running_partition(void) { return &P[run_]; } const esp_partition_t *esp_ota_get_next_update_partition(const esp_partition_t *p) { return &P[!run_]; }
esp_err_t esp_ota_get_partition_description(const esp_partition_t *p, esp_app_desc_t *d) { if (!sl[p->k].v) return 1; strcpy(d->version, sl[p->k].v); strcpy(d->project_name, "puck"); return 0; }
esp_err_t esp_image_verify(int m, const esp_partition_pos_t *a, esp_image_metadata_t *o) { return !sl[a->offset != 0x10000].whole; }
esp_err_t esp_ota_set_boot_partition(const esp_partition_t *p) { if (!sl[p->k].whole) return 1; sl[p->k].seq = sl[!p->k].seq + 1; sl[p->k].state = NEW; return 0; }
esp_err_t esp_ota_mark_app_valid_cancel_rollback(void) { sl[run_].state = VALID; return 0; } void esp_restart(void) { fell_ = false; longjmp(out, 1); } bool crash_was(void) { return fell_; }
static void boot(void) { for (int i = 0; i < 2; i++) if (sl[i].state == TRIAL) sl[i].state = ABORTED; int k = sl[0].seq > sl[1].seq ? 0 : 1; if (sl[k].state == ABORTED || !sl[k].v) k = !k; if (sl[k].state == NEW) sl[k].state = TRIAL; run_ = k; cur = sl[k].v; asks = false; plain_ = false; hour = 0; }
/* one start: what it does; ends by a crash after s seconds, or is left on (s < 0: a power cut after -s) */
static bool early; static int start_(int s) {
    volatile int went = 0; if (setjmp(out)) went++; boot(); const bool old = release_number(cur) < 10010620; if (!old) safe_start(); const bool a = !old && asks; const int len = abs(s);
    printf("   %s%s falls %d%s", went ? "(back) " : "", cur, setting_int("falls", 0), a ? " ASKS" : ""); if (!old && safe_left()) printf(" page: left %d", safe_left());
    if (early && went) { early = false; printf(" -> crash at once\n"); fell_ = true; return start_(s); }
    if (setting_int("ver_ok", 0) == release_number(cur)) esp_ota_mark_app_valid_cancel_rollback(); if (len > 8) { esp_ota_mark_app_valid_cancel_rollback(); if (!a) setting_save_int("ver_ok", (int)release_number(cur)); if (!a && setting_int("upd_tried", 0) == release_number(cur)) { setting_save_int("upd_times", 0); setting_save_int("upd_tried", 0); } }
    if (!old) for (uint32_t t = 0; t < (uint32_t)len * 1000u; t += 10000) safe_poll(t); printf(" -> %s after %d s\n", s > 0 ? "crash" : "power off", len); fell_ = s > 0; return a ? 2 : went;
}
static void put(const char *v) { const int k = !run_; sl[k].v = v; sl[k].whole = true; setting_save_int("upd_tried", (int)release_number(v)); setting_save_int("upd_times", 1); esp_ota_set_boot_partition(&P[k]); fell_ = false; }
static int bad; static void ok(const char *w, bool q) { if (!q) bad++; printf("%s %s\n", q ? "ok  " : "BAD ", w); }
static void anew(const char *a) { kn = 0; memset(sl, 0, sizeof sl); sl[0].v = a; sl[0].whole = true; sl[0].seq = 1; run_ = 0; fell_ = false; printf("--\n"); start_(-7200); }
int main(void) {
    anew("1.1.620"); put("1.1.621"); setting_save_int("w", 7); start_(60); start_(60); int r = start_(60); r = start_(-60); ok("three crashes go back", r == 1 && !strcmp(cur, "1.1.620") && safe_left() == 10010621); ok("the bad one is passed over", setting_int("upd_tried", 0) == 10010621 && setting_int("upd_times", 0) == 2 && setting_int("upd_skip", 0) == 10010621);
    safe_told(); start_(5); ok("still on the old one after an early crash", !strcmp(cur, "1.1.620")); start_(60); r = start_(60); r = start_(60); ok("the old one crashes too: it asks, and doesn't change over", r == 2 && !strcmp(cur, "1.1.620"));
    if (!setjmp(out)) safe_answer(false); r = start_(60); ok("not now: it starts as ever", r == 0); r = start_(60); ok("and asks after the next crash", r == 2); if (!setjmp(out)) safe_answer(true); ok("reset: what isn't a setting stays", setting_int("w", 0) == 7 && setting_int("ver_ok", 0)); r = start_(-60); ok("then it starts", !r && !setting_int("falls", 0));
    put("1.1.622"); r = start_(-900); ok("the next version comes", !strcmp(cur, "1.1.622") && !safe_left());
    anew("1.1.620"); put("1.1.621"); start_(60); start_(60); start_(-60); r = start_(60); r = start_(-60); ok("a power cut between doesn't clear the count", r == 1);
    anew("1.1.620"); put("1.1.621"); start_(60); start_(60); start_(700); start_(60); r = start_(60); ok("ten good minutes do", !r && !strcmp(cur, "1.1.621"));
    anew("1.1.620"); put("1.1.621"); start_(-90000); start_(60); start_(60); start_(60); r = start_(60); ok("after a day it isn't the version: it asks", r == 2 && !strcmp(cur, "1.1.621"));
    anew("1.1.620"); sl[1].v = "1.1.621"; start_(60); start_(60); start_(60); r = start_(60); ok("a half loaded one, or a newer one, is no way back", r == 2);
    anew("1.1.619"); put("1.1.620"); start_(60); start_(60); start_(60); r = start_(60); ok("back to one that doesn't know of it", r == 1 && !strcmp(cur, "1.1.619")); put("1.1.620"); start_(60); start_(60); start_(60); r = start_(-60); ok("put on by hand again: a new chance, and back again", !strcmp(cur, "1.1.619"));
    anew("1.1.619"); put("1.1.620"); start_(60); start_(60); start_(60); early = true; r = start_(60); ok("the old one stops on trial: no going round", r == 2 && !strcmp(cur, "1.1.620"));
    anew("1.1.620"); put("1.1.621"); setting_save_int("seed_form", 0); start_(60); start_(60); start_(60); r = start_(60); ok("seeds written another way: no way back", r == 2); printf("%d bad\n", bad); return bad;
}
