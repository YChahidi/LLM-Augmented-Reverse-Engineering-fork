/* decompiled by angr 10.0.8 from sample_04_base64.elf */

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


unsigned int sub_401189(unsigned long a0, unsigned long a1)
{
    return 0;
}


void sub_4011a0(void)
{
    char v0;  // [bp-0x30]
    void* v1;  // [bp-0x28]
    void* v2;  // [bp-0x20]
    void* v3;  // [bp-0x18]

    v1 = sub_401189("MTk4LjUxLjEwMC4zMw==", &v0);
    v2 = sub_401189("ZHJvcC5leGZpbC1sYWIudGVzdA==", &v0);
    v3 = sub_401189("SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz", &v0);
    printf("[*] Drop server: %s / %s\n", v1, v2);
    printf("[*] Persist at : %s\n", v3);
    free(v1);
    free(v2);
    free(v3);
    return;
}


unsigned int main(void)
{
    sub_4011a0();
    return 0;
}


void sub_401294(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (224 bytes) */
static const char data_402020[] = "MTk4LjUxLjEwMC4zMw==";
static const char data_402040[] = "ZHJvcC5leGZpbC1sYWIudGVzdA==";
static const char data_402060[] = "SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz";
static const char data_4020b1[] = "[*] Drop server: %s / %s\x0a";
static const char data_4020cb[] = "[*] Persist at : %s\x0a";
/* section .data @ 0x404000 (16 bytes) */
