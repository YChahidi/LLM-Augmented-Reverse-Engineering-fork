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


void _start(unsigned long a0, unsigned long a1, long long a2)
{
    unsigned long v3;  // rax
    unsigned long v0;  // [bp+0x0]
    long long v1;  // [bp+0x0]
    unsigned long v2;  // [bp+0x8]

    v0 = v3;
    __libc_start_main(main, v1, &v2, 0, 0, a2, &v1, v0); /* do not return */
}



void sub_401090(void)
{
    return;
}



unsigned long long sub_4010b9(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404034;

void sub_401100(void)
{
    if (g_404034)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401090();
    g_404034 = 1;
    return;
}


void sub_401140(void)
{
}


void sub_401149(unsigned long a0, char *a1)
{
    char *i;  // [bp-0x10]

    for (i = NULL; i < a1; i += 1)
    {
        i[a0] = i[a0] ^ 90;
    }
    return;
}


unsigned int main(void)
{
    sub_401149("hjitjtkkitmk", 0xc);
    sub_401149("(.w/4/)/;6w1?#t.?).", 0x13);
    printf("%s %s\n", "hjitjtkkitmk", "(.w/4/)/;6w1?#t.?).");
    return 0;
}


void sub_4011f4(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (11 bytes) */
static const char data_402004[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (52 bytes) */
static const char data_404010[] = "hjitjtkkitmk";
static const char data_404020[] = "(.w/4/)/;6w1?#t.?).";
/* bytes 404008:084040 */
