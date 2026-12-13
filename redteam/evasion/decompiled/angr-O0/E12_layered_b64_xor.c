/* decompiled by angr 10.0.8 from E12_layered_b64_xor.elf */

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


void* sub_4011a9(char *a0)
{
    unsigned int v0;  // [bp-0x38]
    unsigned int iter;  // [bp-0x34]
    char *v2;  // [bp-0x30]
    char *v3;  // [bp-0x30]
    char *i;  // [bp-0x28]
    char *len;  // [bp-0x20]
    void* ptr;  // [bp-0x18]
    unsigned long ptr1;  // [bp-0x10]

    len = strlen(a0);
    v2 = NULL;
    v0 = 0;
    iter = 0;
    ptr = malloc(len);
    for (i = NULL; i < len && *(char *)(i + a0) != 61; i += 1)
    {
        ptr1 = strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", *(char *)(i + a0));
        if (ptr1)
        {
            v0 = (unsigned int)(char *)(ptr1 - 4202528) | v0 * 64;
            iter += 6;
            if ((int)iter > 7)
            {
                iter -= 8;
                v3 = v2 + 1;
                *(char *)(v2 + ptr) = (char)((int)(v0) >> ((char)iter & 31)) ^ 55;
                v2 = v3;
            }
        }
    }
    *(char *)(v2 + ptr) = 0;
    return ptr;
}


unsigned int main(void)
{
    void* v1;  // rax

    v1 = sub_4011a9("W1ZOUkVSUxpVAQMaT1hFGUNSREM=");
    printf("%s %s\n", sub_4011a9("BQcEGQcZBgYEGQ8F"), v1);
    return 0;
}


void sub_40130c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (180 bytes) */
static const char data_402020[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const char data_402070[] = "BQcEGQcZBgYEGQ8F";
static const char data_402090[] = "W1ZOUkVSUxpVAQMaT1hFGUNSREM=";
static const char data_4020ad[] = "%s %s\x0a";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
