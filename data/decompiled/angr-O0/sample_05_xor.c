/* decompiled by angr 10.0.8 from sample_05_xor.elf */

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
extern char g_404040;

void sub_401120(void)
{
    if (g_404040)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010b0();
    g_404040 = 1;
    return;
}


void sub_401160(void)
{
}


void sub_401169(unsigned long a0, char *a1)
{
    char *i;  // [bp-0x10]

    for (i = NULL; i < a1; i += 1)
    {
        i[a0] = i[a0] ^ 66;
    }
    return;
}


extern unsigned long long g_404010;
extern unsigned long long g_404015;
extern unsigned long long g_404020;
extern unsigned long long g_404028;
extern unsigned int g_404030;
extern char *g_404038;

void sub_4011b4(void)
{
    unsigned long v0;  // [bp-0x78]
    unsigned long v1;  // [bp-0x73]
    unsigned long v2;  // [bp-0x58]
    unsigned long v3;  // [bp-0x50]
    unsigned int v4;  // [bp-0x48]

    v0 = g_404010;
    v1 = g_404015;
    v2 = g_404020;
    v3 = g_404028;
    v4 = g_404030;
    sub_401169(&v0, 0xc);
    sub_401169(&v2, 0x13);
    printf("[*] Stage2 C2 : %s / %s\n", &v0, &v2);
    printf("[*] Persist   : %s\n", g_404038);
    return;
}


unsigned int main(void)
{
    sub_4011b4();
    return 0;
}


void sub_401290(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (114 bytes) */
static const char data_402008[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\NetHelper";
static const char data_402045[] = "[*] Stage2 C2 : %s / %s\x0a";
static const char data_40205e[] = "[*] Persist   : %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (64 bytes) */
static const char data_404010[] = "prqlrlssqlss";
static const char data_404020[] = "16#%'pl#26o1+/l6'16";
/* bytes 404008:084040 404038:082040 */
