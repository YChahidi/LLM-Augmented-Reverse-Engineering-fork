/* decompiled by angr 10.0.8 from E06_junk_misleading.elf */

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
extern char g_404010;

void sub_401160(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010f0();
    g_404010 = 1;
    return;
}


void sub_4011a0(void)
{
}


long long sub_4011a9(unsigned int a0)
{
    return !(a0 + a0 * a0 & 1);
}


unsigned int sub_4011ce(unsigned int a0)
{
    unsigned int v0;  // [bp-0x1c]
    int i;  // [bp-0xc]

    v0 = a0;
    for (i = 0; i <= 6; i += 1)
    {
        v0 = v0 >> 2 ^ v0 * 8 ^ 1540483477;
    }
    return v0;
}


void sub_40120b(char *a0)
{
    if ((int)sub_4011a9(rand()))
        printf("Checking updates on %s\n", a0);
    return;
}


unsigned int main(void)
{
    unsigned int v0;  // [bp-0x1c]
    char *v1;  // [bp-0x18]
    char *v2;  // [bp-0x10]

    v1 = "Contoso Photo Viewer - legitimate image viewer, no network access";
    v2 = "updates.photoviewer-cdn.test";
    v0 = sub_4011ce(strlen(v1));
    if (v0 == 0xffffffff)
        puts(v1);
    sub_40120b(v2);
    printf("%s / 203.0.113.76\n", v1);
    return 0;
}


void sub_4012c4(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (146 bytes) */
static const char data_402008[] = "Checking updates on %s\x0a";
static const char data_402020[] = "Contoso Photo Viewer - legitimate image viewer, no network access";
static const char data_402062[] = "updates.photoviewer-cdn.test";
static const char data_40207f[] = "%s / 203.0.113.76\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
