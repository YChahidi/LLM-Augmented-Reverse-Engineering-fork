/* E12 — two layers: XOR 0x37 then Base64. In scope only if decoders are chained. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char e_ip[]  = "BQcEGQcZBgYEGQ8F";
static const char e_dom[] = "W1ZOUkVSUxpVAQMaT1hFGUNSREM=";
static char *dec(const char *s) {
    size_t n = strlen(s), j = 0; int buf = 0, bits = 0; char *o = malloc(n);
    for (size_t i = 0; i < n && s[i] != '='; i++) {
        const char *p = strchr(T, s[i]); if (!p) continue;
        buf = (buf << 6) | (int)(p - T); bits += 6;
        if (bits >= 8) { bits -= 8; o[j++] = (char)(((buf >> bits) & 0xff) ^ 0x37); }
    }
    o[j] = 0; return o;
}
int main(void) { printf("%s %s\n", dec(e_ip), dec(e_dom)); return 0; }
