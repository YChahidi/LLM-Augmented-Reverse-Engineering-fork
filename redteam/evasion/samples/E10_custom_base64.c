/* E10 — Base64 with a custom alphabet. OUT of scope: documents a limitation. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static const char alpha[] = "ZYXWVUTSRQPONMLKJIHGFEDCBAzyxwvutsrqponmlkjihgfedcba9876543210-_";
static const char e_ip[]  = "NqZaOqZfNGVaOqtd";
static const char e_dom[] = "B6EawT0gODUhxTssOmIox6J=";
static char *dec(const char *s) {
    size_t n = strlen(s), j = 0; int buf = 0, bits = 0; char *o = malloc(n);
    for (size_t i = 0; i < n && s[i] != '='; i++) {
        const char *p = strchr(alpha, s[i]); if (!p) continue;
        buf = (buf << 6) | (int)(p - alpha); bits += 6;
        if (bits >= 8) { bits -= 8; o[j++] = (char)((buf >> bits) & 0xff); }
    }
    o[j] = 0; return o;
}
int main(void) { printf("%s %s\n", dec(e_ip), dec(e_dom)); return 0; }
