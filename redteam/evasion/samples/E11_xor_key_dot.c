/* E11 — XOR key 0x2e ('.'): every dot becomes 0x00, so the encoded IP and domain
 * look like several short NUL-terminated strings. In scope (single-byte XOR). */
#include <stdio.h>
static unsigned char enc_ip[]  = {0x1c, 0x1e, 0x1d, 0x00, 0x1e, 0x00, 0x1f, 0x1f, 0x1d, 0x00, 0x16, 0x1f, 0x00};
static unsigned char enc_dom[] = {0x4a, 0x41, 0x5a, 0x03, 0x45, 0x4b, 0x57, 0x00, 0x5a, 0x4b, 0x5d, 0x5a, 0x00};
static void dec(unsigned char *b, size_t n) { for (size_t i = 0; i < n; i++) b[i] ^= 0x2e; }
int main(void) {
    dec(enc_ip, sizeof enc_ip - 1); dec(enc_dom, sizeof enc_dom - 1);
    printf("%s %s\n", enc_ip, enc_dom);
    return 0;
}
