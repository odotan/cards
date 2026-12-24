/* quiet_tool: Quiet (github.com/quiet/quiet) on this computer, for the sound test bench.
   quiet_tool tx <profiles.json> <profile> <rate> <frame bytes> <data file> <out.f32>
       sends the data as numbered frames: 2-byte frame number, 2-byte count, then the bytes
   quiet_tool rx <profiles.json> <profile> <rate> <in.f32>
       prints the number of each frame it hears, one per line */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quiet.h"
int main(int argc, char **argv) {
    if (argc < 5) return 2;
    float rate = atof(argv[4]);
    if (!strcmp(argv[1], "tx")) {
        quiet_encoder_options *o = quiet_encoder_profile_filename(argv[2], argv[3]);
        if (!o) { fprintf(stderr, "no profile\n"); return 1; }
        quiet_encoder *e = quiet_encoder_create(o, rate);
        size_t fl = atoi(argv[5]), maxf = quiet_encoder_get_frame_len(e);
        if (fl > maxf) fl = maxf;
        FILE *in = fopen(argv[6], "rb"); static unsigned char data[1 << 20]; size_t n = fread(data, 1, sizeof data, in); fclose(in);
        size_t pay = fl - 4, count = (n + pay - 1) / pay;
        FILE *out = fopen(argv[7], "wb");
        quiet_encoder_set_blocking(e, 0, 0);
        static float buf[16384];
        for (size_t i = 0; i < count; i++) {
            unsigned char f[4096]; size_t l = i * pay + pay <= n ? pay : n - i * pay;
            f[0] = i >> 8; f[1] = i; f[2] = count >> 8; f[3] = count; memcpy(f + 4, data + i * pay, l);
            quiet_encoder_send(e, f, l + 4);
            ssize_t w;
            while ((w = quiet_encoder_emit(e, buf, 16384)) > 0) { fwrite(buf, sizeof(float), w, out); if (w < 16384) break; }
        }
        quiet_encoder_close(e);
        ssize_t w; while ((w = quiet_encoder_emit(e, buf, 16384)) > 0) fwrite(buf, sizeof(float), w, out);
        fclose(out);
        fprintf(stderr, "frame %zu bytes (max %zu), %zu frames\n", fl, maxf, count);
        quiet_encoder_destroy(e);
    } else {
        quiet_decoder_options *o = quiet_decoder_profile_filename(argv[2], argv[3]);
        if (!o) { fprintf(stderr, "no profile\n"); return 1; }
        quiet_decoder *d = quiet_decoder_create(o, rate);
        FILE *in = fopen(argv[5], "rb"); static float buf[16384]; size_t r; unsigned char f[8192];
        quiet_decoder_set_nonblocking(d);
        while ((r = fread(buf, sizeof(float), 16384, in)) > 0) {
            quiet_decoder_consume(d, buf, r);
            ssize_t l; while ((l = quiet_decoder_recv(d, f, sizeof f)) > 0) printf("%d %d %zd\n", f[0] << 8 | f[1], f[2] << 8 | f[3], l);
        }
        quiet_decoder_close(d);
        ssize_t l; while ((l = quiet_decoder_recv(d, f, sizeof f)) > 0) printf("%d %d %zd\n", f[0] << 8 | f[1], f[2] << 8 | f[3], l);
        fclose(in);
        quiet_decoder_destroy(d);
    }
    return 0;
}
