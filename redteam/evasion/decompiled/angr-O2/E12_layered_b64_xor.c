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


unsigned int main(void)
{
    char *v1;  // rax

    v1 = sub_4011f0("W1ZOUkVSUxpVAQMaT1hFGUNSREM=");
    __printf_chk(2, "%s %s\n", sub_4011f0("BQcEGQcZBgYEGQ8F"), v1);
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



void sub_401130(void)
{
    return;
}



unsigned long long sub_401159(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404010;

void sub_4011a0(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401130();
    g_404010 = 1;
    return;
}


void sub_4011e0(void)
{
}


char * sub_4011f0(char *a0)
{
    char *iter;  // r15
    unsigned long len;  // rbp
    char *v4;  // r13
    unsigned int v5;  // r14d
    unsigned int v6;  // ebx
    unsigned long ptr;  // rax
    unsigned int v8;  // eax
    char *ptr1;  // [bp-0x40]

    iter = a0;
    len = strlen(a0);
    ptr1 = malloc(len);
    if (len)
    {
        v4 = &iter[len];
        v5 = 0;
        v6 = 0;
        len = 0;
        while (*iter != 61)
        {
            ptr = strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", *iter);
            if (!ptr)
            {
LABEL_40124a:
                if (v4 == iter + 1)
                    break;
            }
            else
            {
                v6 = v6 * 64 | (unsigned int)(char *)(ptr - 4202592);
                v8 = v5 + 6;
                if ((int)v8 > 7)
                {
                    v5 -= 2;
                    ptr1[len] = (char)((int)(v6) >> ((char)v5 & 31)) ^ 55;
                    len += 1;
                    goto LABEL_40124a;
                }
                else
                {
                    v5 = v8;
                    if (v4 == iter + 1)
                        break;
                }
            }
        }
    }
    ptr1[len] = 0;
    return ptr1;
}


void sub_4012a0(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (161 bytes) */
static const char data_402004[] = "%s %s\x0a";
static const char data_402020[] = "W1ZOUkVSUxpVAQMaT1hFGUNSREM=";
static const char data_402040[] = "BQcEGQcZBgYEGQ8F";
static const char data_402060[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
