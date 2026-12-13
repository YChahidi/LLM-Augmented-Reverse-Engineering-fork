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


extern unsigned long long g_403fb0;
extern unsigned long long g_403fb8;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403fb0;
    goto *((void *)(g_403fb8));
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


void _start(unsigned long a0, unsigned long a1, long long a2)
{
    unsigned long v3;  // rax
    unsigned long v0;  // [bp+0x0]
    long long v1;  // [bp+0x0]
    unsigned long v2;  // [bp+0x8]

    v0 = v3;
    __libc_start_main(main, v1, &v2, 0, 0, a2, &v1, v0); /* do not return */
}



void sub_4010d0(void)
{
    return;
}



unsigned long long sub_4010f9(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404018;

void sub_401140(void)
{
    if (g_404018)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010d0();
    g_404018 = 1;
    return;
}


void sub_401180(void)
{
}


unsigned int sub_401189(unsigned long a0, unsigned long a1)
{
    return 0;
}


void sub_4011a0(void)
{
    unsigned long v0;  // [bp-0x30]
    unsigned long v1;  // [bp-0x28]
    void* v2;  // [bp-0x20]
    void* v3;  // [bp-0x18]

    v0 = 0;
    v1 = 0;
    v2 = sub_401189("MjAzLjAuMTEzLjg4", &v0);
    v3 = sub_401189("YmVhY29uLmMyLXRlc3QudGVzdA==", &v1);
    printf("[*] Decoded C2: %s / %s\n", v2, v3);
    free(v2);
    free(v3);
    return;
}


unsigned int main(void)
{
    sub_4011a0();
    return 0;
}


void sub_401264(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (263 bytes) */
static const char data_402020[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char data_402070[] = "MjAzLjAuMTEzLjg4";
static const char data_402090[] = "YmVhY29uLmMyLXRlc3QudGVzdA==";
static const char data_4020b0[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\UpdaterSvc";
static const char data_4020ee[] = "[*] Decoded C2: %s / %s\x0a";
/* section .data @ 0x404000 (24 bytes) */
