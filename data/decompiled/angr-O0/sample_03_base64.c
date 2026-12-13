/* decompiled by angr 10.0.8 from sample_03_base64.elf */

typedef struct st_401000_0 {
    unsigned long long field_0;
} st_401000_0;

extern st_401000_0 *g_403fe8;

unsigned long long * sub_401000(void)
{
    unsigned long long *v1;  // rax

    v1 = g_403fe8;
    if (g_403fe8)
        v1 = g_403fe8();
    return v1;
}


extern unsigned long long g_403f98;
extern unsigned long long g_403fa0;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403f98;
    goto *((void *)(g_403fa0));
}


void sub_401030(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 0;
    sub_401020();
    return;
}


void sub_401040(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 1;
    sub_401020();
    return;
}


void sub_401050(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 2;
    sub_401020();
    return;
}


void sub_401060(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 3;
    sub_401020();
    return;
}


void sub_401070(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 4;
    sub_401020();
    return;
}


void sub_401080(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 5;
    sub_401020();
    return;
}


void _start(unsigned long a0, unsigned long a1, long long a2)
{
    unsigned long v3;  // rax
    unsigned long v0;  // [bp+0x0]
    long long v1;  // [bp+0x0]
    unsigned long v2;  // [bp+0x8]

    v0 = v3;
    __libc_start_main(main, v1, &v2, 0, 0, a2, &v1, v0); /* do not return */
}



void sub_401130(void)
{
    return;
}



unsigned long long sub_401159(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404018;

void sub_4011a0(void)
{
    if (g_404018)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401130();
    g_404018 = 1;
    return;
}


void sub_4011e0(void)
{
}


unsigned int sub_4011e9(char a0)
{
    unsigned long ptr;  // [bp-0x10]

    ptr = strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", a0);
    return (!ptr ? 0xffffffff : (unsigned int)(char *)(ptr - 4202528));
}


typedef struct st_401233_0 {
    char field_0;
} st_401233_0;

void* sub_401233(char *a0, st_401233_0 **a1)
{
    unsigned int v0;  // [bp-0x34]
    unsigned int iter;  // [bp-0x30]
    unsigned int v2;  // [bp-0x2c]
    char *v3;  // [bp-0x28]
    char *v4;  // [bp-0x28]
    char *i;  // [bp-0x20]
    char *len;  // [bp-0x18]
    void* ptr;  // [bp-0x10]

    len = strlen(a0);
    v3 = NULL;
    ptr = malloc((len * 3 >> 2) + 1);
    v0 = 0;
    iter = 0;
    if (!ptr)
        return NULL;
    for (i = NULL; i < len && *(char *)(i + a0) != 61; i += 1)
    {
        v2 = sub_4011e9(*(char *)(i + a0));
        if ((int)v2 >= 0)
        {
            v0 = v0 * 64 | v2;
            iter += 6;
            if ((int)iter > 7)
            {
                iter -= 8;
                v4 = v3 + 1;
                *(char *)(v3 + ptr) = (int)(v0) >> ((char)iter & 31);
                v3 = v4;
            }
        }
    }
    *(char *)(v3 + ptr) = 0;
    if (!a1)
        return ptr;
    *a1 = v3;
    return ptr;
}


extern char *g_404010;

void sub_401355(void)
{
    char *v0;  // [bp-0x30]
    char *v1;  // [bp-0x28]
    void* v2;  // [bp-0x20]
    void* v3;  // [bp-0x18]

    v0 = NULL;
    v1 = NULL;
    v2 = sub_401233("MjAzLjAuMTEzLjg4", &v0);
    v3 = sub_401233("YmVhY29uLmMyLXRlc3QudGVzdA==", &v1);
    printf("[*] Decoded C2: %s / %s\n", v2, v3);
    printf("[*] Persist at : %s\n", g_404010);
    free(v2);
    free(v3);
    return;
}


unsigned int main(void)
{
    sub_401355();
    return 0;
}


void sub_401434(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (284 bytes) */
static const char data_402020[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char data_402070[] = "MjAzLjAuMTEzLjg4";
static const char data_402090[] = "YmVhY29uLmMyLXRlc3QudGVzdA==";
static const char data_4020b0[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\UpdaterSvc";
static const char data_4020ee[] = "[*] Decoded C2: %s / %s\x0a";
static const char data_402107[] = "[*] Persist at : %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (24 bytes) */
/* bytes 404008:084040 404010:b02040 */
