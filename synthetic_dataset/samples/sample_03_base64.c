/*
 * sample_03_base64.c  –  SYNTHETIC MALWARE SAMPLE (safe, no real threat)
 * Obfuscation level : BASE64
 * Simulates        : C2 beacon with base64-encoded network indicators
 * Note             : Strings decoded at runtime via base64_decode()
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* base64 alphabet */
static const char b64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

/* Encoded IoCs – not readable by naive regex */
static const char ENC_IP[]     = "MjAzLjAuMTEzLjg4";   /* decodes to: 203.0.113.88  */
static const char ENC_DOMAIN[] = "YmVhY29uLmMyLXRlc3QudGVzdA=="; /* decodes to: beacon.c2-test.test */

static const char *REG_PERSIST = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\UpdaterSvc";  /* registry key (plain) */

/* minimal Base64 decoder (the original stub ignored its input, so gcc -O2
   removed the encoded strings from the binary and the sample had no IoC left) */
static int b64_val(char c) {
    const char *p = strchr(b64_table, c);
    return p ? (int)(p - b64_table) : -1;
}

char *base64_decode(const char *src, size_t *out_len) {
    size_t n = strlen(src), j = 0;
    char *out = malloc(n * 3 / 4 + 1);
    int buf = 0, bits = 0;
    if (!out) return NULL;
    for (size_t i = 0; i < n && src[i] != '='; i++) {
        int v = b64_val(src[i]);
        if (v < 0) continue;
        buf = (buf << 6) | v; bits += 6;
        if (bits >= 8) { bits -= 8; out[j++] = (char)((buf >> bits) & 0xFF); }
    }
    out[j] = '\0';
    if (out_len) *out_len = j;
    return out;
}

void c2_connect(void) {
    size_t ip_len = 0, dom_len = 0;
    char *ip  = base64_decode(ENC_IP,     &ip_len);
    char *dom = base64_decode(ENC_DOMAIN, &dom_len);
    printf("[*] Decoded C2: %s / %s\n", ip, dom);
    printf("[*] Persist at : %s\n", REG_PERSIST);
    free(ip); free(dom);
}

int main(void) {
    c2_connect();
    return 0;
}
