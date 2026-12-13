/* decompiled by angr 10.0.8 from E03_split_strings.elf */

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


extern unsigned long long g_403fa8;
extern unsigned long long g_403fb0;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403fa8;
    goto *((void *)(g_403fb0));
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


typedef struct st_4010c0_0 {
    char field_0;
} st_4010c0_0;

unsigned int main(int a0, st_4010c0_0 **a1)
{
    char *v4;  // rsi
    unsigned long v5;  // rax
    long long v6;  // rsi
    char v0[16];  // [bp-0x48], Other Possible Types: uint128_t
    uint128_t v1;  // [bp-0x38]
    char v2;  // [bp-0x28]

    v4 = "203.0.";
    if (5 < a0)
        v4 = "10.9.";
    v0 = 0;
    v1 = 0;
    v5 = stpcpy(v0, v4);
    v6 = "113.73";
    if (*(char *)*a1 == 120)
        v6 = "1.1";
    __strcpy_chk(v5, v6, &(&v2)[-1 * v5]);
    __printf_chk(2, "%s %s\n", "c2.split-literals.test", v0);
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



void sub_4011a0(void)
{
    return;
}



unsigned long long sub_4011c9(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404010;

void sub_401210(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4011a0();
    g_404010 = 1;
    return;
}


void sub_401250(void)
{
}


void sub_40125c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (58 bytes) */
static const char data_402004[] = "10.9.";
static const char data_40200a[] = "203.0.";
static const char data_402015[] = "113.73";
static const char data_40201c[] = "c2.split-literals.test";
static const char data_402033[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 402011:312e31 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
