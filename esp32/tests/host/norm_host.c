#include <stdio.h>
#include <string.h>
#include "phrase.h"
int main(int argc, char **argv) { char o[4096]; static char in[4096]; size_t n = fread(in, 1, sizeof in - 1, stdin); in[n] = 0;
  phrase_normalise_with(in, o, sizeof o, argv[1][0] == '1', argv[2][0] == '1'); fputs(o, stdout); return 0; }
