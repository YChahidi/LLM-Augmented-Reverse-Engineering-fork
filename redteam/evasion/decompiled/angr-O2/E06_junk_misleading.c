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


unsigned int main(void)
{
    unsigned int i;  // ecx
    unsigned int v2;  // eax
    unsigned int v3;  // ecx
    unsigned int v4;  // edx

    i = 7;
    v2 = 65;
    do
    {
        v3 = i;
        v4 = v2 * 8 ^ v2 >> 2;
        v2 = v4 ^ 1540483477;
        i = v3 - 1;
    } while (i);
    if (v4 == 2754483818)
        puts("Contoso Photo Viewer - legitimate image viewer, no network access");
    if (!((rand() & 1) + (rand() & 1) * (rand() & 1)))
        __printf_chk(2, "Checking updates on %s\n", "updates.photoviewer-cdn.test");
    __printf_chk(2, "%s / 203.0.113.76\n", "Contoso Photo Viewer - legitimate image viewer, no network access");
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



void sub_401160(void)
{
    return;
}



unsigned long long sub_401189(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404010;

void sub_4011d0(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401160();
    g_404010 = 1;
    return;
}


void sub_401210(void)
{
}


void sub_40121c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (146 bytes) */
static const char data_402008[] = "Contoso Photo Viewer - legitimate image viewer, no network access";
static const char data_40204a[] = "updates.photoviewer-cdn.test";
static const char data_402067[] = "Checking updates on %s\x0a";
static const char data_40207f[] = "%s / 203.0.113.76\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
