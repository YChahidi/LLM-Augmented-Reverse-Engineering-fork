/*
 * sample_04_base64.c  –  SYNTHETIC MALWARE SAMPLE (safe, no real threat)
 * Obfuscation level : BASE64 (all IoCs encoded)
 * Simulates        : Full base64-obfuscated drop server config
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char b64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

/* ALL indicators base64-encoded */
static const char B64_DROP_IP[]   = "MTk4LjUxLjEwMC4zMw==";  /* 198.51.100.33  */
static const char B64_DROP_DOM[]  = "ZHJvcC5leGZpbC1sYWIudGVzdA=="; /* drop.exfil-lab.test */
static const char B64_REG_KEY[]   = "SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz"; /* HKLM\Software\Microsoft\Windows\CurrentVersion\Run\TaskHosts */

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

void drop_payload(void) {
    size_t l;
    char *ip  = base64_decode(B64_DROP_IP,  &l);
    char *dom = base64_decode(B64_DROP_DOM, &l);
    char *key = base64_decode(B64_REG_KEY,  &l);
    printf("[*] Drop server: %s / %s\n", ip, dom);
    printf("[*] Persist at : %s\n", key);
    free(ip); free(dom); free(key);
}

int main(void) { drop_payload(); return 0; }
