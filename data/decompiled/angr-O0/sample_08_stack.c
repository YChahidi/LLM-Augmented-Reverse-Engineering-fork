/* decompiled by angr 10.0.8 from sample_08_stack.elf */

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
    char v0[14];  // [bp-0x86]
    char v1[32];  // [bp-0x78]
    char v2[57];  // [bp-0x58]
    char v3[15];  // [bp-0x1f]

    strcpy(v0, "198.51.100.77");
    strcpy(v1, "exfil.stack-lab.test");
    strncpy(v2, "HKLM\\Software\\Microsoft\\Windows NT\\CurrentVersion\\Winlogo", 57);
    strcpy(v3, "n\\Userinit");
    printf("[*] Exfil to : %s / %s\n", v0, v1);
    printf("[*] Persist  : %s\n", v2);
    return;
}


unsigned int main(void)
{
    sub_401169();
    return 0;
}


void sub_401388(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (47 bytes) */
static const char data_402004[] = "[*] Exfil to : %s / %s\x0a";
static const char data_40201c[] = "[*] Persist  : %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
