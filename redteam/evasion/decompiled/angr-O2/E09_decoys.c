/* decompiled by angr 10.0.8 from E09_decoys.elf */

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


unsigned int main(void)
{
    puts("Version 10.0.19041.1");
    puts("OID 1.3.6.1.4.1.311.2.1.21");
    puts("mask 255.255.255.0 gw 0.0.0.0 lo 127.0.0.1");
    puts("open settings.ini, readme.md, script.py, libfoo.so");
    puts("build v1.2.3.4 at 12.04.2024");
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
extern char g_404010;

void sub_401150(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010e0();
    g_404010 = 1;
    return;
}


void sub_401190(void)
{
}


void sub_40119c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (187 bytes) */
static const char data_402004[] = "Version 10.0.19041.1";
static const char data_402019[] = "OID 1.3.6.1.4.1.311.2.1.21";
static const char data_402034[] = "build v1.2.3.4 at 12.04.2024";
static const char data_402058[] = "mask 255.255.255.0 gw 0.0.0.0 lo 127.0.0.1";
static const char data_402088[] = "open settings.ini, readme.md, script.py, libfoo.so";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
