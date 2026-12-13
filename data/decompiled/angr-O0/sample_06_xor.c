/* decompiled by angr 10.0.8 from sample_06_xor.elf */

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


extern unsigned long long g_403fb8;
extern unsigned long long g_403fc0;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403fb8;
    goto *((void *)(g_403fc0));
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


void _start(unsigned long a0, unsigned long a1, long long a2)
{
    unsigned long v3;  // rax
    unsigned long v0;  // [bp+0x0]
    long long v1;  // [bp+0x0]
    unsigned long v2;  // [bp+0x8]

    v0 = v3;
    __libc_start_main(main, v1, &v2, 0, 0, a2, &v1, v0); /* do not return */
}



void sub_4010b0(void)
{
    return;
}



unsigned long long sub_4010d9(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_4040ac;

void sub_401120(void)
{
    if (g_4040ac)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010b0();
    g_4040ac = 1;
    return;
}


void sub_401160(void)
{
}


void sub_401169(char *a0, unsigned long long a1)
{
    unsigned long long v0;  // [bp-0x18]
    unsigned long long v1;  // [bp-0x18]
    char *v2;  // [bp-0x10]
    char *v3;  // [bp-0x10]

    v2 = a0;
    v0 = a1;
    while (1)
    {
        v1 = v0 - 1;
        if (!v0)
            break;
        v3 = v2 + 1;
        *v2 = *v2 ^ 66;
        v2 = v3;
        v0 = v1;
    }
    return;
}


extern unsigned long long g_404020;
extern unsigned long long g_404026;
extern unsigned long long g_404030;
extern unsigned long long g_404038;
extern unsigned long long g_404040;
extern unsigned long long g_404060;
extern unsigned long long g_404068;
extern unsigned long long g_404070;
extern unsigned long long g_404078;
extern unsigned long long g_404080;
extern unsigned long long g_404088;
extern unsigned long long g_404090;
extern unsigned long long g_404098;
extern unsigned long long g_40409c;
extern unsigned long long g_4040a4;

void sub_4011a4(void)
{
    unsigned long v0;  // [bp-0xf8]
    unsigned long v1;  // [bp-0xf2]
    unsigned long v2;  // [bp-0xd8]
    unsigned long v3;  // [bp-0xd0]
    unsigned long v4;  // [bp-0xc8]
    unsigned long v5;  // [bp-0x98]
    unsigned long v6;  // [bp-0x90]
    unsigned long v7;  // [bp-0x88]
    unsigned long v8;  // [bp-0x80]
    unsigned long v9;  // [bp-0x78]
    unsigned long v10;  // [bp-0x70]
    unsigned long v11;  // [bp-0x68]
    unsigned long v12;  // [bp-0x60]
    unsigned long v13;  // [bp-0x5c]
    unsigned long v14;  // [bp-0x54]

    v0 = g_404020;
    v1 = g_404026;
    sub_401169(&v0, 13);
    v2 = g_404030;
    v3 = g_404038;
    v4 = g_404040;
    sub_401169(&v2, 23);
    v5 = g_404060;
    v6 = g_404068;
    v7 = g_404070;
    v8 = g_404078;
    v9 = g_404080;
    v10 = g_404088;
    v11 = g_404090;
    v12 = g_404098;
    v13 = g_40409c;
    v14 = g_4040a4;
    sub_401169(&v5, 75);
    printf("C2=%s dom=%s reg=%s\n", &v0, &v2, &v5);
    return;
}


unsigned int main(void)
{
    sub_4011a4();
    return 0;
}


void sub_401310(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (25 bytes) */
static const char data_402004[] = "C2=%s dom=%s reg=%s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (172 bytes) */
static const char data_404020[] = "s{zlwslsrrlww";
static const char data_404030[] = "2#;.-#&l/#.,'6o.# l6'16";
static const unsigned char data_404060[] = {0x0a, 0x09, 0x0e, 0x0f, 0x1e, 0x11, 0x2d, 0x24, 0x36, 0x35, 0x23, 0x30, 0x27, 0x1e, 0x0f, 0x2b, 0x21, 0x30, 0x2d, 0x31, 0x2d, 0x24, 0x36, 0x1e, 0x15, 0x2b, 0x2c, 0x26, 0x2d, 0x35, 0x31, 0x1e, 0x01, 0x37, 0x30, 0x30, 0x27, 0x2c, 0x36, 0x14, 0x27, 0x30, 0x31, 0x2b, 0x2d, 0x2c, 0x1e, 0x12, 0x2d, 0x2e, 0x2b, 0x21, 0x2b, 0x27, 0x31, 0x1e, 0x07, 0x3a, 0x32, 0x2e, 0x2d, 0x30, 0x27, 0x30, 0x1e, 0x10, 0x37, 0x2c, 0x1e, 0x15, 0x2b, 0x2c, 0x11, 0x34, 0x21, 0x00};
/* bytes 404008:084040 */
