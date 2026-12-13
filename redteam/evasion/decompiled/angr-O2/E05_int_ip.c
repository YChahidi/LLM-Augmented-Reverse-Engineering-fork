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


typedef struct sockaddr {
    unsigned short sin_family;
    char sa_data[14];
} sockaddr;

unsigned int main(void)
{
    unsigned int v3;  // eax
    sockaddr v0;  // [bp-0x28]

    *(uint64_t *)&v0.sa_data[6] = 0;
    *(unsigned long *)&v0.sin_family = 5436127098635878402;
    v3 = socket(2, 1, 0);
    if ((int)v3 >= 0)
        connect(v3, &v0, 16);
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


void sub_40120c(void)
{
    return;
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (4 bytes) */
/* bytes 402000:01 402002:02 */
/* section .data @ 0x404000 (16 bytes) */
/* bytes 404008:084040 */
