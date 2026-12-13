/* E02 — multi-byte (rolling) XOR, key "k3y". OUT of scope: documents a limitation. */
#include <stdio.h>
static unsigned char enc_ip[]  = {0x59, 0x03, 0x4a, 0x45, 0x03, 0x57, 0x5a, 0x02, 0x4a, 0x45, 0x04, 0x4b, 0x00};
static unsigned char enc_dom[] = {0x19, 0x5c, 0x15, 0x07, 0x5a, 0x17, 0x0c, 0x1e, 0x01, 0x04, 0x41, 0x57, 0x1f, 0x56, 0x0a, 0x1f, 0x00};
static const char key[] = "k3y";
static void dec(unsigned char *b, size_t n) { for (size_t i = 0; i < n; i++) b[i] ^= key[i % 3]; }
int main(void) {
    dec(enc_ip, sizeof enc_ip - 1); dec(enc_dom, sizeof enc_dom - 1);
    printf("%s %s\n", enc_ip, enc_dom);
    return 0;
}
