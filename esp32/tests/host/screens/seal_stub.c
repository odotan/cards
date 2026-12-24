#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
void seal_set_key(const uint8_t *k) {} void seal_forget(void) {} bool seal_has_key(void) { return true; }
size_t seal_key_text(char *out, size_t cap) { const char *t = "CARDS:KEY1:5YOVPDYWQGVWCLZGIFCU6SPJJ7NJG342QBSAATYOR3JDL457J5JQ===="; strcpy(out, t); return strlen(t); }
int seal_open(const uint8_t *e, size_t n, uint8_t *m, size_t cap) { return -1; }
size_t seal_peek(const uint8_t *e, size_t n, uint8_t *m) { return 0; }
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
void random_buffer(uint8_t *b, size_t n) { for (size_t i = 0; i < n; i++) b[i] = rand(); }
void tc_fault_handler(const char *m) { fprintf(stderr, "fault %s\n", m); abort(); }
