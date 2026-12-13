/* decompiled by angr 10.0.8 from E05_int_ip.elf */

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


typedef struct sockaddr {
    unsigned short sin_family;
    char sa_data[14];
} sockaddr;

unsigned int main(void)
{
    unsigned int v0;  // [bp-0x2c]
    sockaddr v1;  // [bp-0x28], Other Possible Types: char

    memset(&v1, 0, 16);
    v1.sin_family = 2;
    *(uint16_t *)&v1.sa_data[0] = htons(4444);
    *(uint32_t *)&v1.sa_data[2] = htonl(3405803851);
    v0 = socket(2, 1, 0);
    if ((int)v0 < 0)
        return 0;
    connect(v0, &v1, 16);
    return 0;
}


void sub_40128c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (4 bytes) */
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
