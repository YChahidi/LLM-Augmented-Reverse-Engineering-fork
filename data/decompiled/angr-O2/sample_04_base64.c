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


extern unsigned long long g_403f98;
extern unsigned long long g_403fa0;

void sub_401020(void)
{
    unsigned long v0;  // [bp-0x8]

    v0 = g_403f98;
    goto *((void *)(g_403fa0));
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


void sub_401070(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 4;
    sub_401020();
    return;
}


void sub_401080(void)
{
    unsigned long long v0;  // [bp-0x8]

    v0 = 5;
    sub_401020();
    return;
}


unsigned int main(void)
{
    sub_401320();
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



void sub_401150(void)
{
    return;
}



unsigned long long sub_401179(void)
{
    return 0;
}


extern unsigned long long g_403ff8;
extern long long g_404008;
extern char g_404010;

void sub_4011c0(void)
{
    if (g_404010)
        return;
    if (g_403ff8)
        __cxa_finalize(g_404008);
    sub_401150();
    g_404010 = 1;
    return;
}


void sub_401200(void)
{
}


char * sub_401210(char *a0, void* a1)
{
    char *iter;  // r13
    unsigned long len;  // rbp
    char *ptr;  // rax
    char *v6;  // r12
    unsigned int v7;  // r14d
    unsigned int v8;  // ebx
    unsigned long ptr1;  // rax
    unsigned int v10;  // eax
    char *v0;  // [bp-0x50]
    char *v1;  // [bp-0x48]

    iter = a0;
    len = strlen(a0);
    ptr = malloc((len * 3 >> 2) + 1);
    v1 = ptr;
    if (!ptr)
        return v1;
    if (len)
    {
        v6 = v1;
        v7 = 0;
        v8 = 0;
        v0 = &iter[len];
        len = 0;
        while (1)
        {
            ptr = v6;
            if (*iter == 61)
                break;
            ptr1 = strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", *iter);
            if (!ptr1 || (int)(unsigned int)(char *)((ptr1 & 0xffffffff) - 4202720) < 0)
            {
LABEL_40129c:
                iter += 1;
                if (iter != v0)
                    continue;
                goto LABEL_4012ef;
            }
            else
            {
                v10 = v7 + 6;
                v8 = v8 * 64 | (unsigned int)(char *)(ptr1 - 4202720);
                if ((int)v10 > 7)
                {
                    v7 -= 2;
                    len += 1;
                    *v6 = (int)(v8) >> ((char)v7 & 31);
                    v6 = &v1[len];
                    goto LABEL_40129c;
                }
                else
                {
                    v7 = v10;
                    iter += 1;
                    if (iter == v0)
                    {
LABEL_4012ef:
                        ptr = v6;
                        break;
                    }
                }
            }
        }
    }
    *ptr = 0;
    if (!a1)
        return v1;
    *(unsigned long *)a1 = len;
    return v1;
}


void sub_401320(void)
{
    void* v2;  // rbp
    void* v3;  // rbx
    void* v4;  // r12
    char v0;  // [bp-0x28]

    v2 = sub_401210("MTk4LjUxLjEwMC4zMw==", &v0);
    v3 = sub_401210("ZHJvcC5leGZpbC1sYWIudGVzdA==", &v0);
    v4 = sub_401210("SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz", &v0);
    __printf_chk(2, "[*] Drop server: %s / %s\n", v2, v3);
    __printf_chk(2, "[*] Persist at : %s\n", v4);
    free(v2);
    free(v3);
    free(v4);
    return;
}


void sub_4013dc(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (289 bytes) */
static const char data_402004[] = "[*] Drop server: %s / %s\x0a";
static const char data_40201e[] = "[*] Persist at : %s\x0a";
static const char data_402040[] = "SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz";
static const char data_4020a0[] = "ZHJvcC5leGZpbC1sYWIudGVzdA==";
static const char data_4020c0[] = "MTk4LjUxLjEwMC4zMw==";
static const char data_4020e0[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
