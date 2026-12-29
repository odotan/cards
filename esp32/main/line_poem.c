/*
 * line_poem.c - writes a poem for the fellow who is one line, the same way as the app's js/line-poem.js.
 *
 * A plan from shared/line-story.js chooses how the story ends and what has to come before that; this puts its names into the wording, and
 * throws a poem out that does not scan, or whose last lines rest on something that was not shown before. It uses numbers of its own:
 * nothing here comes from a phrase, a key or a seed, nothing goes there, and no poem of the user's is ever read.
 */
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "line_in.h"
#include "words_data.h"
#include "line_data.h"

line_val line_pick(line_val l) { const real r = (real)(line_random(0) >> 8) / 16777216; const int n = vm_len(l), i = (int)FLOOR(r * (real)n); return vm_at(l, i < n ? i : n - 1); }
static int choose(int n) { const int i = (int)FLOOR((real)(line_random(0) >> 8) / 16777216 * (real)n); return i < n ? i : n - 1; }
static bool vowel(char c, bool y) { return strchr(y ? "aeiouy" : "aeiou", tolower((unsigned char)c)) && c; }
static bool has_word(const char *in, const char *w) { const size_t n = strlen(w); for (const char *p = in; (p = strstr(p, w)); p++) if ((p == in || !(isalnum((unsigned char)p[-1]) || p[-1] == '_')) && !(isalnum((unsigned char)p[n]) || p[n] == '_')) return true; return false; }
static void capital(char *s) { if (*s == '\'' || *s == '"') s++; if (*s >= 'a' && *s <= 'z') *s -= 32; }

#define ROW 400                                             /* a couplet while its names go in */
static bool put_text(char *o, const char *s) { const size_t n = strlen(o), m = strlen(s); if (n + m >= ROW) { line_break("couplet"); return false; } memcpy(o + n, s, m + 1); return true; }
static bool fill(char *o, const char *s) {                  /* {x}: the name; {a x}: with a or an; a capital in the brackets gives a capital */
    static const char *const weather[] = { "sun", W_LINE_ITS_SUNNY, "rain", W_LINE_ITS_RAINING, "snow", W_LINE_ITS_SNOWING, "moon", W_LINE_ITS_NIGHT_TIME, "stars", W_LINE_ITS_STARRY, "cloud", W_LINE_ITS_CLOUDY, "wind", W_LINE_ITS_WINDY, "rainbow", W_LINE_ITS_LOVELY };
    *o = 0; while (*s) {
        if (*s != '{') { char c[2] = { *s++, 0 }; if (!put_text(o, c)) return false; continue; }
        const bool an = (s[1] == 'a' || s[1] == 'A') && s[2] == ' ', big = s[1] == 'A' && an; const char *k = s + (an ? 3 : 1), *e = strchr(k, '}'); if (!e) return false; const int n = (int)(e - k); s = e + 1;
        char key[16], text[160] = ""; if (n >= (int)sizeof key) return false; memcpy(key, k, (size_t)n); key[n] = 0; const bool cap = isupper((unsigned char)key[0]); const char *v = NULL;
        int at = vm_word_at(key, n); line_val q = at < 0 ? v_num(0) : vm_get(ln->cast, at); if (q.t != T_STR) { v_drop(q); key[0] = (char)tolower((unsigned char)key[0]); at = vm_word_at(key, n); q = at < 0 ? v_num(0) : vm_get(ln->cast, at); }
        if (!strcmp(key, "weathers")) { const line_val w = vm_get(ln->cast, S_sky); for (int i = 0; i < 16; i += 2) if (!strcmp(weather[i], vm_word(w.i))) v = weather[i + 1]; } else if (q.t == T_STR) v = vm_word(q.i); else v_drop(q);
        if (!v) { line_break("no word"); return false; }
        if (!strncmp(key, "why", 3)) { const char *const bar = strchr(v, '|'); snprintf(text, sizeof text, bar ? "'%.*s' %s" : "'%.*s'", bar ? (int)(bar - v) : (int)strlen(v), v, bar ? bar + 1 : ""); v = text; }
        else if (an) { const bool use = !strncmp(v, "one", 3) || !strncmp(v, "uni", 3) || !strncmp(v, "use", 3); snprintf(text, sizeof text, "%s%s", !strcmp(v, "cheese") ? "some " : vowel(*v, false) && !use ? "an " : "a ", v); v = text; }
        if (cap || big) { if (v != text) snprintf(text, sizeof text, "%s", v); capital(text); v = text; }
        if (!put_text(o, v)) return false;
    }
    return true;
}
static int beats(const char *s) {                           /* syllables, near enough */
    int sum = 0; for (;;) {
        char w[40]; int n = 0; for (; *s && *s != ' '; s++) if (isalpha((unsigned char)*s) && n < 39) w[n++] = (char)tolower((unsigned char)*s); w[n] = 0;
        char *const h = strstr(w, "hedgehog"); if (h) { memmove(h + 6, h + 8, strlen(h + 8) + 1); memcpy(h, "hejhog", 6); n -= 2; }
        const bool e = n && w[n - 1] == 'e', ed = n > 1 && !strcmp(w + n - 2, "ed"), es = n > 1 && !strcmp(w + n - 2, "es"); const int cut = e ? 1 : ed || es ? 2 : 0;
        if (cut && n - cut >= 2) { const char p = w[n - cut - 1]; bool before = false; for (int i = 0; i < n - cut - 1; i++) before |= vowel(w[i], true); if (before && !vowel(p, true) && !strchr(e ? "lr" : ed ? "dt" : "sxzc", p)) { n -= cut; w[n] = 0; } }
        int m = 0; for (int i = 0; i < n; i++) m += vowel(w[i], true) && (!i || !vowel(w[i - 1], true)); sum += m ? m : 1; if (!*s) return sum; s++;
    }
}
static bool write_(line_val plot) {
    const line_val all = vm_get(plot, S_beats); ln->nlines = 0;
    for (int b = 0; b < vm_len(all) && !ln->broken; b++) {
        const line_val beat = vm_at(all, b), name = vm_at(beat, 0); int ways[8], n = 0;
        for (int i = 1; i < vm_len(beat); i++) { const line_val w = vm_at(beat, i), l = w.t == T_STR ? w : vm_call(w, &ln->cast, 1); for (int k = 0; k < (l.t == T_STR ? 1 : vm_len(l)) && n < 8; k++) { const line_val s = l.t == T_STR ? l : vm_at(l, k); const char *t = vm_word(s.i); if (*t == '*') { const line_val c = vm_get(ln->cast, vm_word_at(t + 1, (int)strlen(t + 1))); ways[n++] = c.i; } else ways[n++] = s.i; } v_drop(l); }
        const int way = choose(n); char one[ROW], two[ROW]; const char *s = vm_word(ways[way]);
        const int had = name.i == S_one ? S_x : name.i == S_two ? S_b : name.i == S_three ? S_c : 0; if (had) { const line_val h = vm_get(ln->cast, had); const char *at; if (h.t == T_STR && h.i == S_cheese && (at = strstr(s, "had one"))) { snprintf(two, sizeof two, "%.*shad some%s", (int)(at - s), s, at + 7); s = two; } }
        if (!fill(one, s) || !fill(two, one)) return false;
        char *const half = strstr(two, " / "); if (!half) { line_break("one line"); return false; } *half = 0; const char *const part[2] = { two, half + 3 };
        for (int i = 0; i < 2; i++) { if (ln->nlines >= LINES || strlen(part[i]) >= TEXT) return false; line_text *const l = &ln->line[ln->nlines++]; strcpy(l->text, part[i]); if (!i && name.i != S_again) capital(l->text); char act[24]; snprintf(act, sizeof act, "%s%d", vm_word(name.i), i); l->act = (uint16_t)vm_word_at(act, (int)strlen(act)); l->way = (uint8_t)way; l->hold = (real).7 + (real)strlen(l->text) * (real).05; }
    }
    return !ln->broken;
}
static bool late(int k) { switch (ln->kind) { case S_hill: return k == S_more; case S_swap: return k == S_z || k == S_q; case S_hat: return k == S_a3 || k == S_p; case S_round: return k == S_a2 || k == S_a3; } return false; }
static bool said(int from, int to, const char *w) { for (int i = from; i < to; i++) { char t[TEXT]; int n = 0; for (const char *p = ln->line[i].text; *p; p++) t[n++] = (char)tolower((unsigned char)*p); t[n] = 0; if (has_word(t, w)) return true; } return false; }
static bool good(void) {                                    /* is what the end rests on in the beginning? does it scan? */
    static const uint16_t NAMES[] = { S_beast, S_food, S_more, S_had, S_x, S_o, S_b, S_p, S_c, S_q, S_z, S_t, S_a1, S_a2, S_a3, S_a4, S_t1, S_t2, S_t3, S_r }; const int n = ln->nlines;
    if (ln->kind != S_words && ln->kind != S_stack) for (size_t i = 0; i < sizeof NAMES / sizeof NAMES[0]; i++) { const line_val v = vm_get(ln->cast, NAMES[i]); if (v.t == T_STR && !late(NAMES[i]) && (vm_is('T', v.i) || vm_is('A', v.i)) && said(n - 4, n, vm_word(v.i)) && !said(0, 6, vm_word(v.i))) return false; v_drop(v); }
    for (int i = 0; i < n; i++) { const char *const t = ln->line[i].text; const int b = beats(t); if (strlen(t) > 64 || b > 15 || b < 8) return false; } return true;
}
bool line_poem(int kind) {                                  /* a new one, in ln->line; its cast stays in ln->cast for the acting. No kind of joke comes again within five */
    const line_val plots = vm_plots();
    for (int tries = 0; tries < 900 && !ln->broken; tries++) {
        if (kind) ln->kind = (uint16_t)kind; else { int k[12], n = 0; for (int i = 0; i < 12; i++) { const int w = vm_name(plots, i); if (!w) break; bool told = false; for (int q = 0; q < ln->nlast; q++) told |= ln->last[q] == w; if (!told) k[n++] = w; } ln->kind = (uint16_t)k[choose(n)]; }
        const line_val plot = vm_get(plots, ln->kind), plan = vm_get(plot, S_plan); v_drop(ln->cast); ln->cast = vm_call(plan, NULL, 0); if (ln->cast.t != T_OBJ || !write_(plot) || !good()) continue;
        if (ln->nlast == 5) { memmove(ln->last, ln->last + 1, 4 * sizeof ln->last[0]); ln->nlast = 4; } ln->last[ln->nlast++] = ln->kind; return true;
    }
    return false;
}
