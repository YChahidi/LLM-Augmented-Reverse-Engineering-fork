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


unsigned int main(void)
{
    sub_4011d0();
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
extern char g_404035;

void sub_401140(void)
{
    if (g_404035)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_4010d0();
    g_404035 = 1;
    return;
}


void sub_401180(void)
{
}


char * sub_401190(char *iter, unsigned long long a1)
{
    char *v1;  // rax
    char *v2;  // rax

    if (!a1)
        return v2;
    v1 = &iter[a1];
    if (a1 & 1)
    {
        *iter = *iter ^ 66;
        iter += 1;
        if (iter == v1)
            return v1;
    }
    do
    {
        *iter = *iter ^ 66;
        iter[1] = iter[1] ^ 66;
        iter += 2;
    } while (iter != v1);
    return v1;
}


extern uint128_t g_404010;
extern unsigned int g_404020;
extern unsigned long long g_404028;
extern unsigned long long g_40402d;

void sub_4011d0(void)
{
    unsigned int *node;  // rax
    char *iter;  // rax
    uint104_t v0;  // [bp-0x78], Other Possible Types: unsigned long
    char v1[16];  // [bp-0x58], Other Possible Types: uint128_t
    unsigned int v2;  // [bp-0x48]

    v1 = g_404010;
    v0 = _INSERT(CONCAT(v0, 0), 0, g_404028);
    *(unsigned long long *)((char *)&v0 + 5) = g_40402d;
    v2 = g_404020;
    node = &v0;
    do
    {
        *node = *node ^ 0x42424242;
        node += 1;
    } while (node != (char *)&v0 + 12);
    v1 = (char[16])(v1 ^ 66);
    iter = &v1[1];
    do
    {
        *iter = *iter ^ 66;
        iter[1] = iter[1] ^ 66;
        iter += 2;
    } while ((char *)&v2 + 3 != iter);
    __printf_chk(2, "[*] Stage2 C2 : %s / %s\n", &v0, v1);
    __printf_chk(2, "[*] Persist   : %s\n", "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\NetHelper");
    return;
}


void sub_40129c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (117 bytes) */
static const char data_402004[] = "[*] Stage2 C2 : %s / %s\x0a";
static const char data_40201d[] = "[*] Persist   : %s\x0a";
static const char data_402038[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\NetHelper";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (53 bytes) */
static const char data_404010[] = "16#%'pl#26o1+/l6'16";
static const char data_404028[] = "prqlrlssqlss";
/* bytes 404008:084040 */
