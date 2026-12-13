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
extern char g_404010;

void sub_401140(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010d0();
    g_404010 = 1;
    return;
}


void sub_401180(void)
{
}


typedef struct st_401189_0 {
    char field_0;
} st_401189_0;

unsigned int main(int a0, st_401189_0 **a1)
{
    char *v0;  // [bp-0x40]
    char v1[8];  // [bp-0x38]
    unsigned long long v2;  // [bp-0x30]
    unsigned long long v3;  // [bp-0x28]
    unsigned long long v4;  // [bp-0x20]

    v0 = "c2.split-literals.test";
    v1 = 0;
    v2 = 0;
    v3 = 0;
    v4 = 0;
    strcat(v1, (a0 <= 5 ? "203.0." : "10.9."));
    strcat(v1, (*(char *)*a1 == 120 ? "1.1" : "113.73"));
    printf("%s %s\n", v0, v1);
    return 0;
}


void sub_401264(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (58 bytes) */
static const char data_402004[] = "c2.split-literals.test";
static const char data_40201b[] = "10.9.";
static const char data_402021[] = "203.0.";
static const char data_40202c[] = "113.73";
static const char data_402033[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 402028:312e31 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
