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


unsigned int main(void)
{
    sub_4011d0();
    return 0;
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
extern char g_404096;

void sub_401140(void)
{
    if (g_404096)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010d0();
    g_404096 = 1;
    return;
}


void sub_401180(void)
{
}


char * sub_401190(char *iter, unsigned long long a1)
{
    char *i;  // rax
    char *v2;  // rax

    if (!a1)
        return v2;
    i = &iter[a1];
    if (a1 & 1)
    {
        iter += 1;
        *(iter - 1) = *(iter - 1) ^ 66;
        if (i == iter)
            return i;
    }
    do
    {
        *iter = *iter ^ 66;
        iter += 2;
        *(iter - 1) = *(iter - 1) ^ 66;
    } while (i != iter);
    return i;
}


extern uint128_t g_404020;
extern uint128_t g_404030;
extern uint128_t g_404040;
extern uint128_t g_404050;
extern uint128_t g_40405c;
extern uint128_t g_404070;
extern unsigned long long g_404080;
extern unsigned long long g_404088;
extern unsigned long long g_40408e;

void sub_4011d0(void)
{
    char *node;  // rax
    char *iter;  // rax
    char *iter1;  // rax
    char v0[32];  // [bp-0xf8]
    char v1[16];  // [bp-0xd8], Other Possible Types: uint128_t
    unsigned long v2;  // [bp-0xc8]
    uint128_t v3;  // [bp-0x98], Other Possible Types: char
    uint128_t v4;  // [bp-0x88]
    uint128_t v5;  // [bp-0x78]
    uint128_t v6;  // [bp-0x68]
    uint128_t v7;  // [bp-0x5c]

    v0 = (char[32])_INSERT(CONCAT(v0, 0), 0, g_404088);
    v0 ^= 66;
    *(unsigned long long *)&v0[6] = g_40408e;
    node = &v0[1];
    do
    {
        *node = *node ^ 66;
        node += 2;
        *(node - 1) = *(node - 1) ^ 66;
    } while (node != &v0[13]);
    v1 = g_404070;
    v1 = (char[16])(v1 ^ 66);
    v2 = g_404080;
    iter = &v1[1];
    do
    {
        *iter = *iter ^ 66;
        iter += 2;
        *(iter - 1) = *(iter - 1) ^ 66;
    } while (iter != (char *)&v2 + 7);
    iter1 = &v3;
    v3 = g_404020;
    v6 = g_404050;
    v4 = g_404030;
    v5 = g_404040;
    v7 = g_40405c;
    do
    {
        *iter1 = *iter1 ^ 66;
        iter1[1] = iter1[1] ^ 66;
        iter1 += 3;
        *(iter1 - 1) = *(iter1 - 1) ^ 66;
    } while (iter1 != (char *)&v7 + 15);
    __printf_chk(2, "C2=%s dom=%s reg=%s\n", v0, v1, &v3);
    return;
}


void sub_401308(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (25 bytes) */
static const char data_402004[] = "C2=%s dom=%s reg=%s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (150 bytes) */
static const unsigned char data_404020[] = {0x0a, 0x09, 0x0e, 0x0f, 0x1e, 0x11, 0x2d, 0x24, 0x36, 0x35, 0x23, 0x30, 0x27, 0x1e, 0x0f, 0x2b, 0x21, 0x30, 0x2d, 0x31, 0x2d, 0x24, 0x36, 0x1e, 0x15, 0x2b, 0x2c, 0x26, 0x2d, 0x35, 0x31, 0x1e, 0x01, 0x37, 0x30, 0x30, 0x27, 0x2c, 0x36, 0x14, 0x27, 0x30, 0x31, 0x2b, 0x2d, 0x2c, 0x1e, 0x12, 0x2d, 0x2e, 0x2b, 0x21, 0x2b, 0x27, 0x31, 0x1e, 0x07, 0x3a, 0x32, 0x2e, 0x2d, 0x30, 0x27, 0x30, 0x1e, 0x10, 0x37, 0x2c, 0x1e, 0x15, 0x2b, 0x2c, 0x11, 0x34, 0x21, 0x00};
static const char data_404070[] = "2#;.-#&l/#.,'6o.# l6'16";
static const char data_404088[] = "s{zlwslsrrlww";
/* bytes 404008:084040 */
