/* decompiled by angr 10.0.8 from E11_xor_key_dot.elf */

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


extern unsigned int g_404010;
extern unsigned int g_40401c;
extern unsigned int g_404020;
extern unsigned int g_40402c;

unsigned int main(void)
{
    unsigned int *iter;  // rax
    unsigned int *node;  // rax

    iter = &g_404020;
    do
    {
        *iter = *iter ^ 0x2e2e2e2e;
        iter += 1;
    } while (iter != &g_40402c);
    node = &g_404010;
    do
    {
        *node = *node ^ 0x2e2e2e2e;
        node += 1;
    } while (node != &g_40401c);
    __printf_chk(2, "%s %s\n", &g_404020, &g_404010);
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



void sub_4010f0(void)
{
    return;
}



unsigned long long sub_401119(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_40402d;

void sub_401160(void)
{
    if (g_40402d)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010f0();
    g_40402d = 1;
    return;
}


void sub_4011a0(void)
{
}


void sub_4011ac(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (11 bytes) */
static const char data_402004[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (45 bytes) */
static const unsigned char data_404010[] = {0x4a, 0x41, 0x5a, 0x03, 0x45, 0x4b, 0x57, 0x00};
static const char data_404018[] = "ZK]Z";
/* bytes 404008:084040 404020:1c1e1d 404024:1e 404026:1f1f1d 40402a:161f */
