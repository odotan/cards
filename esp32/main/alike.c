/* alike.c: see alike.h */
#include "alike.h"
#include <ctype.h>
#include <string.h>
#include "esp_attr.h"
enum { MOST = 120 };                                         /* the oldest go first */
static EXT_RAM_BSS_ATTR hear_word words[MOST]; static int n, next;   /* n of them; next: where the next one goes, and with all places taken, the oldest */
static hear_word *nth(int i) { return &words[n < MOST ? i : (next + i) % MOST]; }   /* from the oldest on */
static bool letter(char c) { return c && !isspace((unsigned char)c) && (!ispunct((unsigned char)c) || c == '\''); }
static bool same(const char *t, int from, int to, const char *w) { const int l = (int)strlen(w); if (to - from != l) return false; for (int i = 0; i < l; i++) if (tolower((unsigned char)t[from + i]) != w[i]) return false; return true; }
static bool before(const char *t, int from, const char *w) { int b = from; while (b && !letter(t[b - 1])) b--; int a = b; while (a && letter(t[a - 1])) a--; return a < b && same(t, a, b, w); }
static bool behind(const char *t, int to, const char *w) { int a = to; while (t[a] && !letter(t[a])) a++; int b = a; while (letter(t[b])) b++; return a < b && same(t, a, b, w); }
static hear_word *of(const char *t, int from, int to) {      /* the same word can have been spoken several times: the one with the same words beside it */
    hear_word *got = NULL; int most = -1; for (int i = 0; i < n; i++) { hear_word *const w = nth(i); if (!same(t, from, to, w->word)) continue; const int fits = (i && before(t, from, nth(i - 1)->word)) + (i + 1 < n && behind(t, to, nth(i + 1)->word)); if (fits >= most) { most = fits; got = w; } } return got;
}
void alike_add(const hear_word *w) { words[next] = *w; next = (next + 1) % MOST; if (n < MOST) n++; }
bool alike_any(void) { return n > 0; }
const char *alike_of(const char *t, int from, int to, int k) {
    const hear_word *const w = of(t, from, to); if (!w || k >= w->n) return NULL; if (!isupper((unsigned char)t[from])) return w->like[k];
    static char big[3][sizeof words[0].word]; strcpy(big[k], w->like[k]); big[k][0] = (char)toupper((unsigned char)big[k][0]); return big[k];
}
void alike_took(const char *t, int from, int to, int k) { hear_word *const w = of(t, from, to); if (!w || k >= w->n) return; char b[sizeof w->word]; strcpy(b, w->word); strcpy(w->word, w->like[k]); strcpy(w->like[k], b); }
void alike_wipe(void) { volatile uint8_t *p = (uint8_t *)words; for (size_t i = 0; i < sizeof words; i++) p[i] = 0; n = next = 0; }
