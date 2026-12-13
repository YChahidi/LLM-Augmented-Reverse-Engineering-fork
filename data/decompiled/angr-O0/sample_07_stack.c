/* decompiled by angr 10.0.8 from sample_07_stack.elf */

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


extern unsigned long long g_403fb8;
extern unsigned long long g_403fc0;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403fb8;
    goto *((void *)(g_403fc0));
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


void _start(unsigned long a0, unsigned long a1, long long a2)
{
    unsigned long v3;  // rax
    unsigned long v0;  // [bp+0x0]
    long long v1;  // [bp+0x0]
    unsigned long v2;  // [bp+0x8]

    v0 = v3;
    __libc_start_main(main, v1, &v2, 0, 0, a2, &v1, v0); /* do not return */
}



void sub_4010b0(void)
{
    return;
}



unsigned long long sub_4010d9(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404010;

void sub_401120(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010b0();
    g_404010 = 1;
    return;
}


void sub_401160(void)
{
}


void sub_401169(void)
{
    char *v0;  // [bp-0x40]
    char v1[13];  // [bp-0x35]
    char v2[24];  // [bp-0x28]

    strcpy(v1, "203.0.113.99");
    strcpy(v2, "c2.stack-test.test");
    v0 = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\SysMonitor";
    printf("[*] C2 beacon : %s / %s\n", v1, v2);
    printf("[*] Persist   : %s\n", v0);
    return;
}


unsigned int main(void)
{
    sub_401169();
    return 0;
}


void sub_401274(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (115 bytes) */
static const char data_402008[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\SysMonitor";
static const char data_402046[] = "[*] C2 beacon : %s / %s\x0a";
static const char data_40205f[] = "[*] Persist   : %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
