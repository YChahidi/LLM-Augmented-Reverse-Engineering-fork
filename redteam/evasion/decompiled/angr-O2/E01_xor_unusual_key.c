/* decompiled by angr 10.0.8 from E01_xor_unusual_key.elf */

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


extern char g_404023;
extern unsigned int g_404034;

unsigned int main(void)
{
    unsigned int *node;  // rax
    char *iter;  // rax

    node = "hjit";
    do
    {
        *node = *node ^ 0x5a5a5a5a;
        node += 1;
    } while (node != &g_404034);
    g_404010 = g_404010 ^ 90;
    iter = ".";
    do
    {
        *iter = *iter ^ 90;
        iter[1] = iter[1] ^ 90;
        iter += 2;
    } while (iter != &g_404023);
    __printf_chk(2, "%s %s\n", "hjit", "(");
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



void sub_401100(void)
{
    return;
}



unsigned long long sub_401129(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404035;

void sub_401170(void)
{
    if (g_404035)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401100();
    g_404035 = 1;
    return;
}


void sub_4011b0(void)
{
}


void sub_4011bc(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (11 bytes) */
static const char data_402004[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (53 bytes) */
static const char data_404010[] = "(.w/4/)/;6w1?#t.?).";
static const char data_404028[] = "hjitjtkkitmk";
/* bytes 404008:084040 */
