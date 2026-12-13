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
extern char g_404031;

void sub_401100(void)
{
    if (g_404031)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401090();
    g_404031 = 1;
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
        i[a0] = i[a0] ^ *(char *)(i % 3 + 4202500);
    }
    return;
}


extern char g_404010;
extern char g_404020;

unsigned int main(void)
{
    sub_401149(&g_404010, 0xc);
    sub_401149(&g_404020, 0x10);
    printf("%s %s\n", &g_404010, &g_404020);
    return 0;
}


void sub_40122c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (15 bytes) */
static const char data_402008[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 402004:6b3379 */
/* section .data @ 0x404000 (49 bytes) */
static const unsigned char data_404010[] = {0x59, 0x03, 0x4a, 0x45, 0x03, 0x57, 0x5a, 0x02, 0x4a, 0x45, 0x04, 0x4b, 0x00};
static const unsigned char data_404020[] = {0x19, 0x5c, 0x15, 0x07, 0x5a, 0x17, 0x0c, 0x1e, 0x01, 0x04, 0x41, 0x57, 0x1f, 0x56, 0x0a, 0x1f, 0x00};
/* bytes 404008:084040 */
