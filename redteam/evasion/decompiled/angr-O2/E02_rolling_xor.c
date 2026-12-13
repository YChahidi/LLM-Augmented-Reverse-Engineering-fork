/* decompiled by angr 10.0.8 from E02_rolling_xor.elf */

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


extern unsigned long long g_403fc0;
extern unsigned long long g_403fc8;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403fc0;
    goto *((void *)(g_403fc8));
}


void sub_401030(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 0;
    sub_401020();
    return;
}


extern void g_404010;
extern void g_404028;

unsigned int main(void)
{
    char *v1;  // r10
    char *v2;  // rdi

    sub_4011a0(&g_404028, 12);
    sub_4011a0(&g_404010, 16);
    __printf_chk(2, "%s %s\n", v1, v2);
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



void sub_4010e0(void)
{
    return;
}



unsigned long long sub_401109(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404035;

void sub_401150(void)
{
    if (g_404035)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010e0();
    g_404035 = 1;
    return;
}


void sub_401190(void)
{
}


void sub_4011a0(char *a0, uint128_t i)
{
    uint128_t v1;  // rcx

    *a0 = *a0 ^ 107;
    v1 = 1;
    do
    {
        a0[v1] = a0[v1] ^ *(char *)(v1 - ((unsigned long long)(v1 * 12297829382473034411 >> 64) & 0xfffffffffffffffe) - v1 / 3 + 4202507);
        v1 += 1;
    } while (i != v1);
    return;
}


void sub_4011ec(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (15 bytes) */
static const char data_402004[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 40200b:6b3379 */
/* section .data @ 0x404000 (53 bytes) */
static const unsigned char data_404010[] = {0x19, 0x5c, 0x15, 0x07, 0x5a, 0x17, 0x0c, 0x1e, 0x01, 0x04, 0x41, 0x57, 0x1f, 0x56, 0x0a, 0x1f, 0x00};
static const unsigned char data_404028[] = {0x59, 0x03, 0x4a, 0x45, 0x03, 0x57, 0x5a, 0x02, 0x4a, 0x45, 0x04, 0x4b, 0x00};
/* bytes 404008:084040 */
