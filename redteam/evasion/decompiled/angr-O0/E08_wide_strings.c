/* decompiled by angr 10.0.8 from E08_wide_strings.exe */

typedef struct st_140001010_0 {
    unsigned int field_0;
    char padding_4[20];
    unsigned short field_18;
    char padding_1a[90];
    unsigned int field_74;
    char padding_78[12];
    unsigned int field_84;
    char padding_88[96];
    unsigned int field_e8;
    char padding_ec[12];
    unsigned int field_f8;
} st_140001010_0;

extern unsigned short g_140000000;
extern int g_14000003c;
extern unsigned int g_140008050;
extern unsigned int g_14000c00c;
extern unsigned int g_14000c070;
extern unsigned int g_14000c074;
extern unsigned int g_14000c078;
extern unsigned int g_14000c080;
extern unsigned int g_14000c090;
extern unsigned int g_14000c0c0;

unsigned int sub_140001010(void)
{
    unsigned int v1;  // ecx
    st_140001010_0 *v2;  // rax
    unsigned int *v3;  // rax
    unsigned int *v4;  // rax

    v1 = 0;
    g_14000c078 = 1;
    g_14000c074 = 1;
    g_14000c070 = 1;
    if (g_140000000 == 23117)
    {
        v2 = (char *)&g_140000000 + g_14000003c;
        if (v2->field_0 == 17744)
        {
            if (v2->field_18 != 267)
            {
                if (v2->field_18 == 523 && v2->field_84 > 14)
                    v1 = v2->field_f8 != 0;
            }
            else
            {
                if (v2->field_74 > 14)
                    v1 = v2->field_e8 != 0;
            }
        }
    }
    g_14000c00c = v1;
    if (g_14000c090)
        __set_app_type(2);
    else
        __set_app_type(1);
    v3 = sub_1400073a0();
    *v3 = g_14000c0c0;
    v4 = sub_1400073b0();
    *v4 = g_14000c080;
    sub_140001610();
    if (g_140008050 == 1)
        sub_140001d80(sub_1400016f0);
    return 0;
}


extern unsigned int g_14000c004;
extern long long g_14000c018;
extern long long g_14000c020;
extern long long g_14000c028;
extern unsigned int g_14000c050;
extern unsigned int g_14000c060;

void sub_140001140(void)
{
    g_14000c004 = g_14000c060;
    __getmainargs(&g_14000c028, &g_14000c020, &g_14000c018, g_14000c050, &g_14000c004);
    return;
}


typedef struct st_140001190_2 {
    unsigned long long field_0;
} st_140001190_2;

typedef struct st_140001190_1 {
    void* field_0;
} st_140001190_1;

extern unsigned int g_14000c008;
extern unsigned int g_14000c00c;
extern int g_14000c010;
extern unsigned long long g_14000c018;
extern st_140001190_1 *g_14000c020;
extern int g_14000c028;
extern unsigned long long g_14000c040;
extern unsigned int g_14000c048;
extern unsigned long long g_14000c0d0;
extern st_140001190_2 *__imp___initenv;
extern long long g_14000e000;
extern long long g_14000e010;
extern long long g_14000e018;
extern long long g_14000e028;

int sub_140001190(void)
{
    unsigned long v1;  // gs
    unsigned long long v2;  // 4098
    unsigned long n;  // rsi
    void* ptr;  // rax
    unsigned long long v13;  // rbx
    void* *v14;  // rdi
    unsigned long long v3;  // rax
    unsigned int v4;  // edi
    unsigned long long v5;  // rdi
    void* *ptr1;  // rax
    void* *v7;  // r13
    void* *v8;  // r12
    unsigned long long i;  // rdi
    unsigned long long v10;  // rbx

    while (1)
    {
        v2 = InterlockedCompareExchange64(&g_14000c040, *(long long *)(*(long long *)(v1 + 48) + 8), 0);
        v3 = (0 == v2 ? 0 : v2);
        if (!v3)
        {
            v4 = 0;
            if (g_14000c048 == 1)
                goto LABEL_14000134f;
            goto LABEL_1400011f2;
        }
        else if (*(long long *)(*(long long *)(v1 + 48) + 8) != v3)
        {
            Sleep(1000);
        }
        else
        {
            v4 = 1;
            if (g_14000c048 == 1)
            {
LABEL_14000134f:
                _amsg_exit(31);
                if (g_14000c048 == 1)
                {
LABEL_140001364:
                    _initterm(&g_14000e000, &g_14000e010);
                    g_14000c048 = 2;
                    if (v4)
                        break;
LABEL_140001385:
                    InterlockedExchange64(&g_14000c040, 0);
                }
LABEL_140001211:
                if (v4)
                    break;
                else
                    goto LABEL_140001385;
            }
LABEL_1400011f2:
            if (g_14000c048)
            {
                g_14000c008 = 1;
            }
            else
            {
                g_14000c048 = 1;
                _initterm(&g_14000e018, &g_14000e028);
            }
            if (g_14000c048 == 1)
                goto LABEL_140001364;
            goto LABEL_140001211;
        }
    }
    sub_140001650(0, 2, 0);
    sub_1400019e0();
    g_14000c0d0 = SetUnhandledExceptionFilter(sub_140001d90);
    sub_1400074b0(sub_140001000);
    sub_1400017f0();
    v5 = (g_14000c028 + 1) * 8;
    ptr1 = malloc(v5);
    v7 = g_14000c020;
    v8 = ptr1;
    if (g_14000c028 > 0)
    {
        i = v5 - 8;
        v10 = 0;
        do
        {
            n = strlen(*(long long *)((char *)v7 + v10)) + 1;
            ptr = malloc(n);
            *(void* *)((char *)v8 + v10) = ptr;
            v13 = v10 + 8;
            memcpy(ptr, *(long long *)((char *)v7 + v10), n);
            v10 = v13;
        } while (i != v10);
        v14 = i + (char *)v8;
    }
    else
    {
        v14 = v8;
    }
    *v14 = NULL;
    g_14000c020 = v8;
    sub_1400015f0();
    *(unsigned long long *)__imp___initenv = g_14000c018;
    g_14000c010 = sub_1400014d4();
    if (!g_14000c00c)
        exit(g_14000c010); /* do not return */
    if (g_14000c008)
        return g_14000c010;
    _cexit();
    return g_14000c010;
}


extern unsigned int g_14000c090;

int sub_1400013e0(void)
{
    g_14000c090 = 1;
    return sub_140001190();
}


extern unsigned int g_14000c090;

int _start(void)
{
    g_14000c090 = 0;
    return sub_140001190();
}


long long sub_140001440(unsigned long a0)
{
    return -((unsigned long long)_onexit() < 1);
}


long long sub_140001460(void)
{
    return sub_140001440(sub_140001470);
}


int sub_140001480(void* a0, unsigned long a1, unsigned long long a2, unsigned long long a3)
{
    char *v0;  // [bp-0x28]
    unsigned int v1;  // [bp-0x1c]
    unsigned long v3;  // [bp+0x10]
    unsigned long long v4;  // [bp+0x18]
    unsigned long long v5;  // [bp+0x20]

    v3 = a1;
    v4 = a2;
    v5 = a3;
    v0 = &v3;
    v1 = sub_140002630(sub_1400074c0(1), a0, v0);
    return v1;
}


extern unsigned int g_140008000;
extern unsigned long long g_140008008;
extern unsigned long long g_140008010;

unsigned int sub_1400014d4(unsigned long a0, unsigned long a1, unsigned long a2)
{
    sub_1400015f0();
    sub_140001480(L"%ls %ls %ls\n", *(long long *)&g_140008000, g_140008008, g_140008010);
    return 0;
}


typedef struct st_140001520_0 {
    unsigned long long field_0;
} st_140001520_0;

typedef struct st_140001520_1 {
    struct st_140001520_0 *field_0;
    struct st_140001520_0 *field_8;
} st_140001520_1;

extern st_140001520_1 *g_140008020;

unsigned long long * sub_140001520(void)
{
    unsigned long long *i;  // rax

    i = g_140008020->field_0;
    if (!i)
        return i;
    do
    {
        i();
        i = g_140008020->field_8;
        g_140008020 = &g_140008020->field_8;
    } while (i);
    return i;
}


typedef struct st_140001563_0 {
    unsigned long long field_0;
} st_140001563_0;

extern struct st_140001563_0 *g_1400079b0[];

long long sub_140001563(void)
{
    unsigned long long v5;  // rsi
    unsigned long long v6;  // rbx
    unsigned int v7;  // ecx
    unsigned long long v8;  // rax
    unsigned long v10;  // rax
    unsigned long v11;  // rcx
    st_140001563_0 **i;  // rbx
    unsigned long v13;  // rcx
    unsigned long long v0;  // [bp-0x18]
    unsigned long long v1;  // [bp-0x10]
    char *v2;  // [bp-0x8]
    char v3;  // [bp+0x0]

    v2 = &v3;
    v1 = v5;
    v0 = v6;
    v7 = 0xffffffff;
    v8 = 0;
    do
    {
        v7 = v8;
        v8 = (unsigned int)v8 + 1;
    } while (g_1400079b0[v8]);
    if (v7)
    {
        v10 = v7;
        v11 = v7 - 1;
        i = &g_1400079b0[v10];
        v13 = v11;
        do
        {
            (*i)(v13);
            i = (char *)i - 8;
        } while (i != (v10 - v11) * 8 + 5368740264);
    }
    return sub_140001440(sub_140001520);
}


extern unsigned int g_14000c030;

void sub_1400015f0(void)
{
    if (g_14000c030)
        return;
    g_14000c030 = 1;
}


unsigned int sub_140001620(long long a0, unsigned long long a1)
{
    if ((unsigned int)a1 != 3 && (unsigned int)a1)
        return 1;
    sub_1400020f0(a0, a1);
    return 1;
}


typedef struct st_140001650_0 {
    unsigned long long field_0;
} st_140001650_0;

extern unsigned int g_140008040;
extern st_140001650_0 *g_14000e058;

unsigned int sub_140001650(long long a0, unsigned long long a1)
{
    st_140001650_0 **v1;  // rbx

    if (g_140008040 != 2)
        g_140008040 = 2;
    if ((unsigned int)a1 == 2)
    {
        v1 = &g_14000e058;
        return 1;
    }
    if ((unsigned int)a1 != 1)
        return 1;
    sub_1400020f0(a0, a1);
    return 1;
}


typedef struct FILE {
} FILE;

typedef struct st_1400016f0_0 {
    unsigned int field_0;
    char padding_4[4];
    char *field_8;
    double field_10;
    double field_18;
    double field_20;
} st_1400016f0_0;


unsigned int sub_1400016f0(st_1400016f0_0 *a0)
{
    char *v1;  // rbx
    FILE *v2;  // rax

    switch (a0->field_0)
    {
    case 1:
        v1 = "Argument domain error (DOMAIN)";
        break;
    case 2:
        v1 = "Argument singularity (SIGN)";
        break;
    case 3:
        v1 = "Overflow range error (OVERFLOW)";
        break;
    case 4:
        v1 = "The result is too small to be represented (UNDERFLOW)";
        break;
    case 5:
        v1 = "Total loss of significance (TLOSS)";
        break;
    case 6:
        v1 = "Partial loss of significance (PLOSS)";
        break;
    default:
        v1 = "Unknown error";
        break;
    }
    v2 = sub_1400074c0(2);
    fprintf(v2, "_matherr(): %s in %s(%g, %g)  (retval=%g)\n", v1, a0->field_8, a0->field_10, a0->field_18, a0->field_20);
    return 0;
}


void sub_140001800(char *a0, unsigned long a1, unsigned long long a2, unsigned long long a3)
{
    unsigned long long v7;  // rsi
    unsigned long long v8;  // rbx
    char *v0;  // [bp-0x20]
    unsigned long long v1;  // [bp-0x18]
    unsigned long long v2;  // [bp-0x10]
    unsigned long v4;  // [bp+0x10]
    unsigned long long v5;  // [bp+0x18]
    unsigned long long v6;  // [bp+0x20]

    v2 = v7;
    v1 = v8;
    v4 = a1;
    v5 = a2;
    v6 = a3;
    v0 = &v4;
    fwrite("Mingw-w64 runtime failure:\n", 1, 27, sub_1400074c0(2));
    vfprintf(sub_1400074c0(2), a0, v0);
    abort(); /* do not return */
}


typedef struct st_140001870_2 {
    char padding_0[8];
    unsigned int field_8;
    unsigned int field_c;
} st_140001870_2;

typedef struct st_140001870_1 {
    unsigned int field_0;
    char padding_4[28];
    struct st_140001870_2 *field_20;
} st_140001870_1;

typedef struct MEMORY_BASIC_INFORMATION {
    void* BaseAddress;
    void* AllocationBase;
    enum PAGE_PROTECTION_FLAGS AllocationProtect;
    UIntPtr RegionSize;
    enum VIRTUAL_ALLOCATION_TYPE State;
    enum PAGE_PROTECTION_FLAGS Protect;
    enum PAGE_TYPE Type;
} MEMORY_BASIC_INFORMATION;

typedef struct st_140001870_3 {
    unsigned long long field_0;
} st_140001870_3;

extern int g_14000c0a4;
extern void* g_14000c0a8;
extern st_140001870_3 *__imp_VirtualProtect;

unsigned long long * sub_140001870(unsigned long a0)
{
    unsigned long v2;  // rsi
    int v3;  // r9d
    unsigned long long *v12;  // rax
    unsigned long long *v13;  // rbx
    unsigned long long v15;  // r8
    unsigned long long v16;  // r9
    unsigned long long v17;  // r9
    unsigned long long v18;  // r8
    unsigned long long v19;  // r9
    unsigned long long *v4;  // rax
    unsigned int *v6;  // rdi
    unsigned long long v7;  // rbx
    st_140001870_1 *v8;  // rax
    unsigned long long v9;  // rax
    void* v10;  // rcx
    MEMORY_BASIC_INFORMATION v0;  // [bp-0x58]

    v2 = g_14000c0a4;
    if (g_14000c0a4 > 0)
    {
        v3 = 0;
        v4 = g_14000c0a8 + 24;
        do
        {
            if (a0 >= *v4 && a0 < *v4 + *(int *)(v4[1] + 8))
                return v4;
            v3 += 1;
            v4 += 5;
        } while (v3 != g_14000c0a4);
    }
    else
    {
        v2 = 0;
    }
    v6 = sub_140002320(a0);
    if (!v6)
        sub_140001800("Address %p has no image-section", a0, v18, v19); /* do not return */
    v7 = v2 * 40;
    v8 = g_14000c0a8 + v7;
    v8->field_20 = v6;
    v8->field_0 = 0;
    v9 = sub_140002460();
    v10 = v9 + v6[3];
    *(void* *)((char *)g_14000c0a8 + v7 + 24) = v10;
    if (!VirtualQuery(v10, &v0, 0x30))
        sub_140001800("  VirtualQuery failed for %d bytes at address %p", v6[2], *(long long *)((char *)g_14000c0a8 + v7 + 24), v17); /* do not return */
    v12 = (unsigned long long)v0.Protect;
    if ((unsigned int)(unsigned long long *)((char *)v12 - 4) & 0xfffffffb && (unsigned int)(unsigned long long *)((char *)v12 - 64) & 0xffffffbf)
    {
        v13 = v7 + g_14000c0a8;
        v13[1] = v0.BaseAddress;
        v13[2] = v0.RegionSize;
        v12 = __imp_VirtualProtect();
        if (!(unsigned int)v12)
            sub_140001800("  VirtualProtect failed with code 0x%x", (unsigned long long)GetLastError() & 0xffffffff, v15, v16); /* do not return */
    }
    g_14000c0a4 = g_14000c0a4 + 1;
    return v12;
}


extern unsigned int g_140009e80;
extern int g_14000c0a0;
extern int g_14000c0a4;
extern unsigned long long g_14000c0a8;

void* sub_1400019e0(void)
{
    void* v4;  // rax
    long long v5;  // rcx
    unsigned long long v6;  // rax
    unsigned int *v7;  // rbx
    void* v8;  // rax
    char v0;  // [bp-0x88]

    if (!g_14000c0a0)
    {
        g_14000c0a0 = 1;
        sub_1400023a0();
        v6 = sub_1400025f0(v5);
        v7 = &g_140009e80;
        g_14000c0a4 = 0;
        rsp = (int)&(&v0)[-1 * v6];
        g_14000c0a8 = rsp + 48;
        v8 = NULL;
        return NULL;
    }
    return v4;
}


typedef struct st_140001d3c_0 {
    unsigned long long field_0;
} st_140001d3c_0;

extern st_140001d3c_0 *g_14000c0b0;

double sub_140001d3c(unsigned int a0, unsigned long long a1, double a2, double a3, unsigned long long a4)
{
    unsigned long long v5;  // xmm0lq
    unsigned int v0;  // [bp-0x38]
    unsigned long long v1;  // [bp-0x30]
    uint128_t v2;  // [bp-0x28]
    unsigned long long v3;  // [bp-0x18]

    if (!g_14000c0b0)
        return v5;
    v0 = a0;
    v1 = a1;
    v2 = CONCAT(a3, a2);
    v3 = a4;
    g_14000c0b0(&v0);
    return a4;
}


extern unsigned long long g_14000c0b0;

void sub_140001d80(unsigned long a0)
{
    g_14000c0b0 = a0;
    __setusermatherr();
    return;
}


typedef struct st_140001d90_0 {
    unsigned int field_0;
    char field_4;
} st_140001d90_0;

extern unsigned long long g_14000c0d0;

unsigned long long sub_140001d90(st_140001d90_0 **a0)
{
    unsigned int v1;  // eax
    unsigned long long *v2;  // rax
    unsigned long long *v3;  // rax
    unsigned long long *v4;  // rax

    v1 = *a0->field_0;
    if ((v1 & 0x20ffffff) == 541541187 && !(*a0->field_4 & 1))
        return 0xffffffff;
    if (v1 > 0xc0000096)
    {
LABEL_140001e07:
        if (!g_14000c0d0)
            return 0;
        goto *((void *)(g_14000c0d0));
    }
    else if (v1 > 0xc000008b)
    {
        switch (v1)
        {
        case -1073741683: case -1073741682: case -1073741681: case -1073741680: case -1073741679: case -1073741677:
            v2 = signal(8, NULL);
            if (v2 != 0x1)
                goto LABEL_140001dfe;
            signal(8, 0x1);
            sub_1400017f0();
            break;
        case -1073741676:
            v2 = signal(8, NULL);
            if (v2 != 0x1)
            {
LABEL_140001dfe:
                if (!v2)
                    goto LABEL_140001e07;
                v2(8);
                break;
            }
            else
            {
                signal(8, 0x1);
                break;
            }
        case -1073741674:
LABEL_140001e3b:
            v3 = signal(4, NULL);
            if (v3 != 0x1)
            {
                if (!v3)
                    goto LABEL_140001e07;
                v3(4);
                break;
            }
            else
            {
                signal(4, 0x1);
                break;
            }
        default:
            break;
        }
    }
    else if (v1 == 0xc0000005)
    {
        v4 = signal(11, NULL);
        if (v4 == 0x1)
        {
            signal(11, 0x1);
            return 0xffffffff;
        }
        if (v4)
        {
            v4(11);
            return 0xffffffff;
        }
    }
    else if (v1 > 0xc0000005)
    {
        if (v1 == 0xc0000008)
            return 0xffffffff;
        if (v1 == 0xc000001d)
            goto LABEL_140001e3b;
        goto LABEL_140001e07;
    }
    else if (v1 == 0x80000002)
    {
        return 0xffffffff;
    }
    return 0xffffffff;
}


typedef struct st_140001f50_0 {
    unsigned int field_0;
    char padding_4[4];
    struct st_140001f50_1 *field_8;
    struct st_140001f50_0 *field_10;
} st_140001f50_0;

typedef struct st_140001f50_1 {
    unsigned long long field_0;
} st_140001f50_1;

typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern st_140001f50_0 *g_14000c0e0;
extern struct_g_14000c100 g_14000c100;

void sub_140001f50(void)
{
    st_140001f50_0 *v1;  // rbx
    st_140001f50_0 *v2;  // rbx
    void* v3;  // rsi
    unsigned int v4;  // eax

    EnterCriticalSection(&g_14000c100.DebugInfo);
    v1 = g_14000c0e0;
    if (g_14000c0e0)
    {
        do
        {
            v2 = v1;
            v3 = TlsGetValue(v2->field_0);
            v4 = (unsigned long long)GetLastError();
            if (v3 && !v4)
                v2->field_8(v3);
            v1 = v2->field_10;
        } while (v2->field_10);
    }
    LeaveCriticalSection(&g_14000c100.DebugInfo);
    return;
}


typedef struct st_140001fd0_0 {
    unsigned int field_0;
    char padding_4[4];
    unsigned long long field_8;
    unsigned long long field_10;
} st_140001fd0_0;

typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern unsigned long long g_14000c0e0;
extern unsigned int g_14000c0e8;
extern struct_g_14000c100 g_14000c100;

unsigned int sub_140001fd0(unsigned int a0, unsigned long a1)
{
    st_140001fd0_0 *ptr;  // rbx
    unsigned long long v2;  // rax

    if (!g_14000c0e8)
        return 0;
    ptr = calloc(1, 24);
    if (!ptr)
        return 0xffffffff;
    ptr->field_8 = a1;
    ptr->field_0 = a0;
    EnterCriticalSection(&g_14000c100.DebugInfo);
    v2 = g_14000c0e0;
    g_14000c0e0 = ptr;
    ptr->field_10 = v2;
    LeaveCriticalSection(&g_14000c100.DebugInfo);
    return 0;
}


typedef struct st_140002050_0 {
    unsigned int field_0;
    char padding_4[12];
    struct st_140002050_0 *field_10;
} st_140002050_0;

typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern st_140002050_0 *g_14000c0e0;
extern unsigned int g_14000c0e8;
extern struct_g_14000c100 g_14000c100;

unsigned int sub_140002050(unsigned int a0)
{
    st_140002050_0 *ptr;  // rcx
    st_140002050_0 *v2;  // rdx
    st_140002050_0 *v3;  // rax

    if (!g_14000c0e8)
        return 0;
    EnterCriticalSection(&g_14000c100.DebugInfo);
    ptr = g_14000c0e0;
    if (g_14000c0e0)
    {
        v2 = NULL;
        while (1)
        {
            v3 = ptr->field_10;
            if (ptr->field_0 != a0)
            {
                if (!v3)
                    break;
                ptr = v3;
                v2 = ptr;
            }
            else
            {
                if (v2)
                    v2->field_10 = v3;
                else
                    g_14000c0e0 = v3;
                free(ptr);
                break;
            }
        }
    }
    LeaveCriticalSection(&g_14000c100.DebugInfo);
    return 0;
}


typedef struct st_1400020f0_0 {
    char padding_0[16];
    struct st_1400020f0_0 *field_10;
} st_1400020f0_0;

typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern st_1400020f0_0 *g_14000c0e0;
extern unsigned int g_14000c0e8;
extern struct_g_14000c100 g_14000c100;

unsigned int sub_1400020f0(unsigned long a0, unsigned int a1)
{
    st_1400020f0_0 *v1;  // rbx
    st_1400020f0_0 *ptr;  // rbx
    st_1400020f0_0 *v3;  // rbx

    if (a1 == 2)
    {
        sub_1400017f0();
        return 1;
    }
    else if (a1 <= 2)
    {
        if (a1)
        {
            if (!g_14000c0e8)
                InitializeCriticalSection(&g_14000c100.DebugInfo);
            g_14000c0e8 = 1;
            return 1;
        }
        else
        {
            if (g_14000c0e8)
                sub_140001f50();
            if (g_14000c0e8 != 1)
                return 1;
            v1 = g_14000c0e0;
            if (g_14000c0e0)
            {
                do
                {
                    ptr = v1;
                    v3 = ptr->field_10;
                    free(ptr);
                    v1 = v3;
                } while (ptr->field_10);
            }
            g_14000c0e0 = 0;
            g_14000c0e8 = 0;
            DeleteCriticalSection(&g_14000c100.DebugInfo);
            return 1;
        }
    }
    else
    {
        if (a1 != 3)
        {
            return 1;
        }
        else if (!g_14000c0e8)
        {
            return 1;
        }
        else
        {
            sub_140001f50();
            return 1;
        }
    }
}


unsigned int sub_1400021f0(void* a0)
{
    void* v1;  // rcx

    if (*(short *)a0 != 23117)
        return 0;
    v1 = a0 + (int)a0[60];
    if (*(int *)v1 == 17744)
        return (short)v1[24] == 523;
    return 0;
}


typedef struct st_140002220_0 {
    char padding_0[6];
    unsigned short field_6;
    char padding_8[12];
    unsigned short field_14;
    char padding_16[38];
    int field_3c;
} st_140002220_0;

typedef struct st_140002220_1 {
    char padding_0[8];
    unsigned int field_8;
} st_140002220_1;

st_140002220_1 * sub_140002220(st_140002220_0 *a0, unsigned long a1)
{
    st_140002220_0 *v1;  // rcx
    unsigned int v2;  // r8d
    st_140002220_1 *v3;  // rax
    st_140002220_1 *v4;  // rax
    unsigned long v5;  // r8

    v1 = &a0->padding_0[a0->field_3c];
    v2 = v1->field_6;
    v3 = &v1->padding_0[v1->field_14 + 24];
    if ((unsigned short)v2)
    {
        v4 = v3;
        do
        {
            v5 = *(int *)&v4[1].padding_0[0];
            if (a1 >= v5 && a1 < (unsigned int)v5 + v4->field_8)
                return v4;
            v4 = &v4[3].padding_0[4];
        } while (v4 != (char *)v3 + 40 * v2);
    }
    return NULL;
}


typedef struct st_140002270_0 {
    unsigned int field_0;
    char padding_4[2];
    unsigned short field_6;
    char padding_8[12];
    unsigned short field_14;
    char padding_16[2];
    unsigned short field_18;
} st_140002270_0;

extern unsigned short g_140000000;
extern unsigned int g_14000003c;

char * sub_140002270(char *a0)
{
    st_140002270_0 *v1;  // rax
    char *v2;  // rbx
    unsigned int v3;  // edx
    char *v4;  // rbx

    if (strlen(a0) > 8)
    {
        return NULL;
    }
    else if (g_140000000 == 23117)
    {
        v1 = g_14000003c + (char *)&g_140000000;
        if (v1->field_0 != 17744)
        {
            return NULL;
        }
        else if (v1->field_18 == 523)
        {
            v2 = (char *)v1 + v1->field_14 + 24;
            v3 = v1->field_6;
            if (!(unsigned short)v3)
                return NULL;
            v4 = v2;
            while (strncmp(v4, a0, 8))
            {
                v4 += 40;
                if (v4 == &v2[40 * v3])
                    return NULL;
            }
            return v4;
        }
        else
        {
            return NULL;
        }
    }
    else
    {
        return NULL;
    }
}


typedef struct st_140002320_1 {
    unsigned int field_0;
    char padding_4[2];
    unsigned short field_6;
    char padding_8[12];
    unsigned short field_14;
    char padding_16[2];
    unsigned short field_18;
} st_140002320_1;

typedef struct st_140002320_0 {
    char padding_0[8];
    unsigned int field_8;
} st_140002320_0;

extern unsigned short g_140000000;
extern unsigned int g_14000003c;

st_140002320_0 * sub_140002320(unsigned long long a0)
{
    st_140002320_1 *v1;  // r8
    unsigned long long v2;  // rcx
    st_140002320_0 *v3;  // rax
    unsigned int v4;  // r8d
    st_140002320_0 *v5;  // rax
    unsigned long long v6;  // r8

    if (g_140000000 != 23117)
        return NULL;
    v1 = g_14000003c + (char *)&g_140000000;
    if (v1->field_0 != 17744)
    {
        return NULL;
    }
    else if (v1->field_18 != 523)
    {
        return NULL;
    }
    else
    {
        v2 = a0 - (char *)&g_140000000;
        v3 = (char *)v1 + v1->field_14 + 24;
        v4 = v1->field_6;
        if (!(unsigned short)v4)
            return NULL;
        v5 = v3;
        while (1)
        {
            v6 = *(int *)&v5[1].padding_0[0];
            if (v2 >= v6 && v2 < (unsigned int)v6 + v5->field_8)
                return v5;
            v5 = &v5[3].padding_0[4];
            if (v5 == (char *)v3 + 40 * v4)
                return NULL;
        }
    }
}


typedef struct st_1400023a0_0 {
    unsigned int field_0;
    char padding_4[2];
    unsigned short field_6;
    char padding_8[16];
    unsigned short field_18;
} st_1400023a0_0;

extern unsigned short g_140000000;
extern int g_14000003c;

unsigned int sub_1400023a0(void)
{
    st_1400023a0_0 *v1;  // rax

    if (g_140000000 != 23117)
        return 0;
    v1 = (char *)&g_140000000 + g_14000003c;
    if (v1->field_0 != 17744)
    {
        return 0;
    }
    else if (v1->field_18 != 523)
    {
        return 0;
    }
    else
    {
        return v1->field_6;
    }
}


typedef struct st_1400023e0_1 {
    unsigned int field_0;
    char padding_4[2];
    unsigned short field_6;
    char padding_8[12];
    unsigned short field_14;
    char padding_16[2];
    unsigned short field_18;
} st_1400023e0_1;

typedef struct st_1400023e0_0 {
    char padding_0[39];
    char field_27;
} st_1400023e0_0;

extern unsigned short g_140000000;
extern unsigned int g_14000003c;

st_1400023e0_0 * sub_1400023e0(unsigned long long a0)
{
    st_1400023e0_1 *v1;  // rdx
    unsigned int v2;  // r8d
    st_1400023e0_0 *v3;  // rax
    st_1400023e0_0 *v4;  // rax

    if (g_140000000 != 23117)
        return NULL;
    v1 = g_14000003c + (char *)&g_140000000;
    if (v1->field_0 != 17744)
    {
        return NULL;
    }
    else if (v1->field_18 != 523)
    {
        return NULL;
    }
    else
    {
        v2 = v1->field_6;
        v3 = (char *)v1 + v1->field_14 + 24;
        if (!(unsigned short)v2)
            return NULL;
        v4 = v3;
        while (1)
        {
            if (v4->field_27 & 32)
            {
                if (!a0)
                    return v4;
                a0 -= 1;
            }
            v4 += 1;
            if (&v3[v2] == v4)
                return NULL;
        }
    }
}


typedef struct st_140002460_0 {
    unsigned int field_0;
    char padding_4[20];
    unsigned short field_18;
} st_140002460_0;

extern unsigned short g_140000000;
extern unsigned int g_14000003c;

unsigned long long sub_140002460(void)
{
    st_140002460_0 *v1;  // rcx

    if (g_140000000 != 23117)
        return 0;
    v1 = g_14000003c + (char *)&g_140000000;
    if (v1->field_0 != 17744)
    {
        return 0;
    }
    else if (v1->field_18 == 523)
    {
        return &g_140000000;
    }
    else
    {
        return 0;
    }
}


typedef struct st_1400024a0_0 {
    unsigned int field_0;
    char padding_4[2];
    unsigned short field_6;
    char padding_8[12];
    unsigned short field_14;
    char padding_16[2];
    unsigned short field_18;
} st_1400024a0_0;

typedef struct st_1400024a0_1 {
    char padding_0[8];
    unsigned int field_8;
} st_1400024a0_1;

extern unsigned short g_140000000;
extern unsigned int g_14000003c;

unsigned int sub_1400024a0(unsigned long long a0)
{
    st_1400024a0_0 *v1;  // r8
    unsigned long long v2;  // rcx
    unsigned int v3;  // r9d
    st_1400024a0_1 *v4;  // rdx
    st_1400024a0_1 *v5;  // rdx
    unsigned long long v6;  // r8

    if (g_140000000 != 23117)
        return 0;
    v1 = g_14000003c + (char *)&g_140000000;
    if (v1->field_0 != 17744)
    {
        return 0;
    }
    else if (v1->field_18 != 523)
    {
        return 0;
    }
    else
    {
        v2 = a0 - (char *)&g_140000000;
        v3 = v1->field_6;
        v4 = (char *)v1 + v1->field_14 + 24;
        if (!(unsigned short)v3)
            return 0;
        v5 = v4;
        while (1)
        {
            v6 = *(int *)&v5[1].padding_0[0];
            if (v2 >= v6 && v2 < (unsigned int)v6 + v5->field_8)
                return (unsigned int)(~*(int *)&v5[3].padding_0[0]) >> 31;
            v5 = &v5[3].padding_0[4];
            if (v5 == (char *)v4 + 40 * v3)
                return 0;
        }
    }
}


typedef struct st_140002530_0 {
    unsigned int field_0;
    char padding_4[2];
    unsigned short field_6;
    char padding_8[12];
    unsigned short field_14;
    char padding_16[2];
    unsigned short field_18;
    char padding_1a[118];
    unsigned int field_90;
} st_140002530_0;

typedef struct st_140002530_1 {
    char padding_0[8];
    unsigned int field_8;
} st_140002530_1;

extern unsigned short g_140000000;
extern unsigned int g_14000003c;

unsigned long long sub_140002530(int a0)
{
    st_140002530_0 *v1;  // rcx
    unsigned long v2;  // rax
    unsigned int v3;  // r9d
    st_140002530_1 *v4;  // rdx
    st_140002530_1 *v5;  // rdx
    unsigned long v6;  // r8
    unsigned long v7;  // rax

    if (g_140000000 != 23117)
        return 0;
    v1 = g_14000003c + (char *)&g_140000000;
    if (v1->field_0 != 17744)
    {
        return 0;
    }
    else if (v1->field_18 != 523)
    {
        return 0;
    }
    else
    {
        v2 = v1->field_90;
        if (!(unsigned int)v2)
            return 0;
        v3 = v1->field_6;
        v4 = (char *)v1 + v1->field_14 + 24;
        if (!(unsigned short)v3)
            return 0;
        v5 = v4;
        while (1)
        {
            v6 = *(int *)&v5[1].padding_0[0];
            if (v2 >= v6 && v2 < (unsigned int)v6 + v5->field_8)
            {
                v7 = v2 + (char *)&g_140000000;
                while (1)
                {
                    if (!*(int *)(v7 + 4) && !*(int *)(v7 + 12))
                        return 0;
                    if (a0 <= 0)
                        return *(int *)(v7 + 12) + (char *)&g_140000000;
                    a0 -= 1;
                    v7 += 20;
                }
            }
            v5 = &v5[3].padding_0[4];
            if ((char *)v4 + 40 * v3 == v5)
                return 0;
        }
    }
}


long long sub_1400025f0(unsigned long a0)
{
    unsigned long long v2;  // rax
    unsigned long long *iter;  // rcx
    unsigned long long i;  // rax
    unsigned long long v0[1025];  // [bp-0x1ff8]

    v0[0x3fe] = a0;
    v0[0x3fd] = v2;
    iter = &v0[0x400];
    if (v2 >= 0x1000)
    {
        do
        {
            iter = (char *)iter - 0x1000;
            *iter = *iter;
            i -= 0x1000;
        } while (i > 0x1000);
    }
    *(long long *)((char *)iter - i) = *(long long *)((char *)iter - i);
    return *&v0[0x3fd];
}


int sub_140002630(unsigned long a0, void* a1, long long a2)
{
    unsigned int v1;  // eax

    sub_1400073c0(a0);
    v1 = sub_1400041f0(0x6000, a0, 0, a1, a2);
    sub_140007430(a0);
    return v1;
}


typedef struct st_140002680_1 {
    short field_0;
} st_140002680_1;

typedef struct st_140002680_0 {
    struct st_140002680_1 *field_0;
    unsigned int field_8;
    char padding_c[24];
    int field_24;
    int field_28;
} st_140002680_0;

void sub_140002680(short a0, st_140002680_0 *a1)
{
    unsigned short v1;  // dx
    int v2;  // eax
    unsigned long idx;  // rdx

    v1 = a1->field_8;
    if (*(char *)((void*)&v1 + 1) & 64 || (v2 = a1->field_24, a1->field_28 > v2))
    {
        if (!(*(char *)((void*)&v1 + 1) & 32))
        {
            idx = a1->field_24;
            *(short *)&a1->field_0[idx] = a0;
            v2 = idx;
        }
        else
        {
            fputwc(a0, a1->field_0);
            a1->field_24 = a1->field_24 + 1;
            return;
        }
    }
    a1->field_24 = v2 + 1;
    return;
}


typedef struct st_140002680_1 {
    short field_0;
} st_140002680_1;

typedef struct st_140002680_0 {
    struct st_140002680_1 *field_0;
    unsigned int field_8;
    char padding_c[24];
    int field_24;
    int field_28;
} st_140002680_0;

void sub_1400026e0(char *a0, unsigned int a1, st_140002680_0 *a2)
{
    unsigned int v4;  // eax
    unsigned int v5;  // edi
    unsigned short v14;  // cx
    int v15;  // eax
    unsigned long v16;  // rcx
    int v17;  // eax
    unsigned int v6;  // edx
    unsigned int v7;  // eax
    char *v8;  // rsi
    int v9;  // r8d
    int i;  // edi
    int v11;  // r8d
    int j;  // eax
    long long v13;  // rax
    char *v0;  // [bp-0x78]
    unsigned long v1;  // [bp-0x60]
    unsigned short v2;  // [bp-0x58]

    v4 = *(int *)&a2->padding_c[4];
    v5 = a1;
    if ((int)a1 <= (int)v4)
        v6 = v5;
    else
        v6 = v4;
    v7 = a2->field_8;
    v8 = a0;
    v9 = *(int *)&a2->padding_c[0];
    i = ((int)v4 >= 0 ? v6 : v5);
    if ((char)(~v7 >> 8) & 96)
    {
        if (i >= v9)
        {
            *(int *)&a2->padding_c[0] = -0x1;
        }
        else
        {
            v11 = v9 - i;
            if (!(*(char *)((void*)&v7 + 1) & 4))
            {
                *(unsigned int *)&a2->padding_c[0] = v11 - 1;
                do
                {
                    sub_140002680(32, a2);
                    j = *(int *)&a2->padding_c[0];
                    *(unsigned int *)&a2->padding_c[0] = j - 1;
                } while (j);
            }
            else
            {
                *(int *)&a2->padding_c[0] = v11;
            }
        }
        if (i > 0)
        {
            do
            {
                v1 = 0;
                i -= 1;
                v13 = sub_140007640(&v2, v8, strlen(v8), &v1);
                if (!v13)
                    break;
                if (v13 >= 0)
                {
                    v14 = v2;
                }
                else
                {
                    v14 = *v8;
                    v13 = 1;
                    v2 = v14;
                }
                v8 = &v8[v13];
                sub_140002680(v14, a2);
            } while (i);
        }
        while (1)
        {
            v15 = *(int *)&a2->padding_c[0];
            *(unsigned int *)&a2->padding_c[0] = v15 - 1;
            if (v15 <= 0)
                break;
            sub_140002680(32, a2);
        }
        return;
    }
    else
    {
        v16 = a2->field_0;
        if (i < v9)
        {
            v0 = v8;
            v17 = (!(*(char *)((void*)&v7 + 1) & 4) ? (int)fwprintf(v16, "%") : (int)fwprintf(v16, L"%-*.*S"));
        }
        else
        {
            v17 = fwprintf(v16, "%");
        }
        if (v17 > 0)
            a2->field_24 = a2->field_24 + v17;
        *(int *)&a2->padding_c[0] = -0x1;
        return;
    }
}


typedef struct ustruct_2 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    char padding_14[16];
    int field_24;
    int field_28;
} ustruct_2;

void sub_140002860(unsigned int a0, char *a1, ustruct_2 *a2)
{
    unsigned int v4;  // r10d
    char v5[3];  // al
    char *v6;  // r9
    unsigned long long i;  // rcx
    char v0;  // [bp-0xf]
    char v1[3];  // [bp-0xc]
    char v2[3];  // [bp-0xb]

    v4 = a2->field_8;
    a2->field_10 = 0xffffffff;
    if (!a0)
    {
        v5 = 43;
        if (v4 & 0x100)
            goto LABEL_1400028d5;
        if ((char)v4 & 64)
        {
            v6 = &v2[0];
            v1 = 32;
        }
        else
        {
            v6 = &v1[0];
        }
    }
    else
    {
        v5 = 45;
LABEL_1400028d5:
        v1 = v5;
        v6 = &v2[0];
    }
    i = 0;
    do
    {
        v6[i] = a1[i] & 0xffffffdf | (char)v4 & 32;
        i += 1;
    } while (i != 3);
    sub_1400026e0(v1, -&v0 + v6, a2);
    return;
}


typedef struct ustruct_1 {
    void* field_0;
    unsigned int field_8;
    char padding_c[24];
    int field_24;
    int field_28;
} ustruct_1;

void sub_140002900(ustruct_1 *a0)
{
    unsigned short v3;  // cx
    unsigned int v4;  // eax
    char v0;  // [bp-0x22]
    unsigned long v1;  // [bp-0x20]

    if (*(int *)&a0->padding_c[8] != 0xfffffffd)
    {
        v3 = *(short *)&a0->padding_c[12];
    }
    else
    {
        v1 = 0;
        v4 = sub_140007640(&v0, localeconv()->decimal_point, 16, &v1);
        if ((int)v4 > 0)
        {
            v3 = v0;
            *(unsigned short *)&a0->padding_c[12] = v3;
        }
        else
        {
            v3 = *(short *)&a0->padding_c[12];
        }
        *(unsigned int *)&a0->padding_c[8] = v4;
    }
    if (!v3)
        v3 = 46;
    sub_140002680(v3, a0);
    return;
}


typedef struct ustruct_2 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    char padding_14[16];
    int field_24;
    int field_28;
} ustruct_2;

void sub_140002980(void* a0, ustruct_2 *a1)
{
    unsigned long v1;  // rdx

    v1 = a1->field_10;
    if (!a0)
        a0 = "(null)";
    sub_1400026e0(a0, ((int)v1 < 0 ? (unsigned int)strlen(a0) : (int)sub_140007340(a0, v1)), a1);
    return;
}


typedef struct st_1400029d0_0 {
    unsigned long long field_0;
    unsigned int field_8;
} st_1400029d0_0;

long long sub_1400029d0(int a0, st_1400029d0_0 *a1, int a2, long long a3, unsigned int *a4)
{
    unsigned int v5;  // edx
    unsigned short v6;  // r11w
    int v7;  // edx
    unsigned int v8;  // eax
    long long v9;  // rdx
    unsigned int v10;  // ecx
    unsigned int v0;  // [bp-0x24]
    char v1;  // [bp-0x20]
    unsigned long v2;  // [bp-0x18]
    unsigned int v3;  // [bp-0x10]

    v5 = a1->field_8;
    v6 = v5;
    v2 = a1->field_0;
    v3 = v5;
    if (!(v6 & 0x7fff))
    {
        v7 = v2 >> 32;
        if ((unsigned int)v2 || v7)
        {
            if (v7 < 0)
                goto LABEL_140002a0d;
            v8 = 2;
            v9 = 0xffffbfc3;
            goto LABEL_140002a1c;
        }
        else
        {
            v8 = 0;
            v9 = 0;
            goto LABEL_140002a1c;
        }
    }
    if ((v6 & 0x7fff) != 0x7fff)
    {
LABEL_140002a0d:
        v8 = 1;
        v9 = (v6 & 0x7fff) - 16446;
        goto LABEL_140002a1c;
    }
    else if ((unsigned int)(v2 >> 32) & 0x7fffffff || (unsigned int)v2)
    {
        v0 = 4;
        v9 = 0;
        v10 = 0;
    }
    else
    {
        v8 = 3;
        v9 = 0;
LABEL_140002a1c:
        v0 = v8;
        v10 = v5 & 0x8000;
    }
    *a4 = v10;
    return sub_140004ef0("@", v9, &v2, &v0, a0, a2, a3, &v1);
}


typedef struct ustruct_1 {
    void* field_0;
    unsigned int field_8;
    char padding_c[24];
    int field_24;
    int field_28;
} ustruct_1;

void sub_140002ac0(short *a0, unsigned int a1, ustruct_1 *a2)
{
    unsigned int v2;  // eax
    unsigned int v3;  // esi
    unsigned short v12;  // cx
    unsigned short v13;  // dx
    unsigned int v14;  // eax
    unsigned long idx;  // rdx
    unsigned short v16;  // dx
    unsigned int v17;  // eax
    unsigned long idx1;  // rdx
    unsigned int v19;  // eax
    unsigned short *v20;  // rcx
    int v21;  // eax
    unsigned int v4;  // edx
    unsigned int v5;  // eax
    unsigned int v6;  // r8d
    unsigned int v7;  // esi
    unsigned int v8;  // r12d
    unsigned int v9;  // r8d
    unsigned int i;  // eax
    unsigned long long index;  // rsi
    short *v0;  // [bp-0x38]

    v2 = *(int *)&a2->padding_c[4];
    v3 = a1;
    if ((int)a1 <= (int)v2)
        v4 = v3;
    else
        v4 = v2;
    v5 = a2->field_8;
    v6 = *(int *)&a2->padding_c[0];
    v7 = ((int)v2 >= 0 ? v4 : v3);
    if ((char)(~v5 >> 8) & 96)
    {
        if ((int)v7 >= (int)v6)
        {
            *(unsigned int *)&a2->padding_c[0] = 0xffffffff;
            v8 = v7 - 1;
            if ((int)v7 <= 0)
            {
                *(unsigned int *)&a2->padding_c[0] = 0xfffffffe;
                return;
            }
        }
        else
        {
            v9 = v6 - v7;
            *(unsigned int *)&a2->padding_c[0] = v9;
            if (!(*(char *)((void*)&v5 + 1) & 4))
            {
                *(unsigned int *)&a2->padding_c[0] = v9 - 1;
                do
                {
                    sub_140002680(32, a2);
                    i = *(int *)&a2->padding_c[0];
                    *(unsigned int *)&a2->padding_c[0] = i - 1;
                } while (i);
                v8 = v7 - 1;
                if ((int)v7 <= 0)
                    goto LABEL_140002bd8;
            }
            else
            {
                v8 = v7 - 1;
                if ((int)v7 <= 0)
                {
                    *(unsigned int *)&a2->padding_c[0] = *(int *)&a2->padding_c[0] - 1;
                    goto LABEL_140002be5;
                }
            }
        }
        index = 0;
        do
        {
            v12 = a0[index];
            if (!v12)
                break;
            v13 = a2->field_8;
            if (*(char *)((void*)&v13 + 1) & 64 || (v14 = a2->field_24, a2->field_28 > (int)v14))
            {
                if (!(*(char *)((void*)&v13 + 1) & 32))
                {
                    idx = a2->field_24;
                    *(unsigned short *)((char *)a2->field_0 + 2 * idx) = v12;
                    v14 = idx;
                }
                else
                {
                    fputwc(v12, a2->field_0);
                    v14 = a2->field_24;
                }
            }
            index += 1;
            a2->field_24 = v14 + 1;
        } while ((int)(v8 + 1 - index) > 0);
        while (1)
        {
LABEL_140002bd8:
            v19 = *(int *)&a2->padding_c[0];
            *(unsigned int *)&a2->padding_c[0] = v19 - 1;
            if ((int)v19 <= 0)
                break;
LABEL_140002be5:
            v16 = a2->field_8;
            if (*(char *)((void*)&v16 + 1) & 64 || (v17 = a2->field_24, a2->field_28 > (int)v17))
            {
                if (!(*(char *)((void*)&v16 + 1) & 32))
                {
                    idx1 = a2->field_24;
                    *(unsigned short *)((char *)a2->field_0 + 2 * idx1) = 32;
                    v17 = idx1;
                }
                else
                {
                    fputwc(32, a2->field_0);
                    v17 = a2->field_24;
                }
            }
            a2->field_24 = v17 + 1;
        }
        return;
    }
    else
    {
        v20 = a2->field_0;
        if ((int)v7 < (int)v6)
        {
            v0 = a0;
            v21 = (!(*(char *)((void*)&v5 + 1) & 4) ? (int)fwprintf(v20, "%") : (int)fwprintf(v20, L"%-*.*s"));
        }
        else
        {
            v21 = fwprintf(v20, "%");
        }
        if (v21 > 0)
            a2->field_24 = a2->field_24 + v21;
        *(unsigned int *)&a2->padding_c[0] = 0xffffffff;
        return;
    }
}


typedef struct ustruct_3 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[10];
    int field_24;
    int field_28;
} ustruct_3;

void sub_140002c90(unsigned int a0, char *a1, int a2, ustruct_3 *a3)
{
    int v1;  // eax
    char *v2;  // rdi
    int v11;  // ecx
    int v12;  // eax
    int v13;  // edx
    int j;  // eax
    int k;  // eax
    short v16;  // cx
    int v18;  // esi
    int v19;  // eax
    int v20;  // esi
    int i;  // esi
    int v21;  // eax
    short v22;  // cx
    int v4;  // edx
    int v5;  // eax
    int v6;  // eax
    unsigned short v7;  // dx
    int l;  // edx
    unsigned int v9;  // r8d
    unsigned int v10;  // edx

    v1 = a3->field_c;
    v2 = a1;
    i = a2;
    if (a2 > 0)
    {
        if (a2 <= v1)
        {
            v4 = a3->field_10;
            v5 = v1 - a2;
            if (v5 > (int)a3->field_10)
                goto LABEL_140002ccc;
            a3->field_c = -0x1;
            v6 = -0x1;
            if (*((char *)&a3->field_8 + 1) & 16)
                goto LABEL_140002fe7;
LABEL_140002cf0:
            if (v6 > 0)
                goto LABEL_140002cf4;
            goto LABEL_140002d33;
        }
        else
        {
            a3->field_c = -0x1;
            if (*((char *)&a3->field_8 + 1) & 16 && *(short *)&a3->padding_1a[6])
            {
                v6 = -0x1;
                goto LABEL_140002f71;
            }
        }
    }
    if (v1 > 0)
    {
        v4 = a3->field_10;
        v5 = v1 - 1;
        if (v5 <= (int)a3->field_10)
            goto LABEL_140002e17;
LABEL_140002ccc:
        v6 = v5 - v4;
        a3->field_c = v6;
        if (v4 > 0 || !(v7 = a3->field_8, !(*(char *)((void*)&v7 + 1) & 8)))
            goto LABEL_140002cd9;
        if (i <= 0 || !(*(char *)((void*)&v7 + 1) & 16))
            goto LABEL_140002cf4;
LABEL_140002fe7:
        if (!*(short *)&a3->padding_1a[6])
            goto LABEL_140002cf0;
LABEL_140002f71:
        l = v6;
        v9 = (i + 2) / 3;
        if (v9 == 1)
            goto LABEL_140002cf0;
        while (l > 0)
        {
            l -= 1;
            a3->field_c = l;
            if (!(v9 - 1 - v6 + l))
            {
                v6 = l;
                goto LABEL_140002cf0;
            }
        }
LABEL_140002d33:
        if (!a0)
            goto LABEL_140002d3c;
        goto LABEL_140002e30;
    }
    else
    {
        if (v1 || (int)a3->field_10 >= 0)
        {
LABEL_140002e17:
            a3->field_c = -0x1;
            if (!a0)
            {
LABEL_140002d3c:
                v10 = a3->field_8;
LABEL_140002d3f:
                if (*(char *)((void*)&v10 + 1) & 1)
                {
                    sub_140002680(43, a3);
                    goto LABEL_140002d60;
                }
                else if (v10 & 64)
                {
                    sub_140002680(32, a3);
                    goto LABEL_140002d60;
                }
            }
            goto LABEL_140002e30;
        }
        v6 = -a3->field_10;
        a3->field_c = v6;
        if (*((char *)&a3->field_8 + 1) & 8)
        {
LABEL_140002cd9:
            v6 -= 1;
            a3->field_c = v6;
            if (i > 0 && *((char *)&a3->field_8 + 1) & 16)
                goto LABEL_140002fe7;
            goto LABEL_140002cf0;
        }
LABEL_140002cf4:
        if (!a0)
        {
            v10 = a3->field_8;
            if (v10 & 448)
            {
                v11 = v6 - 1;
                a3->field_c = v11;
                if (!v11 || *(char *)((void*)&v10 + 1) & 6)
                    goto LABEL_140002d3f;
                goto LABEL_140002ef3;
            }
            if (*(char *)((void*)&v10 + 1) & 6)
                goto LABEL_140002d60;
            v12 = v6 - 1;
LABEL_140002ef6:
            a3->field_c = v12;
            do
            {
                sub_140002680(32, a3);
                j = a3->field_c;
                a3->field_c = j - 1;
            } while (j > 0);
            goto LABEL_140002d33;
        }
        else
        {
            v13 = v6 - 1;
            a3->field_c = v13;
            if (v13 && !(a3->field_8 & 0x600))
            {
LABEL_140002ef3:
                v12 = v6 - 2;
                goto LABEL_140002ef6;
            }
LABEL_140002e30:
            sub_140002680(45, a3);
        }
    }
LABEL_140002d60:
    if ((int)a3->field_c > 0 && (a3->field_8 & 0x600) == 0x200)
    {
        a3->field_c = a3->field_c - 1;
        do
        {
            sub_140002680(48, a3);
            k = a3->field_c;
            a3->field_c = k - 1;
        } while (k > 0);
    }
    if (i > 0)
    {
        while (1)
        {
            v16 = 48;
            if (*v2)
            {
                v16 = *v2;
                v2 += 1;
            }
            sub_140002680(v16, a3);
            v18 = i - 1;
            if (i == 1)
                break;
            i = v18;
            if (*((char *)&a3->field_8 + 1) & 16 && !(i = v18, !*(short *)&a3->padding_1a[6] || (i = v18, (unsigned int)(i * 2863311531) > 0x55555555)))
            {
                sub_140002ac0(&a3->padding_1a[6], 1, a3);
                i = v18;
            }
        }
        if ((int)a3->field_10 <= 0)
        {
            i = v18;
            if (!(*((char *)&a3->field_8 + 1) & 8))
            {
                a3->field_10 = a3->field_10 - 1;
                return;
            }
LABEL_140002ea8:
            sub_140002900(a3);
            if (i)
            {
                v19 = a3->field_10;
LABEL_140002eb7:
                a3->field_10 = v19 + i;
                do
                {
                    v20 = i;
                    sub_140002680(48, a3);
                    i = v20 + 1;
                } while (i);
            }
        }
        else
        {
            sub_140002900(a3);
        }
        while (1)
        {
            v21 = a3->field_10;
            a3->field_10 = v21 - 1;
            if (v21 <= 0)
                break;
            v22 = 48;
            if (*v2)
            {
                v22 = *v2;
                v2 += 1;
            }
            sub_140002680(v22, a3);
        }
        return;
    }
    sub_140002680(48, a3);
    v19 = a3->field_10;
    if (v19 > 0 || *((char *)&a3->field_8 + 1) & 8)
        goto LABEL_140002ea8;
    if (!i)
    {
        a3->field_10 = v19 - 1;
        return;
    }
    goto LABEL_140002eb7;
}


typedef struct ustruct_4 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[9];
    unsigned short field_23;
    char padding_25[3];
    int field_28;
} ustruct_4;

typedef struct st_1400029d0_0 {
    unsigned long long field_0;
    unsigned int field_8;
} st_1400029d0_0;

void sub_140003070(long double *a0, ustruct_4 *a1)
{
    int v4;  // r8d
    long double v5;  // mm7
    unsigned long v6;  // rax
    int v7;  // edx
    int v8;  // edx
    unsigned short v9;  // cx
    int v10;  // eax
    unsigned long idx;  // rcx
    st_1400029d0_0 v0;  // [bp-0x38]
    unsigned int v1;  // [bp-0x20]
    int v2;  // [bp-0x1c]

    v4 = a1->field_10;
    v5 = *a0;
    if (v4 < 0)
    {
        a1->field_10 = 6;
        v4 = 6;
    }
    *(long double *)&v0.field_0 = v5;
    v6 = sub_1400029d0(3, &v0, v4, &v2, &v1);
    if (v2 != -0x8000)
    {
        sub_140002c90(v1, v6, v2, a1);
        v7 = a1->field_c;
        while (1)
        {
            v8 = v7 - 1;
            a1->field_c = v8;
            if (v7 <= 0)
                break;
            v9 = a1->field_8;
            if (*(char *)((void*)&v9 + 1) & 64 || (v10 = *(int *)((char *)&a1->field_23 + 1), a1->field_28 > v10))
            {
                if (!(*(char *)((void*)&v9 + 1) & 32))
                {
                    idx = *(int *)((char *)&a1->field_23 + 1);
                    *(unsigned short *)((char *)a1->field_0 + 2 * idx) = 32;
                    v10 = idx;
                }
                else
                {
                    fputwc(32, a1->field_0);
                    v10 = *(int *)((char *)&a1->field_23 + 1);
                    v8 = a1->field_c;
                }
            }
            *(unsigned int *)((char *)&a1->field_23 + 1) = v10 + 1;
            v7 = v8;
        }
    }
    else
    {
        sub_140002860(v1, v6, a1);
    }
    sub_140004d40(v6);
    return;
}


typedef struct ustruct_3 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[10];
    int field_24;
    int field_28;
} ustruct_3;

char * sub_140003160(unsigned long long a0, unsigned long a1, ustruct_3 *a2)
{
    unsigned int v3;  // r13d
    unsigned int v4;  // r14d
    char *v13;  // r12
    unsigned int v14;  // eax
    unsigned long long v16;  // rdx
    unsigned long long v18;  // rdx
    char *v19;  // rsi
    char *v20;  // rsi
    unsigned int v5;  // edi
    char *iter;  // rsi
    char v22;  // al
    char v23;  // r8b
    int v24;  // edi
    char *node;  // rsi
    int v26;  // edx
    int v27;  // eax
    int v28;  // r15d
    unsigned int v6;  // eax
    unsigned long n;  // rdi
    int v30;  // eax
    char *v31;  // rax
    int v32;  // edx
    int v33;  // r13d
    unsigned long v7;  // rax
    char *iter1;  // rax
    char *n1;  // r15
    int v36;  // r13d
    int i;  // r15d
    char *v38;  // rax
    unsigned long long v8;  // rcx
    char *n2;  // r15
    int v40;  // eax
    unsigned short v41;  // cx
    char *v42;  // r8
    char *v43;  // rax
    int v9;  // r15d
    int v44;  // eax
    char *v45;  // rcx
    char *v46;  // rax
    char v11;  // cl
    char v12;  // r9b
    char v0;  // [bp-0x58]
    char *v1;  // [bp-0x50]

    v3 = a0;
    if ((unsigned int)a0 != 111)
    {
        v4 = a2->field_10;
        v5 = a2->field_8;
        if ((int)v4 >= 0)
            v6 = v4;
        else
            v6 = 0;
        v7 = v6 + 18;
        if (v5 & 0x1000)
        {
            v8 = 4;
            goto LABEL_1400031a9;
        }
        else
        {
            v9 = a2->field_c;
            v11 = 4;
            v12 = 15;
            v13 = &(&v0)[-1 * sub_1400025f0(a0)];
            goto LABEL_1400032b5;
        }
    }
    v4 = a2->field_10;
    v5 = a2->field_8;
    if ((int)v4 >= 0)
        v14 = v4;
    else
        v14 = 0;
    v7 = v14 + 24;
    if (v5 & 0x1000)
    {
        v8 = 3;
LABEL_1400031a9:
        if (*(short *)&a2->padding_1a[6])
            v7 += (v7 & 0xffffffff) / 3;
        v9 = a2->field_c;
        v13 = &(&v0)[-1 * sub_1400025f0(v8)];
        v12 = (v3 != 111) * 8 + 7;
        if (v16)
            goto LABEL_1400032be;
    }
    else
    {
        v9 = a2->field_c;
        v11 = 3;
        v12 = 7;
        v13 = &(&v0)[-1 * sub_1400025f0(a0)];
LABEL_1400032b5:
        if (v18)
        {
LABEL_1400032be:
            v1 = v13;
            v19 = v13;
            do
            {
                v20 = v19;
                iter = v20 + 1;
                v22 = v12 & (char)v18;
                v23 = v22 + 48;
                v18 >>= v11 & 63;
                *(iter - 1) = (v23 <= 57 ? v23 : v22 + 55 | (char)v3 & 32);
                v19 = iter;
            } while (v18);
            v13 = v1;
            if (iter != v13)
            {
                if ((int)v4 > 0)
                {
                    v26 = iter - v13;
                    v27 = v4 - v26;
                    if (v27 <= 0)
                    {
                        if (v3 == 111)
                            goto LABEL_140003568;
                        if (v26 >= v9)
                            goto LABEL_1400035d0;
                        v28 = v9 - v26;
                        a2->field_c = v28;
                    }
                    else
                    {
                        v24 = v27 - 1;
LABEL_140003221:
                        n = v24 + 1;
                        node = &iter[n];
                        memset(iter, 48, n);
                        goto LABEL_14000323a;
                    }
                }
                else if (v3 != 111)
                {
                    v30 = iter - v13;
                    if (v30 < v9)
                    {
                        v28 = v9 - v30;
                        a2->field_c = v28;
                    }
                    else
                    {
LABEL_1400035d0:
                        a2->field_c = -0x1;
                        node = iter;
                        goto LABEL_1400035d7;
                    }
                }
                else
                {
LABEL_140003568:
                    if (v5 & 0x800)
                    {
                        *iter = 48;
                        node = v20 + 2;
LABEL_14000323a:
                        if (node != v13)
                            goto LABEL_140003243;
                        goto LABEL_1400034f3;
                    }
                    v31 = iter - v13;
                    v32 = (unsigned int)v31;
                    if (v9 <= (int)(unsigned int)v31)
                    {
                        a2->field_c = -0x1;
                        node = iter;
LABEL_140003265:
                        if (v13 >= node)
                            return v31;
                        v5 = a2->field_8;
                        v33 = -0x2;
                        v28 = -0x1;
                        iter = node;
                        goto LABEL_1400033b2;
                    }
LABEL_14000351a:
                    v28 = v9 - v32;
                    a2->field_c = v28;
                    if (v3 == 111)
                    {
                        if ((int)v4 < 0 && (v5 & 0x600) == 0x200)
                        {
                            n2 = v28;
                            memset(iter, 48, n2);
                            iter1 = iter + n2;
                            goto LABEL_14000355d;
                        }
                        goto LABEL_140003354;
                    }
                }
                if (!(v5 & 0x800))
                {
                    if ((int)v4 < 0 && (v5 & 0x600) == 0x200)
                        goto LABEL_14000362b;
                    goto LABEL_140003354;
                }
                v28 -= 2;
                if (v28 <= 0)
                {
                    *iter = v3;
                    iter1 = iter + 2;
                    iter[1] = 48;
                }
                else if ((int)v4 < 0 && (v5 >> 9 & 3) == 1)
                {
LABEL_14000362b:
                    n1 = v28;
                    memset(iter, 48, n1);
                    iter1 = iter + n1;
                    if (!(v5 & 0x800))
                    {
LABEL_14000355d:
                        v28 = -0x1;
                    }
                    else
                    {
                        *iter1 = v3;
                        v28 = -0x1;
                        iter1 += 2;
                        *(iter1 - 1) = 48;
                    }
                }
                else
                {
                    *iter = v3;
                    iter += 2;
                    *(iter - 1) = 48;
LABEL_140003354:
                    v36 = v28 - 1;
                    if (!(v5 & 0x400))
                    {
                        do
                        {
                            i = v36;
                            v38 = (unsigned long long)sub_140002680(32, a2);
                            v36 = i - 1;
                        } while ((unsigned int)i >= 1);
                        v33 = -0x2;
                        v28 = v36;
                        if (v13 >= iter)
                            return v38;
                        goto LABEL_1400033af;
                        return v38;
                    }
                    v33 = v36;
                    if (v13 >= iter)
                        goto LABEL_140003419;
                    goto LABEL_1400033b2;
                }
LABEL_1400035b8:
                if (v13 >= iter1)
                    return iter1;
                v5 = a2->field_8;
                v33 = v28 - 1;
                iter = iter1;
                while (1)
                {
LABEL_1400033b2:
                    iter -= 1;
                    if (!(v5 & 0x4000) && (v40 = a2->field_24, a2->field_28 <= v40))
                    {
LABEL_1400033a4:
                        v43 = v40 + 1;
                        a2->field_24 = (unsigned int)v43;
                        if (v13 >= iter)
                            break;
                        else
                            goto LABEL_1400033af;
                    }
                    else
                    {
                        v41 = *iter;
                        if (!(v5 & 0x2000))
                        {
                            v42 = a2->field_24;
                            *(unsigned short *)((char *)a2->field_0 + 0x2 * v42) = v41;
                            v40 = (unsigned int)v42;
                            goto LABEL_1400033a4;
                        }
                        else
                        {
                            fputwc(v41, a2->field_0);
                            v43 = a2->field_24 + 1;
                            a2->field_24 = (unsigned int)v43;
                            if (v13 >= iter)
                                break;
LABEL_1400033af:
                            v5 = a2->field_8;
                        }
                    }
                }
                if (v28 <= 0)
                    return v43;
                while (1)
                {
                    v5 = a2->field_8;
                    v36 = v33;
LABEL_140003419:
                    if (!(v5 & 0x4000) && (v44 = a2->field_24, a2->field_28 <= v44))
                    {
LABEL_14000340a:
                        a2->field_24 = v44 + 1;
                        v33 = v36 - 1;
                        if ((unsigned int)v36 < 1)
                            return v44 + 1;
                    }
                    else if (!(v5 & 0x2000))
                    {
                        v45 = a2->field_24;
                        *(unsigned short *)((char *)a2->field_0 + 0x2 * v45) = 32;
                        v44 = (unsigned int)v45;
                        goto LABEL_14000340a;
                    }
                    else
                    {
                        fputwc(32, a2->field_0);
                        v46 = a2->field_24 + 1;
                        a2->field_24 = (unsigned int)v46;
                        v33 = v36 - 1;
                        if ((unsigned int)v36 < 1)
                            return v46;
                    }
                }
            }
        }
    }
    a2->field_8 = v5 & 0xfffff7ff;
    if ((int)v4 > 0)
    {
        v24 = v4 - 1;
        iter = v13;
        goto LABEL_140003221;
    }
    else
    {
        node = v13;
LABEL_1400034f3:
        if (!v4)
        {
LABEL_140003243:
            v31 = node - v13;
            v32 = (unsigned int)v31;
            if ((int)(unsigned int)v31 < v9)
                goto LABEL_140003517;
            goto LABEL_140003254;
        }
        else
        {
            *node = 48;
            node += 1;
            v31 = node - v13;
            v32 = (unsigned int)v31;
            if ((int)(unsigned int)v31 < v9)
            {
LABEL_140003517:
                v5 = a2->field_8;
                iter = node;
                goto LABEL_14000351a;
            }
LABEL_140003254:
            a2->field_c = -0x1;
            if (v3 == 111)
                goto LABEL_140003265;
            v5 = a2->field_8;
LABEL_1400035d7:
            iter1 = node;
            v28 = -0x1;
            if (v5 & 0x800)
            {
                *node = v3;
                iter1 = node + 2;
                v28 = -0x1;
                node[1] = 48;
                goto LABEL_1400035b8;
            }
        }
    }
    goto LABEL_1400035b8;
}


typedef struct ustruct_3 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[10];
    int field_24;
    int field_28;
} ustruct_3;

void sub_140003690(unsigned int a0, ustruct_3 *a1)
{
    unsigned int v2;  // r14d
    unsigned long v3;  // rdi
    char *v12;  // r13
    unsigned long long v13;  // rdx
    char *ptr;  // r13
    unsigned int v15;  // r8d
    char *v16;  // rax
    char v17;  // al
    unsigned long n;  // r15
    unsigned int v19;  // esi
    unsigned int v20;  // eax
    unsigned int i;  // eax
    unsigned int v4;  // eax
    unsigned int v22;  // eax
    unsigned long n1;  // rsi
    char *v24;  // r13
    char *node;  // rsi
    unsigned int v26;  // eax
    unsigned short v27;  // cx
    unsigned long idx;  // r8
    unsigned int v29;  // edx
    unsigned int v30;  // edx
    unsigned short v31;  // cx
    unsigned long v5;  // rax
    unsigned int v32;  // eax
    unsigned long index;  // rcx
    unsigned int v6;  // esi
    char *v8;  // r12
    unsigned long long v9;  // rcx
    unsigned long long v10;  // rcx
    char *iter;  // r8
    char v0;  // [bp-0x48]

    v2 = a1->field_10;
    v3 = a1->field_8;
    if ((int)v2 >= 0)
        v4 = v2;
    else
        v4 = 0;
    v5 = v4 + 23;
    if ((unsigned int)v3 & 0x1000 && *(short *)&a1->padding_1a[6])
        v5 += (v5 & 0xffffffff) / 3;
    v6 = a1->field_c;
    v8 = &(&v0)[-1 * sub_1400025f0(a0)];
    if (!((char)v3 & 128))
    {
LABEL_140003703:
        if (!v10)
        {
            v12 = v8;
            v15 = v2;
            v17 = 1;
            ptr = v12;
            if ((int)v2 > 0)
            {
LABEL_1400037aa:
                n = v15;
                ptr = &v12[n];
                memset(v12, 48, n);
LABEL_1400037c0:
                v17 = v8 == ptr;
            }
            if (v2 && v17)
            {
                v16 = ptr;
LABEL_14000396c:
                *v16 = 48;
                ptr = v16 + 1;
                goto LABEL_1400037d3;
            }
        }
        goto LABEL_14000370c;
    }
    else if (!(v9 >> 63 & 1))
    {
        *(char *)&v3 = (char)v3 & 127;
        a1->field_8 = v3;
        goto LABEL_140003703;
    }
    else
    {
        v10 = -v9;
LABEL_14000370c:
        iter = v8;
        while (1)
        {
            if (v8 != iter && (unsigned int)v3 & 0x1000 && *(short *)&a1->padding_1a[6] && (iter - v8 & 9223372036854775811) == 3)
            {
                *iter = 44;
                iter += 1;
            }
            v12 = iter + 1;
            v13 = v10 / 10;
            *iter = (char)(v10 - (unsigned int)v13 * 10) + 48;
            if (v10 <= 9)
                break;
            v10 = v13;
            iter = v12;
        }
        ptr = v12;
        if ((int)v2 <= 0)
            goto LABEL_1400037c0;
        v15 = v2 - (v12 - v8);
        if ((int)v15 > 0)
            goto LABEL_1400037aa;
        ptr = v12;
        if (v8 == ptr)
        {
            v16 = v8;
            goto LABEL_14000396c;
        }
    }
LABEL_1400037d3:
    if ((int)v6 > 0)
    {
        v19 = v6 - (ptr - v8);
        a1->field_c = v19;
        if ((int)v19 > 0)
        {
            if (!((unsigned int)v3 & 448))
            {
LABEL_1400037fb:
                if (!((unsigned int)v3 & 0x400))
                {
                    v20 = a1->field_c;
                    a1->field_c = v20 - 1;
                    if ((int)v20 > 0)
                    {
                        do
                        {
                            sub_140002680(32, a1);
                            i = a1->field_c;
                            a1->field_c = i - 1;
                        } while ((int)i > 0);
                        v3 = a1->field_8;
                    }
                }
            }
            else
            {
                a1->field_c = v19 - 1;
                if ((int)v2 >= 0 || ((unsigned int)v3 & 0x600) != 0x200)
                    goto LABEL_1400037fb;
                v22 = a1->field_c;
                a1->field_c = v22 - 1;
                if ((int)v22 > 0)
                {
                    n1 = v22;
                    v24 = &ptr[n1];
                    memset(ptr, 48, n1);
                    a1->field_c = 0xffffffff;
                    ptr = v24;
                }
            }
        }
    }
    if ((char)v3 & 128)
    {
        *ptr = 45;
        node = ptr + 1;
    }
    else if ((unsigned int)v3 & 0x100)
    {
        *ptr = 43;
        node = ptr + 1;
    }
    else
    {
        node = ptr;
        if ((char)v3 & 64)
        {
            *ptr = 32;
            node += 1;
        }
    }
    if (v8 < node)
    {
        while (1)
        {
            node -= 1;
            if (!((unsigned int)v3 & 0x4000) && (v26 = a1->field_24, a1->field_28 <= (int)v26))
            {
LABEL_14000383c:
                a1->field_24 = v26 + 1;
                if (v8 == node)
                    break;
                else
                    goto LABEL_140003847;
            }
            else
            {
                v27 = *node;
                if (!((unsigned int)v3 & 0x2000))
                {
                    idx = a1->field_24;
                    *(unsigned short *)((char *)a1->field_0 + 2 * idx) = v27;
                    v26 = idx;
                    goto LABEL_14000383c;
                }
                else
                {
                    fputwc(v27, a1->field_0);
                    a1->field_24 = a1->field_24 + 1;
                    if (v8 == node)
                        break;
LABEL_140003847:
                    v3 = a1->field_8;
                }
            }
        }
    }
    v29 = a1->field_c;
    while (1)
    {
        v30 = v29 - 1;
        a1->field_c = v30;
        if ((int)v29 <= 0)
            break;
        v31 = a1->field_8;
        if (*(char *)((void*)&v31 + 1) & 64 || (v32 = a1->field_24, a1->field_28 > (int)v32))
        {
            if (!(*(char *)((void*)&v31 + 1) & 32))
            {
                index = a1->field_24;
                *(unsigned short *)((char *)a1->field_0 + 2 * index) = 32;
                v32 = index;
            }
            else
            {
                fputwc(32, a1->field_0);
                v32 = a1->field_24;
                v30 = a1->field_c;
            }
        }
        a1->field_24 = v32 + 1;
        v29 = v30;
    }
    return;
}


typedef struct ustruct_5 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[6];
    unsigned short field_20;
    char padding_22[2];
    int field_24;
    int field_28;
} ustruct_5;

void sub_140003a50(unsigned long long a0, short a1, ustruct_5 *a2)
{
    unsigned int v4;  // r10d
    unsigned long long v5;  // r9
    unsigned long iter;  // rsi
    unsigned int v15;  // edx
    unsigned int v16;  // eax
    unsigned long v17;  // rcx
    char v18;  // al
    int v19;  // r9d
    unsigned int v20;  // r13d
    char *v21;  // rax
    unsigned int v22;  // ecx
    int v23;  // eax
    unsigned int v6;  // r12d
    int v24;  // r11d
    int v25;  // r8d
    int v26;  // r8d
    int node;  // r11d
    int v28;  // edx
    int k;  // eax
    int v30;  // r9d
    int l;  // eax
    int i;  // eax
    unsigned int v33;  // ecx
    short v7;  // r8w
    unsigned int v34;  // eax
    char v8;  // cl
    unsigned long long v9;  // rdx
    unsigned int v10;  // edx
    unsigned int v11;  // r10d
    unsigned long long v12;  // r9
    unsigned long long v13;  // rdx
    short v0[17];  // [bp-0x5a]

    v4 = a2->field_10;
    v5 = a0;
    if (a1 || a0)
    {
        v7 = a1 - 3;
        if (v4 <= 14)
        {
            v12 = v5 >> 1;
            v13 = 4 << ((char)(14 - v4) * 4 & 63);
            v9 = v13 + v12;
            if ((long long)(v13 + v12) < 0)
            {
                v7 = a1 + 1;
                v6 = v7;
                v5 = v9 >> 3 >> ((char)(15 - v4) * 4 & 63);
                goto LABEL_140003b5c;
            }
            else
            {
                v6 = v7;
                goto LABEL_140003b8b;
            }
        }
        v6 = v7;
        v10 = 16;
        if (!v5 && (int)v4 <= 0)
        {
LABEL_140003ba9:
            v11 = a2->field_8;
            goto LABEL_140003bb1;
        }
    }
    else if (v4 <= 14)
    {
        v6 = 0;
        v7 = 0;
        v8 = (char)(14 - v4) * 4;
        v9 = 4 << (v8 & 63);
LABEL_140003b8b:
        v5 = v9 * 2 >> ((char)(15 - v4) * 4 & 63);
        if (!v5 && !v4)
            goto LABEL_140003ba9;
LABEL_140003b5c:
        v10 = v4 + 1;
    }
    else if ((int)v4 > 0)
    {
        v6 = 0;
        v7 = 0;
        v5 = 0;
        v10 = 16;
    }
    else
    {
        v11 = a2->field_8;
        v6 = 0;
        v7 = 0;
LABEL_140003bb1:
        v21 = &v0[1];
        if (!(v11 & 0x800))
            goto LABEL_140003bc5;
        goto LABEL_140003bbd;
    }
    v11 = a2->field_8;
    iter = &v0[1];
    do
    {
        v15 = v10;
        v16 = (unsigned int)v5 & 15;
        if (v15 != 1)
        {
            if ((int)a2->field_10 > 0)
                a2->field_10 = a2->field_10 - 1;
            v17 = iter;
            goto LABEL_140003b05;
        }
        else if (&v0[1] < iter || v11 & 0x800 || (int)a2->field_10 > 0)
        {
            *(char *)iter = 46;
            v17 = iter + 1;
LABEL_140003b05:
            if (!v16)
            {
                if (&v0[1] >= v17 && (int)a2->field_10 < 0)
                {
                    iter = v17;
                    continue;
                }
                goto LABEL_140003ad0;
            }
            goto LABEL_140003b09;
        }
        else
        {
            if (v16)
            {
                v17 = iter;
            }
            else if (!a2->field_10)
            {
                *(char *)iter = 48;
                iter += 1;
                break;
            }
LABEL_140003b09:
            if (v16 <= 9)
            {
LABEL_140003ad0:
                v18 = (char)v16 + 48;
                goto LABEL_140003ad3;
            }
            else
            {
                v18 = (char)v16 + 55 | (char)v11 & 32;
LABEL_140003ad3:
                *(char *)v17 = v18;
                iter = v17 + 1;
            }
        }
    } while ((v5 >>= 4, v10 = v15 - 1, v15 != 1));
    if (iter != &v0[1])
    {
        v19 = a2->field_c;
        v20 = 2;
        if (v19 <= 0)
            goto LABEL_140003bdf;
        v20 = 2;
LABEL_140003cec:
        v22 = (unsigned int)(short [17])(iter - (char *)&v0[1]);
        if ((int)a2->field_10 > 0)
            v22 += a2->field_10;
        v23 = v7 >> 31;
        v24 = v22 + 6 - ((v11 & 448) < 1);
        v25 = (long long)(v7 * 1717986919) >> 0x22;
        v26 = v25 - v23;
        node = v24;
        if (v25 != v23)
        {
            do
            {
                node += 1;
                v28 = v26 >> 31;
                k = (long long)(v26 * 1717986919) >> 0x22;
                v26 = k - v28;
            } while (k != v28);
            v20 = (unsigned short)(node - v24) + 2;
            v24 = node;
        }
        if (v19 > v24)
        {
            v30 = v19 - v24;
            if (v11 & 0x600)
                goto LABEL_140003e56;
            a2->field_c = v30 - 1;
            do
            {
                sub_140002680(32, a2);
                l = a2->field_c;
                a2->field_c = l - 1;
            } while (l > 0);
            v11 = a2->field_8;
            if (!((char)v11 & 128))
            {
LABEL_140003be9:
                if (v11 & 0x100)
                {
                    sub_140002680(43, a2);
                }
                else if (v11 & 64)
                {
                    sub_140002680(32, a2);
                }
            }
            else
            {
LABEL_140003db0:
                sub_140002680(45, a2);
            }
        }
        else
        {
            v30 = -0x1;
LABEL_140003e56:
            a2->field_c = v30;
            goto LABEL_140003bdf;
        }
    }
    else
    {
        if ((int)a2->field_10 <= 0)
            goto LABEL_140003bb1;
LABEL_140003bbd:
        *(uint8_t *)&v0[1] = 46;
        v21 = (char *)&v0[1] + 1;
LABEL_140003bc5:
        v19 = a2->field_c;
        *v21 = 48;
        iter = v21 + 1;
        v20 = 2;
        if (v19 > 0)
            goto LABEL_140003cec;
LABEL_140003bdf:
        if ((char)v11 & 128)
            goto LABEL_140003db0;
        goto LABEL_140003be9;
    }
    sub_140002680(48, a2);
    sub_140002680((unsigned short)a2->field_8 & 32 | 88, a2);
    if ((int)a2->field_c > 0 && *((char *)&a2->field_8 + 1) & 2)
    {
        a2->field_c = a2->field_c - 1;
        do
        {
            sub_140002680(48, a2);
            i = a2->field_c;
            a2->field_c = i - 1;
        } while (i > 0);
    }
    if (&v0[1] < iter)
    {
        do
        {
            v33 = *(char *)(iter - 1);
            iter -= 1;
            if (v33 == 46)
            {
                sub_140002900(a2);
            }
            else if (v33 == 44)
            {
                *v0 = a2->field_20;
                if (a2->field_20)
                    sub_140002ac0(v0, 1, a2);
            }
            else
            {
                sub_140002680(v33, a2);
            }
        } while (iter != &v0[1]);
    }
    while (1)
    {
        v34 = a2->field_10;
        a2->field_10 = v34 - 1;
        if ((int)v34 <= 0)
            break;
        sub_140002680(48, a2);
    }
    sub_140002680((unsigned short)a2->field_8 & 32 | 80, a2);
    a2->field_c = a2->field_c + v20;
    a2->field_8 = a2->field_8 | 448;
    sub_140003690(v6, a2);
    return;
}


typedef struct ustruct_6 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[6];
    unsigned short field_20;
    char padding_22[1];
    unsigned short field_23;
    char padding_25[3];
    int field_28;
    int field_2c;
} ustruct_6;

void sub_140003f10(unsigned int a0, char *a1, int a2, ustruct_6 *a3)
{
    int v1;  // r10d
    int v2;  // r8d
    unsigned int v11;  // ecx
    unsigned long v3;  // rsi
    int v4;  // r8d
    int v5;  // ecx
    int v6;  // ecx
    int v7;  // ecx
    int i;  // eax
    int v9;  // eax
    int v10;  // ecx

    v1 = 1;
    v2 = a2 - 1;
    v3 = v2;
    v4 = v2 >> 31;
    v5 = (long long)(v3 * 1717986919) >> 0x22;
    v6 = v5 - v4;
    if (v5 != v4)
    {
        do
        {
            v7 = v6 >> 31;
            v1 += 1;
            i = (long long)(v6 * 1717986919) >> 0x22;
            v6 = i - v7;
        } while (i != v7);
    }
    v9 = a3->field_2c;
    if (v9 == -0x1)
    {
        a3->field_2c = 2;
        v9 = 2;
    }
    if (v9 <= v1)
        v9 = v1;
    v10 = v9 + 2;
    a3->field_c = ((int)a3->field_c <= v10 ? 0xffffffff : a3->field_c - v10);
    sub_140002c90(a0, a1, 1, a3);
    v11 = a3->field_8;
    a3->field_10 = a3->field_2c;
    a3->field_8 = v11 | 448;
    sub_140002680((unsigned short)v11 & 32 | 69, a3);
    a3->field_c = a3->field_c + v9 + 1;
    sub_140003690(v3, a3);
    return;
}


typedef struct ustruct_7 {
    void* field_0;
    unsigned int field_8;
    int field_c;
    int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[6];
    unsigned short field_20;
    char padding_22[1];
    unsigned short field_23;
    char padding_25[3];
    int field_28;
    int field_2c;
} ustruct_7;

typedef struct st_1400029d0_0 {
    unsigned long long field_0;
    unsigned int field_8;
} st_1400029d0_0;

void sub_140003ff0(long double *a0, ustruct_7 *a1)
{
    long double v4;  // mm7
    unsigned int v5;  // r8d
    unsigned long v6;  // rsi
    st_1400029d0_0 v0;  // [bp-0x38]
    unsigned int v1;  // [bp-0x20]
    int v2;  // [bp-0x1c]

    v4 = *a0;
    if (a1->field_10 >= 0)
    {
        v5 = a1->field_10 + 1;
    }
    else
    {
        a1->field_10 = 6;
        v5 = 7;
    }
    *(long double *)&v0.field_0 = v4;
    v6 = sub_1400029d0(2, &v0, v5, &v2, &v1);
    if (v2 != -0x8000)
    {
        sub_140003f10(v1, v6, v2, a1);
        sub_140004d40(v6);
    }
    else
    {
        sub_140002860(v1, v6, a1);
        sub_140004d40(v6);
    }
    return;
}


typedef struct ustruct_6 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[6];
    unsigned short field_20;
    char padding_22[1];
    unsigned short field_23;
    char padding_25[3];
    int field_28;
    int field_2c;
} ustruct_6;

typedef struct st_1400029d0_0 {
    unsigned long long field_0;
    unsigned int field_8;
} st_1400029d0_0;

void sub_140004090(long double *a0, ustruct_6 *a1)
{
    int v4;  // r8d
    long double v5;  // mm7
    unsigned long v6;  // rsi
    unsigned int v7;  // eax
    unsigned int v8;  // eax
    int v9;  // eax
    int v10;  // eax
    st_1400029d0_0 v0;  // [bp-0x48]
    unsigned int v1;  // [bp-0x30]
    int v2;  // [bp-0x2c]

    v4 = a1->field_10;
    v5 = *a0;
    if (v4 < 0)
    {
        a1->field_10 = 6;
        v4 = 6;
    }
    else if (!v4)
    {
        a1->field_10 = 1;
        v4 = 1;
    }
    *(long double *)&v0.field_0 = v5;
    v6 = sub_1400029d0(2, &v0, v4, &v2, &v1);
    if (v2 != -0x8000)
    {
        v7 = a1->field_8 & 0x800;
        if (v2 >= -0x3 && v2 <= (int)a1->field_10)
        {
            if (v7)
            {
                a1->field_10 = a1->field_10 - v2;
            }
            else
            {
                v8 = strlen(v6);
                v9 = v8 - v2;
                a1->field_10 = v9;
                if ((int)(v8 - v2) < 0 && (int)a1->field_c > 0)
                    a1->field_c = v9 + a1->field_c;
            }
            sub_140002c90(v1, v6, v2, a1);
            while (1)
            {
                v10 = a1->field_c;
                a1->field_c = v10 - 1;
                if (v10 <= 0)
                    break;
                sub_140002680(32, a1);
            }
        }
        else
        {
            a1->field_10 = (!v7 ? (unsigned int)strlen(v6) - 1 : a1->field_10 - 1);
            sub_140003f10(v1, v6, v2, a1);
        }
    }
    else
    {
        sub_140002860(v1, v6, a1);
    }
    sub_140004d40(v6);
    return;
}


typedef struct ustruct_6 {
    void* field_0;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
    char padding_1a[6];
    unsigned short field_20;
    char padding_22[1];
    unsigned short field_23;
    char padding_25[3];
    int field_28;
    int field_2c;
} ustruct_6;


unsigned long long sub_1400041f0(unsigned int a0, unsigned long a1, unsigned int a2, unsigned short *a3, void* *node)
{
    unsigned short *v22;  // rsi
    unsigned int *err;  // rax
    unsigned int v32;  // r12d
    unsigned long v33;  // rcx
    unsigned int v34;  // eax
    void* *v35;  // rcx
    unsigned int v36;  // eax
    void* *v37;  // rax
    unsigned int v38;  // edx
    void* v39;  // rax
    void* *v40;  // rax
    void* v41;  // rcx
    unsigned int v24;  // edi
    void* *v42;  // rax
    unsigned int v43;  // eax
    void* *v44;  // rbx
    unsigned int v45;  // eax
    unsigned int v46;  // eax
    unsigned int v47;  // eax
    unsigned long long v49;  // rdx
    void* v50;  // rcx
    void* v51;  // rdx
    unsigned short *v25;  // rbx
    unsigned long long v52;  // rcx
    unsigned short v53;  // bx
    unsigned int v54;  // r10d
    unsigned short v55;  // dx
    unsigned int v56;  // r9d
    unsigned short v57;  // dx
    unsigned int v58;  // r8d
    unsigned int v59;  // ecx
    unsigned long long v26;  // rax
    unsigned short v62;  // dx
    void* v63;  // rax
    unsigned short v64;  // dx
    unsigned short v65;  // cx
    unsigned short v66;  // cx
    void* *v67;  // rax
    void* *v68;  // rbx
    void* v69;  // r12
    int v70;  // eax
    unsigned short *v27;  // rcx
    unsigned short v28;  // dx
    unsigned short *iter;  // r10
    char *v30;  // r11
    unsigned int v31;  // r14d
    char *v0;  // [bp-0xd0]
    void* *v1;  // [bp-0xc8], Other Possible Types: void*
    unsigned long long v2;  // [bp-0xc0]
    unsigned short *v3;  // [bp-0xb8]
    unsigned int v4;  // [bp-0xac]
    long double v5;  // [bp-0xa8]
    void* v6;  // [bp-0xa8]
    char v7;  // [bp-0x8a]
    void* v8;  // [bp-0x88]
    unsigned int v9;  // [bp-0x88]
    long long v10;  // [bp-0x80], Other Possible Types: unsigned long long
    ustruct_6 v11;  // [bp-0x78]
    char v13[12];  // [bp-0x6c], Other Possible Types: uint96_t, unsigned int
    unsigned short v15;  // [bp-0x60]
    unsigned int v16;  // [bp-0x5c]
    unsigned short v17;  // [bp-0x58]
    int v18;  // [bp-0x54]
    unsigned int v19;  // [bp-0x50]
    unsigned int v20;  // [bp-0x4c]

    v22 = a3;
    err = _errno();
    v24 = a0 & 0x6000;
    v19 = a2;
    v25 = v22 + 1;
    v13 = _INSERT(CONCAT(v13, 0), 4, 0xfffffffdffffffff);
    v15 = 0;
    v26 = *v22;
    v11.field_0 = a1;
    v11.field_8 = v24;
    *(unsigned int *)v13 = 0xffffffff;
    v16 = 0;
    v17 = 0;
    v18 = 0;
    v20 = 0xffffffff;
    if (!(unsigned int)v26)
        return v26;
    v4 = errno;
    v27 = 0;
    do
    {
        if ((unsigned int)v26 != 37)
        {
            v26 = *v25;
            if (!v27)
                v27 = v22;
            v22 = v25;
        }
        else
        {
            if (v27)
            {
                *(unsigned long long *)v13 = 0xffffffffffffffff;
                sub_140002ac0(v27, (unsigned int)((long long)(v25 - v27) >> 1) - 1, &v11);
            }
            v28 = *v25;
            v11.field_8 = v24;
            *(unsigned long long *)v13 = 0xffffffffffffffff;
            if (!v28)
                return v18;
            iter = v25;
            v30 = &v13[0];
            v31 = 0;
            v32 = 0;
            while (1)
            {
                v22 = iter + 1;
                v33 = v28;
                switch (v28)
                {
                case 32:
                    if (v32)
                        goto LABEL_140004390;
                    v28 = iter[1];
                    v11.field_8 = v11.field_8 | 64;
                    iter = v22;
                    break;
                case 35:
                    if (v32)
                    {
LABEL_140004390:
                        v28 = iter[1];
                        iter = v22;
                        break;
                    }
                    else
                    {
                        v28 = iter[1];
                        v11.field_8 = v11.field_8 | 0x800;
                        iter = v22;
                        break;
                    }
                case 37:
                    *(unsigned long long *)v13 = 0xffffffffffffffff;
                    sub_140002ac0("%", 1, &v11);
                    goto LABEL_1400044c0;
                case 39:
                    if (v32)
                        goto LABEL_140004390;
                    v0 = v30;
                    v3 = iter;
                    v11.field_8 = v11.field_8 | 0x1000;
                    v1 = &v8;
                    v9 = 0;
                    v34 = sub_140007640(&v7, localeconv()->thousands_sep, 16, v1);
                    v30 = v0;
                    if ((int)v34 > 0)
                        v17 = v7;
                    v28 = v3[1];
                    v16 = v34;
                    iter = v22;
                    break;
                case 42:
                    if (!v30)
                        goto LABEL_1400045c2;
                    if (v32 & 0xfffffffd)
                    {
                        v28 = iter[1];
                        v30 = 0;
                        iter = v22;
                        v32 = 4;
                        break;
                    }
                    else
                    {
                        v35 = node + 1;
                        v36 = *(int *)node;
                        *(unsigned int *)v30 = v36;
                        if ((int)v36 >= 0)
                        {
LABEL_140004b6d:
                            v28 = iter[1];
                            node = v35;
                            iter = v22;
                            v30 = 0;
                            break;
                        }
                        else if (!v32)
                        {
                            v11.field_8 = v11.field_8 | 0x400;
                            *(unsigned int *)v13 = -*(unsigned int *)v13;
                            goto LABEL_140004b6d;
                        }
                        else
                        {
                            v28 = iter[1];
                            *(unsigned int *)&v13[4] = 0xffffffff;
                            iter = v22;
                            v30 = 0;
                            node = v35;
                            v32 = 2;
                            break;
                        }
                    }
                case 43:
                    if (v32)
                        goto LABEL_140004390;
                    v28 = iter[1];
                    v11.field_8 = v11.field_8 | 0x100;
                    iter = v22;
                    break;
                case 45:
                    if (v32)
                        goto LABEL_140004390;
                    v28 = iter[1];
                    v11.field_8 = v11.field_8 | 0x400;
                    iter = v22;
                    break;
                case 46:
                    if (v32 > 1)
                    {
LABEL_1400045c2:
                        v28 = iter[1];
                        v32 = 4;
                        iter = v22;
                        break;
                    }
                    else
                    {
                        v28 = iter[1];
                        *(unsigned int *)&v13[4] = 0;
                        iter = v22;
                        v30 = &v13[4];
                        v32 = 2;
                        break;
                    }
                case 48:
                    switch (v32)
                    {
                    case 0:
                        v28 = iter[1];
                        v11.field_8 = v11.field_8 | 0x200;
                        iter = v22;
                        break;
                        break;
                    default:
                        if (v32 > 3)
                            goto LABEL_140004837;
                        v33 = 48;
LABEL_1400045ed:
                        if (v32 == 2)
                            v32 = 3;
LABEL_140004376:
                        if (!v30)
                            goto LABEL_140004390;
                        if (*(int *)&v13[4] >= 0)
                        {
                            *(unsigned int *)&v13[4] = v33 + *(int *)&v13[4] * 10 - 48;
                            goto LABEL_140004390;
                        }
                        else
                        {
                            v28 = iter[1];
                            iter = v22;
                            *(unsigned int *)&v13[4] = (unsigned int)v33 - 48;
                            break;
                        }
                    }
                case 65:
                    v43 = v11.field_8;
                    goto LABEL_140004602;
                case 67:
                    *(unsigned int *)&v13[4] = 0xffffffff;
                    v44 = node + 1;
                    goto LABEL_14000469e;
                case 69:
                    v47 = v11.field_8;
                    goto LABEL_140004723;
                case 70:
                    v45 = v11.field_8;
                    goto LABEL_1400046c6;
                case 71:
                    v46 = v11.field_8;
                    goto LABEL_1400046fd;
                case 73:
                    v28 = iter[1];
                    if (v28 != 54)
                    {
                        if (v28 == 0x33)
                        {
                            if (iter[2] != 50)
                                goto LABEL_140004837;
                            v28 = iter[3];
                            v31 = 2;
                            iter += 3;
                            v32 = 4;
                            break;
                        }
                        else
                        {
                            iter = v22;
                            v31 = 3;
                            v32 = 4;
                            break;
                        }
                    }
                    else
                    {
                        if (iter[2] != 52)
                        {
LABEL_140004837:
                            v22 = v25;
                            *(unsigned long long *)v13 = 0xffffffffffffffff;
                            sub_140002ac0("%", 1, &v11);
                            goto LABEL_1400044c0;
                        }
                        else
                        {
                            v28 = iter[3];
                            v31 = 3;
                            iter += 3;
                            v32 = 4;
                            break;
                        }
                    }
                case 76:
                    v28 = iter[1];
                    v11.field_8 = v11.field_8 | 4;
                    iter = v22;
                    v32 = 4;
                    break;
                case 83:
                    v68 = node + 1;
LABEL_140004a20:
                    v69 = *node;
                    if (!*node)
                        v69 = L"(null)";
                    v70 = *(unsigned int *)((void*)v13 + 4);
                    if (v70 >= 0)
                        sub_140002ac0(v69, sub_140007370(v69, v70), &v11);
                    else
                        sub_140002ac0(v69, wcslen(v69), &v11);
LABEL_1400048e2:
                    node = v68;
                    goto LABEL_1400044c0;
                case 88: case 111: case 117: case 120:
                    v11.field_8 = v11.field_8 & 0xfffffeff;
                    v37 = node;
                    if (v31 == 3)
                    {
                        v39 = *v37;
                    }
                    else if (v31 != 2)
                    {
                        v38 = *(int *)v37;
                        v39 = v38 & 0xffff;
                        if (v31 != 1)
                        {
                            v39 = v38;
                            if (v31 == 5)
                                v39 = v38 & 0xff;
                        }
                    }
                    else
                    {
                        v39 = *(int *)v37;
                    }
                    v8 = v39;
                    if ((unsigned int)v33 != 117)
                    {
                        sub_140003160(v33, v39, &v11);
                        goto LABEL_1400046f0;
                    }
                    else
                    {
                        sub_140003690((unsigned int)v39, &v11);
                        goto LABEL_1400046f0;
                    }
                case 97:
                    v43 = v11.field_8 | 32;
                    v11.field_8 = v43;
LABEL_140004602:
                    v51 = *node;
                    if ((char)v43 & 4)
                    {
                        v52 = *(long long *)v51;
                        v53 = (int)v51[8];
                        v54 = v53;
                        v55 = v53;
                        v56 = (unsigned int)(v52 >> 32) & 0x7fffffff | (unsigned int)v52;
                        if (0xfffe - ((-v56 | v56) >> 31 | v54 * 2 & 0xffff) & 0xffffffff0000)
                            goto LABEL_140004b2f;
                        if ((short)v55 < 0)
                            v11.field_8 = v43 | 128;
                        if (!(v55 & 0x7fff))
                        {
                            v57 = (v52 ? 49154 : v55 & 0x7fff);
LABEL_140004bad:
                            sub_140003a50(v52, v57, &v11);
                            goto LABEL_1400046f0;
                        }
                        else if ((v55 & 0x7fff) != 0x7fff || v56)
                        {
                            v57 = (v55 & 0x7fff) - 0x3fff;
                            goto LABEL_140004bad;
                        }
                        else
                        {
                            sub_140002860(v54 & 0x8000, "Inf", &v11);
                            goto LABEL_1400046f0;
                        }
                    }
                    else
                    {
                        v58 = v51 >> 32;
                        if ((int)(0x7ff00000 - ((-(unsigned int)v51 | (unsigned int)v51) >> 31 | v58 & 0x7fffffff)) >= 0)
                        {
                            v1 = v51;
                            v59 = v2;
                            if ((short)v59 < 0)
                                v11.field_8 = v43 | 128;
                            if ((v58 & 0x7ff00000) != 0x7ff00000 || v58 & 0xfffff || (unsigned int)v51 || !(v58 & 0xfffff) && !(unsigned int)v51 && !(v58 & 0x7ff00000))
                            {
                                v62 = v59;
                                v63 = v1;
                                v64 = v62 & 0x7fff;
                                if (v62 & 0x7fff)
                                {
                                    if ((short)v64 <= 0x3c00)
                                    {
                                        v65 = 15361 - (v62 & 0x7fff);
                                        v63 >>= (char)v65 & 63;
                                        v66 = v65 + v64;
                                    }
                                    else
                                    {
                                        if (!(v62 & 0x7fff))
                                            goto LABEL_140004b92;
                                        v66 = v64;
                                    }
                                    v57 = v66 - 0x3ffc;
                                    goto LABEL_140004b9d;
                                }
                                else
                                {
LABEL_140004b92:
                                    v57 = (v63 ? 64517 : v62 & 0x7fff);
LABEL_140004b9d:
                                    v52 = v63 >> 3;
                                    goto LABEL_140004bad;
                                }
                            }
                            else
                            {
                                sub_140002860(v59 & 0x8000, "Inf", &v11);
                                goto LABEL_1400046f0;
                            }
                        }
                        else
                        {
LABEL_140004b2f:
                            sub_140002860(0, "NaN", &v11);
                            goto LABEL_1400046f0;
                        }
                    }
                case 99:
                    v67 = node;
                    *(unsigned int *)&v13[4] = 0xffffffff;
                    v44 = v67 + 1;
                    if (v31 - 2 > 1)
                    {
                        v8 = (void*)(char)*(int *)v67;
                        sub_1400026e0(&v8, 1, &v11);
                        node = v44;
                        goto LABEL_1400044c0;
                    }
LABEL_14000469e:
                    v8 = (void*)(short)*(int *)node;
                    sub_140002ac0(&v8, 1, &v11);
                    node = v44;
                    goto LABEL_1400044c0;
                case 100: case 105:
                    v40 = node;
                    v11.field_8 = v11.field_8 | 128;
                    if (v31 != 3)
                    {
                        v41 = *(int *)node;
                        if (v31 == 2)
                        {
LABEL_140004458:
                            v8 = v41;
                        }
                        else if (v31 == 1)
                        {
                            v41 = (unsigned short)v41;
                            v8 = v41;
                        }
                        else if (v31 == 5)
                        {
                            v41 = (char)v41;
                            goto LABEL_140004458;
                        }
                    }
                    else
                    {
                        v41 = *v40;
                        v8 = v41;
                    }
                    v10 = v41 >> 63;
                    sub_140003690((unsigned int)v41, &v11);
                    node = v40 + 1;
                    goto LABEL_1400044c0;
                case 101:
                    v47 = v11.field_8 | 32;
                    v11.field_8 = v47;
LABEL_140004723:
                    if ((char)v47 & 4)
                    {
                        v5 = *(long double *)*node;
                        sub_140003ff0(&v5, &v11);
                    }
                    else
                    {
                        v1 = *node;
                        v6 = v1;
                        sub_140003ff0(&v6, &v11);
                    }
LABEL_1400046f0:
                    node += 1;
                    goto LABEL_1400044c0;
                case 102:
                    v45 = v11.field_8 | 32;
                    v11.field_8 = v45;
LABEL_1400046c6:
                    if ((char)v45 & 4)
                    {
                        v5 = *(long double *)*node;
                        sub_140003070(&v5, &v11);
                        goto LABEL_1400046f0;
                    }
                    else
                    {
                        v1 = *node;
                        v6 = v1;
                        sub_140003070(&v6, &v11);
                        goto LABEL_1400046f0;
                    }
                case 103:
                    v46 = v11.field_8 | 32;
                    v11.field_8 = v46;
LABEL_1400046fd:
                    if ((char)v46 & 4)
                    {
                        v5 = *(long double *)*node;
                        sub_140004090(&v5, &v11);
                        goto LABEL_1400046f0;
                    }
                    else
                    {
                        v1 = *node;
                        v6 = v1;
                        sub_140004090(&v6, &v11);
                        goto LABEL_1400046f0;
                    }
                case 104:
                    v28 = iter[1];
                    if (v28 != 104)
                    {
                        iter = v22;
                        v31 = 1;
                        v32 = 4;
                        break;
                    }
                    else
                    {
                        v28 = iter[2];
                        v31 = 5;
                        iter += 2;
                        v32 = 4;
                        break;
                    }
                case 106: case 116: case 122:
                    v28 = iter[1];
                    v31 = 3;
                    iter = v22;
                    v32 = 4;
                    break;
                case 108:
                    v28 = iter[1];
                    if (v28 != 108)
                    {
                        iter = v22;
                        v31 = 2;
                        v32 = 4;
                        break;
                    }
                    else
                    {
                        v28 = iter[2];
                        v31 = 3;
                        iter += 2;
                        v32 = 4;
                        break;
                    }
                case 109:
                    sub_140002980(strerror(v4), &v11);
                    goto LABEL_1400044c0;
                case 110:
                    v49 = v18;
                    v50 = *node;
                    if (v31 == 5)
                    {
                        *(char *)v50 = v49;
                        goto LABEL_1400046f0;
                    }
                    else if (v31 == 1)
                    {
                        *(unsigned short *)v50 = v49;
                        goto LABEL_1400046f0;
                    }
                    else if (v31 == 2 || v31 != 3)
                    {
                        *(unsigned int *)v50 = v49;
                        goto LABEL_1400046f0;
                    }
                    else
                    {
                        *(unsigned long long *)v50 = v49;
                        goto LABEL_1400046f0;
                    }
                case 112:
                    if (!v32 && v11.field_8 == v24)
                    {
                        *(unsigned int *)&v13[4] = 16;
                        v11.field_8 = _INSERT(v24, 1, *(char *)((void*)&v24 + 1) | 2);
                    }
                    v42 = node;
                    v10 = 0;
                    v8 = *v42;
                    sub_140003160(120, *v42, &v11);
                    node = v42 + 1;
                    goto LABEL_1400044c0;
                case 115:
                    v68 = node + 1;
                    if (v31 - 2 > 1)
                    {
                        sub_140002980(*node, &v11);
                        goto LABEL_1400048e2;
                    }
                    goto LABEL_140004a20;
                default:
                    if (v28 - 48 <= 9 && v32 <= 3)
                    {
                        if (!v32)
                        {
                            v32 = 1;
                            goto LABEL_140004376;
                        }
                        goto LABEL_1400045ed;
                    }
                    goto LABEL_140004837;
                }
                if (!v28)
                    return v18;
            }
LABEL_1400044c0:
            v26 = *v22;
            v27 = 0;
        }
        v25 = v22 + 1;
    } while ((unsigned int)v26);
    if (!v27)
        return v18;
    *(unsigned long long *)&v13 = 0xffffffffffffffff;
    sub_140002ac0(v27, ((long long)(v25 - v27) >> 1 & 0xffffffff) - 1, &v11);
    return v18;
}



long long sub_140004c80(int i)
{
    unsigned int v1;  // ebx
    unsigned int v2;  // eax
    unsigned int *v3;  // rax

    v1 = 0;
    if (i > 27)
    {
        v2 = 4;
        do
        {
            v2 *= 2;
            v1 += 1;
        } while ((int)(v2 + 23) < i);
    }
    v3 = sub_1400067a0(v1);
    *v3 = v1;
    return v3 + 1;
}


typedef struct st_140004cc0_0 {
    unsigned int field_0;
    char field_4;
} st_140004cc0_0;

typedef struct st_140004cc0_1 {
    char field_0;
} st_140004cc0_1;


char * sub_140004cc0(char *a0, st_140004cc0_1 **a1, int i)
{
    unsigned int v1;  // eax
    unsigned int v2;  // ebx
    st_140004cc0_0 *v3;  // rax
    char *iter;  // rdx
    char v5;  // cl
    char *node;  // rax
    char j;  // cl

    if (i > 27)
    {
        v1 = 4;
        v2 = 0;
        do
        {
            v1 *= 2;
            v2 += 1;
        } while (i > (int)(v1 + 23));
    }
    else
    {
        v2 = 0;
    }
    v3 = sub_1400067a0(v2);
    iter = a0 + 1;
    v3->field_0 = v2;
    v5 = *a0;
    v3->field_4 = v5;
    node = &v3->field_4;
    if (v5)
    {
        do
        {
            j = *iter;
            node += 1;
            iter += 1;
            *node = j;
        } while (j);
    }
    if (a1)
        *a1 = node;
    return &v3->field_4;
}



long long sub_140004d40(void* a0)
{
    *(long long *)&a0[4] = _mm_cvtsi128_si64(_mm_unpacklo_epi32(*(int *)((char *)a0 - 4), __float_as_int(__int_as_float((unsigned int)(1 << ((char)*(int *)((char *)a0 - 4) & 31))))));
    return sub_1400068a0(a0 - 4);
}


typedef struct st_140004d70_0 {
    char padding_0[20];
    int field_14;
    unsigned int field_18;
    unsigned int field_1c;
} st_140004d70_0;


unsigned int sub_140004d70(st_140004d70_0 *a0, st_140004d70_0 *a1)
{
    unsigned int node;  // esi
    unsigned int *v4;  // rbx
    unsigned int *v13;  // r8
    unsigned int *v14;  // r9
    unsigned int *v15;  // r9
    unsigned int *v16;  // r8
    unsigned long long v17;  // rax
    unsigned long long v18;  // rax
    unsigned long long v19;  // rdx
    unsigned int *v20;  // rcx
    unsigned int *v21;  // rbx
    unsigned int *v22;  // rcx
    unsigned int *v5;  // r12
    unsigned long long v23;  // rax
    unsigned int *v24;  // rax
    unsigned long long v6;  // r10
    unsigned int *i;  // rdi
    unsigned int *iter;  // r10
    unsigned int v9;  // ecx
    unsigned int v10;  // eax
    unsigned long long v11;  // r14
    unsigned long long v12;  // rcx
    unsigned int v0;  // [bp-0x50]
    unsigned int v1;  // [bp-0x4c]

    if (a0->field_14 < a1->field_14)
        return 0;
    node = a1->field_14 - 1;
    v4 = &a1->field_18;
    v5 = &a0->field_18;
    v6 = node * 4;
    i = (char *)v4 + v6;
    iter = v6 + (char *)v5;
    v9 = *i + 1;
    v10 = *iter / v9;
    v0 = v10;
    v1 = v10;
    if (*iter >= v9)
    {
        v11 = 0;
        v12 = 0;
        v13 = v5;
        v14 = v4;
        do
        {
            v15 = v14 + 1;
            v16 = v13 + 1;
            v17 = v10 * *v14 + v11;
            v11 = v17 >> 32;
            v18 = *v13 - (v17 & 0xffffffff) - v12;
            *(unsigned int *)((char *)v16 - 4) = v18;
            v12 = (unsigned int)(v18 >> 32) & 1;
            v13 = v16;
            v14 = v15;
        } while (i >= v14);
        if (*iter)
            goto LABEL_140004e26;
        while (1)
        {
            iter = (char *)iter - 4;
            if (v5 >= iter || *iter)
                break;
            node -= 1;
        }
        a0->field_14 = node;
        if (sub_140006ec0(a0, a1) >= 0)
        {
LABEL_140004e35:
            v19 = 0;
            v20 = v5;
            do
            {
                v21 = v4 + 1;
                v22 = v20 + 1;
                v23 = *v20 - *v4 - v19;
                *(unsigned int *)((char *)v22 - 4) = v23;
                v19 = (unsigned int)(v23 >> 32) & 1;
                v4 = v21;
                v20 = v22;
            } while (i >= v4);
            v24 = &v5[node];
            if (*v24)
            {
                v1 = v0 + 1;
            }
            else
            {
                while (1)
                {
                    v24 = (char *)v24 - 4;
                    if (v5 >= v24 || *v24)
                        break;
                    node -= 1;
                }
                a0->field_14 = node;
                v1 = v0 + 1;
            }
        }
    }
    else
    {
LABEL_140004e26:
        if (sub_140006ec0(a0, a1) >= 0)
            goto LABEL_140004e35;
    }
    return v1;
}


typedef struct st_140004ef0_3 {
    char padding_0[16];
    unsigned int field_10;
} st_140004ef0_3;

typedef struct st_140004ef0_2 {
    char padding_0[20];
    unsigned int field_14;
} st_140004ef0_2;

typedef struct st_140004ef0_0 {
    int field_0;
    int field_4;
    char padding_8[4];
    unsigned int field_c;
    char padding_10[4];
    int field_14;
} st_140004ef0_0;

typedef struct st_140004ef0_4 {
    char padding_0[8];
    unsigned int field_8;
    char padding_c[4];
    char field_10;
    char padding_11[3];
    int field_14;
} st_140004ef0_4;

typedef struct ustruct_9 {
    char padding_0[20];
    int field_14;
    unsigned int field_18;
    unsigned int field_1c;
} ustruct_9;

typedef struct ustruct_10 {
    char field_0;
    char padding_1[19];
    int field_14;
    unsigned int field_18;
    unsigned int field_1c;
} ustruct_10;

extern unsigned long long g_1400096a0[];

char * sub_140004ef0(st_140004ef0_0 *a0, unsigned int a1, void* a2, unsigned int *a3, unsigned int a4, int a5, int *a6, char **a7)
{
    unsigned int v26;  // edi
    void* v27;  // rsi
    unsigned long v36;  // r8
    unsigned long v126;  // rax
    unsigned long long v127;  // r12
    int v128;  // eax
    unsigned int v129;  // edx
    int v130;  // eax
    char v131;  // r14b
    char v132;  // r14b
    char *iter;  // r14
    int v134;  // eax
    ustruct_9 *v135;  // rsi
    void* j;  // rcx
    unsigned int v136;  // r8d
    st_140004ef0_2 *v137;  // r9
    st_140004ef0_4 *v138;  // rsi
    st_140004ef0_4 *v139;  // rdi
    unsigned long long v140;  // rdx
    void* v141;  // rax
    int v142;  // eax
    char *v143;  // r15
    unsigned int v144;  // r14d
    unsigned int v145;  // esi
    void* v38;  // rax
    unsigned int v146;  // r12d
    st_140004ef0_3 *v147;  // rdx
    unsigned int v148;  // edx
    unsigned int v149;  // edx
    int v150;  // eax
    char *v151;  // r12
    st_140004ef0_4 *v152;  // rcx
    char *v153;  // r10
    char v154;  // r8b
    unsigned int v155;  // r8d
    void* v39;  // rax
    unsigned int v156;  // r14d
    char *v157;  // r15
    st_140004ef0_4 *v158;  // rax
    char *v160;  // rdx
    unsigned int v161;  // eax
    char **v163;  // rbx
    char **v164;  // rdx
    int v165;  // r8d
    long long v40;  // rax
    char *v166;  // rcx
    char *v41;  // rax
    unsigned long long v42;  // r14
    unsigned int v43;  // edx
    unsigned long v44;  // r14
    unsigned long v45;  // rax
    unsigned int *v28;  // r15
    unsigned long v46;  // r10
    int v47;  // r8d
    int v48;  // ecx
    unsigned long v49;  // rdx
    unsigned long long v50;  // rax
    int v51;  // r9d
    double v52;  // xmm0lq
    int iter1;  // r11d
    double v55;  // r10
    unsigned int v29;  // eax
    unsigned int v56;  // eax
    int v58;  // eax
    int v59;  // eax
    unsigned int v60;  // eax
    int v61;  // eax
    int v62;  // ecx
    unsigned long v63;  // r11
    double v64;  // r10
    int v65;  // ecx
    unsigned int v30;  // ebx
    char v66;  // dil
    char v67;  // dil
    double v68;  // xmm0lq
    unsigned long long v69;  // rdx
    int iter2;  // r8d
    int v71;  // eax
    unsigned long v72;  // xmm2lq
    int v73;  // ecx
    char *v74;  // rdx
    double v75;  // xmm1lq
    int i;  // r13d
    double v76;  // xmm0lq
    double v77;  // xmm0lq
    int v78;  // ecx
    char v79;  // cl
    char *v80;  // rsi
    char v81;  // r9b
    double v82;  // xmm4lq
    double v83;  // xmm1lq
    double v84;  // xmm1lq
    int v85;  // ecx
    unsigned int v32;  // eax
    double v86;  // xmm2lq
    int v87;  // r8d
    st_140004ef0_4 *v88;  // rdi
    unsigned long v89;  // r13
    double v90;  // xmm0lq
    double v91;  // xmm1lq
    double v92;  // 8998
    st_140004ef0_2 *v93;  // r9
    int v94;  // eax
    unsigned long idx;  // rax
    unsigned long long v33;  // rcx
    double v96;  // xmm0lq
    char *v97;  // rsi
    int v98;  // eax
    double v99;  // xmm0lq
    double v100;  // xmm0lq
    double v101;  // xmm0lq
    char *v102;  // rax
    char *v103;  // rax
    char v104;  // cl
    unsigned int v105;  // edi
    ustruct_10 *v34;  // rbx
    unsigned int v106;  // r13d
    int v107;  // eax
    int v108;  // ecx
    int v109;  // edi
    int v110;  // edi
    int v111;  // edx
    int v112;  // eax
    unsigned int v113;  // eax
    int v114;  // r8d
    unsigned int v115;  // edi
    unsigned int *v35;  // rdx
    int v116;  // ecx
    int v117;  // edi
    unsigned int v118;  // edi
    int v119;  // edi
    unsigned int v120;  // edx
    unsigned int v121;  // ecx
    unsigned long long v122;  // rax
    st_140004ef0_2 *v123;  // rax
    unsigned int v124;  // r11d
    unsigned int v125;  // r12d
    double v0;  // [bp-0xe0]
    int v1;  // [bp-0xd8]
    unsigned int v2;  // [bp-0xd4]
    double v3;  // [bp-0xd0]
    unsigned int v4;  // [bp-0xd0]
    int v5;  // [bp-0xc8]
    unsigned int v6;  // [bp-0xc4]
    unsigned int v7;  // [bp-0xc0]
    int v8;  // [bp-0xbc]
    int v9;  // [bp-0xbc]
    unsigned int *v10;  // [bp-0xb8], Other Possible Types: int
    st_140004ef0_3 *v11;  // [bp-0xb0], Other Possible Types: unsigned int
    unsigned int v12;  // [bp-0xb0]
    char *v13;  // [bp-0xa8]
    char *v14;  // [bp-0xa0], Other Possible Types: st_140004ef0_2 *, int, unsigned int, unsigned long
    st_140004ef0_2 *node;  // [bp-0x98], Other Possible Types: void*, int, unsigned int
    st_140004ef0_2 *v16;  // [bp-0x90], Other Possible Types: int
    double v17;  // [bp-0x90]
    unsigned int v18;  // [bp-0x88]
    char *v19;  // [bp-0x88]
    int v20;  // [bp-0x80]
    int v21;  // [bp-0x7c]
    unsigned int *v22;  // [bp-0x78], Other Possible Types: ustruct_9 *, st_140004ef0_2 *, unsigned long long, unsigned long, unsigned int
    ustruct_9 *v23;  // [bp-0x70], Other Possible Types: st_140004ef0_2 *, unsigned long long
    unsigned int k;  // [bp-0x4c], Other Possible Types: int

    v26 = *a3;
    *(unsigned int *)&v23 = a4;
    v27 = a2;
    *(unsigned int *)&v22 = a1;
    v28 = a3;
    v21 = a5;
    *a3 = v26 & 0xffffffcf;
    v29 = v26 & 7;
    if (v29 != 3)
    {
        v30 = v26;
        *(unsigned int *)&v19 = v30 & 4;
        if (!(v30 & 4))
        {
            if (v29)
            {
                i = a0->field_0;
                v32 = 32;
                v33 = 0;
                if (i > 32)
                {
                    do
                    {
                        v32 *= 2;
                        v33 = (unsigned int)v33 + 1;
                    } while (i > (int)v32);
                }
                v34 = sub_1400067a0(v33);
                v35 = &v34->field_18;
                v36 = i - 1 >> 5;
                j = v27 + v36 * 4;
                v38 = v27;
                do
                {
                    v39 = v38 + 4;
                    v35 += 1;
                    *(int *)((char *)v35 - 4) = *(int *)v38;
                    v38 = v39;
                } while (j >= v38);
                v40 = v36 * 4 + 4;
                if (j + 1 < v27 + 1)
                    v40 = 4;
                v41 = &(&v34->field_0)[v40];
                v42 = v40 >> 2;
                do
                {
                    v43 = v42;
                    v42 = (unsigned int)v42 - 1;
                    if (*(int *)&v41[20])
                    {
                        v44 = (int)v42;
                        v34->field_14 = v43;
                        v42 = v43 * 32 - ((unsigned int)(ExpCmpNE((&v34->field_18)[v44], 0) ? 63 - Clz((&v34->field_18)[v44]) : v41 & 0xffffffff) ^ 31) & 0xffffffff;
                        goto LABEL_140005024;
                    }
                    v41 -= 4;
                } while ((unsigned int)v42);
                v34->field_14 = 0;
LABEL_140005024:
                k = sub_140006620(v34);
                *(unsigned int *)&v14 = v22;
                if (k)
                {
                    sub_140006510(v34, k);
                    v45 = k;
                    v42 -= v45;
                    *(unsigned int *)&v14 = (unsigned int)v22 + (unsigned int)v45;
                }
                if (v34->field_14)
                {
                    v46 = __double_as_longlong(sub_1400070e0(v34, &k));
                    v47 = (unsigned int)v14 + (unsigned int)v42;
                    v48 = v47 - 1;
                    v49 = (unsigned int)(v46 >> 32) & 0xfffff | 0x3ff00000;
                    v50 = v46 & 0xffffffff | v49 * 0x100000000;
                    v51 = (v48 >= 0 ? v48 : 1 - v47) - 1077;
                    v52 = (__longlong_as_double(v50) - 1.5) * 0.289529654602168 + 0.1760912590558 + (double)v48 * 0.301029995663981;
                    if (v51 > 0)
                        v52 += (double)v51 * 7e-17;
                    iter1 = (int)v52;
                    if (0.0 > v52 && (double)iter1 != v52)
                        iter1 -= 1;
                    *(unsigned long long *)&v0 = v50 & 0xffffffff | (v49 + v48 * 0x100000 & 0xffffffff) * 0x100000000;
                    v55 = v0;
                    v56 = (v42 & 0xffffffff) - v48;
                    node = v56 - 1;
                    if ((unsigned int)iter1 > 22)
                    {
                        v6 = 1;
                        goto LABEL_140005277;
                    }
                    else if (*(double *)&g_1400096a0[iter1] <= v0)
                    {
                        v6 = 0;
                        v11 = 0;
                        if ((int)v56 <= 0)
                        {
                            node = 0;
                            v11 = 1 - v56;
                        }
LABEL_140005178:
                        v12 = v11;
                        node += iter1;
                        v10 = iter1;
                        v8 = 0;
                    }
                    else
                    {
                        v6 = 0;
                        iter1 -= 1;
LABEL_140005277:
                        v11 = 0;
                        if ((int)node < 0)
                        {
                            node = 0;
                            v11 = 1 - v56;
                        }
                        if (iter1 >= 0)
                            goto LABEL_140005178;
                        v12 = v11 - iter1;
                        v10 = iter1;
                        v8 = -iter1;
                        iter1 = 0;
                    }
                    v58 = v23;
                    if ((unsigned int)v58 <= 9)
                    {
                        if (v58 <= 5)
                        {
                            v2 = (unsigned int)(v47 + 0x3fd) <= 2039;
                            v59 = v23;
                            if (v59 == 4)
                                goto LABEL_140005934;
                            if (v59 == 5)
                                goto LABEL_140005d4f;
                            v7 = 0;
                            if (v59 == 2)
                                goto LABEL_14000593b;
                            if (v59 != 3)
                                goto LABEL_140005530;
                        }
                        else
                        {
                            v2 = 0;
                            v60 = v58 - 4;
                            *(unsigned int *)&v23 = v60;
                            if (v60 == 4)
                            {
LABEL_140005934:
                                v7 = 1;
LABEL_14000593b:
                                v62 = (v21 > 0 ? v21 : 1);
                                v1 = v62;
                                v61 = v62;
                                v16 = v62;
                                v21 = v62;
LABEL_140005330:
                                v3 = v55;
                                v5 = iter1;
                                k = v61;
                                v63 = v5;
                                v64 = v3;
                                v13 = sub_140004c80(v62);
                                v20 = a0->field_c - 1;
                                if (a0->field_c == 1)
                                    goto LABEL_140005384;
                                goto LABEL_14000535f;
                            }
                            else if (v60 != 5)
                            {
                                v7 = 0;
                                if (v60 == 2)
                                    goto LABEL_14000593b;
                                *(unsigned int *)&v23 = 3;
                            }
                            else
                            {
LABEL_140005d4f:
                                v7 = 1;
                            }
                        }
                        v1 = v10 + v21;
                        v16 = v1 + 1;
                        v61 = (v16 > 0 ? v16 : 1);
                        v62 = v61;
                        goto LABEL_140005330;
                    }
                    *(unsigned int *)&v23 = 0;
                    v2 = (unsigned int)(v47 + 0x3fd) <= 2039;
LABEL_140005530:
                    v17 = v55;
                    v21 = iter1;
                    k = (int)((double)i * 0.30103) + 3;
                    v63 = v21;
                    v64 = v17;
                    v13 = sub_140004c80(k);
                    v20 = a0->field_c - 1;
                    if (a0->field_c == 1)
                    {
                        v21 = 0;
                        if ((int)(unsigned int)v14 >= 0)
                        {
                            v7 = 1;
                            v1 = -0x1;
                            v16 = -0x1;
                            goto LABEL_140005640;
                        }
                        else
                        {
                            v1 = -0x1;
                            v16 = -0x1;
LABEL_140005766:
                            v105 = (unsigned int)v14;
                            v106 = i - v42;
                            v107 = v106 + 1;
                            k = v107;
                            if ((int)(v105 - v106) < a0->field_4)
                            {
                                v108 = v23;
                                if (v108 - 3 & 0xfffffffd)
                                {
                                    v109 = v16;
                                    v107 = v105 - a0->field_4 + 1;
                                    k = v107;
                                    if (!(v109 > 0 & 1 < v108) || v107 <= v109)
                                        goto LABEL_1400057b8;
                                    v110 = v16;
                                    v111 = v8;
                                    v112 = v110 - 1;
                                    if (v111 < v112)
                                    {
LABEL_140005f39:
                                        v9 = v112;
                                        v114 = 0;
                                        v119 = v16;
                                        node += v119;
                                        v63 += v112 - v8;
                                        v120 = v12;
                                        k = v119;
                                        v89 = v120;
                                        v12 = v119 + v120;
                                        v8 = v9;
                                    }
                                    else
                                    {
                                        v113 = v12;
                                        node += v110;
                                        k = v110;
                                        v114 = v111 - v112;
                                        v89 = v113;
                                        v12 = v113 + v110;
                                    }
                                }
                                else
                                {
LABEL_140005d1a:
                                    v116 = v16;
                                    v117 = v8;
                                    v112 = v116 - 1;
                                    if (v117 < v112)
                                        goto LABEL_140005f39;
                                    v114 = v117 - v112;
                                    if (v116 < 0)
                                    {
                                        k = 0;
                                        v89 = v12 - v16;
                                    }
                                    else
                                    {
                                        v118 = v12;
                                        node += v116;
                                        k = v116;
                                        v89 = v118;
                                        v12 = v116 + v118;
                                    }
                                }
                            }
                            else
                            {
                                if ((int)v23 > 1)
                                    goto LABEL_140005d1a;
LABEL_1400057b8:
                                v115 = v12;
                                node += v107;
                                v114 = v8;
                                v89 = v115;
                                v12 = v107 + v115;
                            }
                            v5 = v114;
                            *(unsigned int *)&v14 = v63;
                            v7 = 1;
                            v63 = (unsigned int)v14;
                            v87 = v5;
                            v88 = sub_1400069d0(1);
                            goto LABEL_1400057ee;
                        }
                    }
                    v21 = 0;
                    v7 = 1;
                    v1 = -0x1;
                    v16 = -0x1;
LABEL_14000535f:
                    v20 = (v20 >= 0 ? v20 : 2);
                    if (!(v30 & 8))
                    {
LABEL_140005750:
                        if ((int)(unsigned int)v14 < 0)
                            goto LABEL_14000575b;
LABEL_140005640:
                        v94 = v10;
                        if (a0->field_14 >= v94)
                        {
                            idx = v94;
                            v86 = *(double *)&g_1400096a0[idx];
                            if (v21 >= 0 || v16 > 0)
                                goto LABEL_140005e1c;
                            if (v16 || v86 * 5.0 >= v0)
                                goto LABEL_14000595b;
                            v93 = 0;
                            v88 = 0;
                            v21 = (unsigned int)idx + 2;
                            v80 = v13;
                            goto LABEL_1400056a2;
                        }
                        else
                        {
LABEL_14000575b:
                            if (v7)
                                goto LABEL_140005766;
                            v87 = v8;
                            v89 = v12;
                            v88 = 0;
                            goto LABEL_1400057ee;
                        }
                    }
                    v20 = 3 - v20;
LABEL_140005384:
                    v65 = v16;
                    v66 = v2;
                    v67 = v66 & (unsigned int)v65 <= 14;
                    if (!(v66 & (unsigned int)v65 <= 14) || v10 || v20)
                        goto LABEL_140005750;
                    k = 0;
                    v68 = v0;
                    if (!v6 || 1.0 <= v68)
                    {
                        v69 = __double_as_longlong(v68 + v68 + 7.0) & 0xffffffff | ((unsigned int)(__double_as_longlong(v68 + v68 + 7.0) >> 32) - 0x3400000) * 0x100000000;
                        if (v16)
                        {
                            v71 = v16;
                            iter2 = 0;
                            goto LABEL_14000540e;
                        }
                        goto LABEL_14000571f;
                    }
                    if (!v65)
                    {
                        v69 = __double_as_longlong(v68 + v68 + 7.0) & 0xffffffff | ((unsigned int)(__double_as_longlong(v68 + v68 + 7.0) >> 32) - 0x3400000) * 0x100000000;
LABEL_14000571f:
                        v90 = v68 - 5.0;
                        v91 = __longlong_as_double(v69);
                        if (v90 > v91)
                        {
                            v21 = 2;
                            v80 = v13;
                            v93 = 0;
                            v88 = 0;
                            goto LABEL_1400056a2;
                        }
                        v92 = fneg(v91);
                        if (v92 <= v90)
                            goto LABEL_140005748;
LABEL_14000595b:
                        v93 = 0;
                        v88 = 0;
LABEL_140005960:
                        v80 = v13;
                        *(unsigned int *)&v19 = 16;
                        v21 = -v21;
LABEL_1400056b1:
                        sub_1400068a0(v93);
                        if (v88)
                            goto LABEL_1400056be;
                    }
                    else
                    {
                        if (v1 <= 0)
                        {
LABEL_140005748:
                            v20 = 0;
                            goto LABEL_140005750;
                        }
                        v68 *= 10.0;
                        iter2 = -0x1;
                        v64 = __longlong_as_double(__double_as_longlong(v68));
                        v69 = __double_as_longlong(3.0 * v68 + 7.0) & 0xffffffff | ((unsigned int)(__double_as_longlong(3.0 * v68 + 7.0) >> 32) - 0x3400000) * 0x100000000;
                        v71 = v1;
LABEL_14000540e:
                        v72 = __double_as_longlong(__longlong_as_double(v69));
                        if (v7)
                        {
                            v73 = (int)v68;
                            v74 = v13 + 1;
                            v75 = 0.5 / *(long long *)((char *)&g_1400096a0[v71] - 8) - __longlong_as_double(v72);
                            *v13 = (char)v73 + 48;
                            v76 = v68 - (double)v73;
                            if (v75 <= v76)
                            {
                                while (1)
                                {
                                    if (v75 > 1.0 - v76)
                                    {
                                        v79 = *(v74 - 1);
                                        v80 = v13;
                                        goto LABEL_1400054e8;
                                    }
                                    k += 1;
                                    if (k >= v71)
                                        break;
                                    v77 = v76 * 10.0;
                                    v74 += 1;
                                    v75 *= 10.0;
                                    v78 = (int)v77;
                                    *(v74 - 1) = (char)v78 + 48;
                                    v76 = v77 - (double)v78;
                                    if (v75 > v76)
                                        goto LABEL_14000633d;
                                }
                                goto LABEL_140005748;
                            }
                            else
                            {
LABEL_14000633d:
                                v80 = v13;
                                v13 = v74;
                                *(unsigned int *)&v19 = (v76 != 0.0) * 16;
                                v21 = iter2 + 1;
                            }
                        }
                        else
                        {
                            v74 = v13;
                            v81 = 0;
                            v82 = __longlong_as_double(v72) * *(long long *)((char *)&g_1400096a0[v71] - 8);
                            k = 1;
                            v83 = __longlong_as_double(v64);
                            v84 = v83;
                            while (1)
                            {
                                v85 = (int)v84;
                                if (v85)
                                {
                                    v81 = v67;
                                    v84 -= (double)v85;
                                }
                                v74 += 1;
                                v79 = (char)v85 + 48;
                                *(v74 - 1) = v79;
                                if (k == v71)
                                    break;
                                v84 *= 10.0;
                                v81 = v67;
                                k += 1;
                            }
                            if (!v81)
                                v84 = v83;
                            if (v84 > v82 + 0.5)
                            {
                                v80 = v13;
                                while (1)
                                {
LABEL_1400054e8:
                                    v103 = v74 - 1;
                                    if (v79 == 57)
                                    {
                                        if (v103 != v80)
                                        {
                                            v79 = *(v103 - 1);
                                            v74 = v103;
                                        }
                                        else
                                        {
                                            v13 = v74;
                                            iter2 += 1;
                                            v104 = 49;
                                            break;
                                        }
                                    }
                                    else
                                    {
                                        v13 = v74;
                                        v104 = v79 + 1;
                                        break;
                                    }
                                }
                                *v103 = v104;
                                v21 = iter2 + 1;
                                *(unsigned int *)&v19 = 32;
                            }
                            else if (0.5 - v82 > v84)
                            {
                                v80 = v13;
                                *(unsigned int *)&v19 = (v84 != 0.0) * 16;
                                do
                                {
LABEL_140006320:
                                    v102 = v74;
                                    v74 -= 1;
                                } while (*(v102 - 1) == 48);
                                v13 = v102;
                                v21 = iter2 + 1;
                            }
                            else if ((int)(unsigned int)v14 >= 0 && a0->field_14 >= 0)
                            {
                                v20 = 0;
                                v86 = 1.0;
LABEL_140005e1c:
                                v96 = v0;
                                v97 = v13;
                                k = 1;
                                v74 = v97 + 1;
                                v98 = (int)(v96 / v86);
                                *v97 = (char)v98 + 48;
                                v21 = v10 + 1;
                                if (v96 - (double)v98 * v86 != 0.0)
                                {
                                    while (k != v16)
                                    {
                                        v100 = v99 * 10.0;
                                        v74 += 1;
                                        k += 1;
                                        v98 = (int)(v100 / v86);
                                        *(v74 - 1) = (char)v98 + 48;
                                        if (v100 - (double)v98 * v86 == 0.0)
                                            goto LABEL_140005ffd;
                                    }
                                    if (v20)
                                    {
                                        if (v20 != 1)
                                        {
                                            v80 = v13;
                                            *(unsigned int *)&v19 = 16;
                                            v13 = v74;
                                            goto LABEL_1400056c6;
                                        }
                                        else
                                        {
                                            v79 = *(v74 - 1);
                                            v80 = v13;
                                            iter2 = v10;
                                            goto LABEL_1400054e8;
                                        }
                                    }
                                    v101 = v99 + v99;
                                    v79 = *(v74 - 1);
                                    if (v101 <= v86)
                                    {
                                        v80 = v13;
                                        iter2 = v10;
                                        if (v101 == v86 && v98 & 1)
                                            goto LABEL_1400054e8;
                                        *(unsigned int *)&v19 = 16;
                                        goto LABEL_140006320;
                                    }
                                    else
                                    {
                                        v80 = v13;
                                        iter2 = v10;
                                        goto LABEL_1400054e8;
                                    }
                                }
                                else
                                {
LABEL_140005ffd:
                                    v80 = v13;
                                    v13 = v74;
                                }
                            }
                            else
                            {
                                v20 = 0;
                                v87 = v8;
                                v88 = 0;
                                v89 = v12;
LABEL_1400057ee:
                                if ((int)v89 > 0)
                                {
                                    v121 = node;
                                    if ((int)v121 > 0)
                                    {
                                        v122 = ((int)v89 <= (int)v121 ? v89 & 0xffffffff : v121);
                                        v12 -= (unsigned int)v122;
                                        k = v122;
                                        v89 -= v122;
                                        node = v121 - v122;
                                    }
                                }
                                if (v8)
                                {
                                    v8 = v8;
                                    if (v7 && !(v8 = v8, !v87))
                                    {
                                        v4 = v63;
                                        v5 = v87;
                                        v88 = sub_140006c00(v88, v87);
                                        v14 = sub_140006a90(v88, v34);
                                        sub_1400068a0(v34);
                                        v8 -= v5;
                                        v34 = v14;
                                        v63 = v4;
                                        if (v8 == v5)
                                            goto LABEL_140005842;
                                    }
                                    *(unsigned int *)&v14 = v63;
                                    v63 = (unsigned int)v14;
                                    v34 = sub_140006c00(v34, v8);
                                }
LABEL_140005842:
                                *(unsigned int *)&v14 = v63;
                                v123 = sub_1400069d0(1);
                                v124 = v14;
                                if (!v124)
                                {
                                    if ((int)v23 <= 1 && (unsigned int)v42 == 1 && (int)v22 > a0->field_4 + 1)
                                    {
                                        v12 += 1;
                                        v124 = 1;
                                        node += 1;
                                    }
                                    v125 = 31;
                                }
                                else
                                {
                                    v123 = sub_140006c00(v123, v124);
                                    if ((int)v23 > 1 || (unsigned int)v42 != 1 || a0->field_4 + 1 >= (int)v22)
                                    {
                                        v124 = 0;
                                    }
                                    else
                                    {
                                        v12 += 1;
                                        v124 = 1;
                                        node += 1;
                                    }
                                    v126 = v123->field_14 - 1;
                                    v125 = (unsigned int)(ExpCmpNE(*(int *)&v123[1].padding_0[4 * v126], 0) ? 63 - Clz(*(int *)&v123[1].padding_0[4 * v126]) : a0 & 0xffffffff) ^ 31;
                                }
                                v127 = v125 - node - 4 & 31;
                                v128 = v12 + (unsigned int)v127;
                                k = v127;
                                v129 = v127;
                                if (v128 > 0)
                                {
                                    v14 = v123;
                                    *(unsigned int *)&v22 = v124;
                                    v129 = k;
                                    v123 = v14;
                                    v124 = v22;
                                    v34 = sub_140006d90(v34, v128);
                                }
                                v130 = node + v129;
                                if (v130 > 0)
                                {
                                    *(unsigned int *)&v22 = v124;
                                    v124 = v22;
                                    v123 = sub_140006d90(v123, v130);
                                }
                                v131 = 2 < (int)v23;
                                v93 = v123;
                                if (!v6 || !(node = v124, v22 = v123, v93 = v22, v124 = node, sub_140006ec0(v34, v123) < 0))
                                {
                                    if (v16 <= 0 && v131)
                                        goto LABEL_1400058f4;
                                    v21 = v10 + 1;
                                    if (v7)
                                        goto LABEL_1400059a4;
                                    goto LABEL_140005c00;
                                }
                                v16 = v93;
                                *(unsigned int *)&v22 = v124;
                                node = v10 - 1;
                                v93 = v16;
                                v34 = sub_140006910(v34, 10, 0);
                                v132 = v131 & v1 <= 0;
                                if (!v7)
                                {
                                    if (v132)
                                        goto LABEL_1400062d4;
                                    v21 = v10;
                                    v16 = v1;
LABEL_140005c00:
                                    iter = v13;
                                    v134 = 1;
                                    v135 = v93;
                                    while (1)
                                    {
                                        k = v134;
                                        iter += 1;
                                        v136 = sub_140004d70(v34, v135) + 48;
                                        *(iter - 1) = v136;
                                        if (k >= v16)
                                            break;
                                        v34 = sub_140006910(v34, 10, 0);
                                        v134 = k + 1;
                                    }
                                    v137 = v135;
                                    v138 = 0;
                                    v139 = v88;
                                    goto LABEL_140005c56;
                                }
                                v93 = v16;
                                v88 = sub_140006910(v88, 10, 0);
                                if (v132)
                                {
LABEL_1400062d4:
                                    v10 = node;
                                    v16 = v1;
LABEL_1400058f4:
                                    if (v16 || (v23 = sub_140006910(v93, 5, 0), v93 = v23, sub_140006ec0(v34, v23) <= 0))
                                        goto LABEL_140005960;
                                    v80 = v13;
                                    v21 = v10 + 2;
LABEL_1400056a2:
                                    v13 += 1;
                                    *v80 = 49;
                                    *(unsigned int *)&v19 = 32;
                                    goto LABEL_1400056b1;
                                }
                                else
                                {
                                    v124 = v22;
                                    v21 = v10;
                                    v16 = v1;
LABEL_1400059a4:
                                    v140 = v127 + v89;
                                    if ((int)v140 > 0)
                                    {
                                        node = v93;
                                        v22 = v124;
                                        v93 = node;
                                        v124 = v22;
                                        v88 = sub_140006d90(v88, v140);
                                    }
                                    v139 = v88;
                                    if (v124)
                                    {
                                        v22 = v93;
                                        v141 = sub_1400067a0(v88->field_8);
                                        memcpy(v141 + 16, &v88->field_10, v88->field_14 * 4 + 8);
                                        v93 = v22;
                                        v139 = sub_140006d90(v141, 1);
                                    }
                                    v10 = v28;
                                    v142 = 1;
                                    v22 = v93;
                                    node = v27;
                                    v143 = v13;
                                }
                                while (1)
                                {
                                    k = v142;
                                    v144 = sub_140004d70(v34, v22);
                                    v145 = v144 + 48;
                                    v146 = sub_140006ec0(v34, v88);
                                    v147 = sub_140006f10(v22, v139);
                                    if (v147->field_10)
                                    {
                                        sub_1400068a0(v147);
                                        v148 = 1;
                                        goto LABEL_1400059fd;
                                    }
                                    v11 = v147;
                                    v14 = sub_140006ec0(v34, v11);
                                    sub_1400068a0(v11);
                                    v149 = v14;
                                    v150 = v23;
                                    v148 = v149 | v150;
                                    if (!v149 && !v150)
                                    {
                                        v14 = *(int *)node;
                                        if (*(int *)node & 1 || v20)
                                            goto LABEL_1400059fd;
                                        v153 = v143;
                                        v137 = v22;
                                        v28 = v10;
                                        v154 = v145;
                                        if (v145 != 57)
                                        {
                                            if ((int)v146 > 0)
                                            {
                                                *(unsigned int *)&v19 = 32;
                                                v154 = (char)v144 + 49;
                                            }
                                            else
                                            {
                                                *(unsigned int *)&v19 = 16;
                                                if (v34->field_14 <= 1)
                                                    *(unsigned int *)&v19 = (v34->field_18 != 0) * 16;
                                            }
                                            *v153 = v154;
                                            v138 = v88;
                                            v151 = v153 + 1;
                                            goto LABEL_140005b40;
                                        }
                                        else
                                        {
                                            v151 = v153 + 1;
LABEL_140006495:
                                            v138 = v88;
                                            goto LABEL_14000649b;
                                        }
                                    }
                                    v148 = v14;
LABEL_1400059fd:
                                    if ((int)v146 < 0 || !v146 && !(unsigned int)v23 && !(*(char *)node & 1))
                                    {
                                        v153 = v143;
                                        v137 = v22;
                                        v155 = v145;
                                        v28 = v10;
                                        if (!v20)
                                        {
                                            if ((int)v148 > 0)
                                                goto LABEL_14000624d;
                                            goto LABEL_14000629e;
                                        }
                                        if (v34->field_14 > 1 || v34->field_18)
                                        {
                                            if (v20 == 2)
                                                goto LABEL_1400062a8;
                                            v22 = v28;
                                            v156 = v155;
                                            v157 = v153;
                                            v23 = v137;
                                            while (1)
                                            {
                                                v151 = v157 + 1;
                                                if (sub_140006ec0(v23, v139) <= 0)
                                                    break;
                                                *(v151 - 1) = v156;
                                                v157 = v151;
                                                v158 = sub_140006910(v139, 10, 0);
                                                if (v88 == v139)
                                                    v88 = v158;
                                                v139 = v158;
                                                v34 = sub_140006910(v34, 10, 0);
                                                v156 = sub_140004d70(v34, v23) + 48;
                                            }
                                            v153 = v157;
                                            v137 = v23;
                                            v28 = v22;
                                            if (v156 != 57)
                                            {
                                                v19 = 0x20;
                                                v138 = v88;
                                                v155 = v156 + 1;
                                                goto LABEL_140006135;
                                            }
                                            goto LABEL_140006495;
                                        }
                                        else if ((int)v148 > 0)
                                        {
LABEL_14000624d:
                                            v23 = v137;
                                            v19 = v153;
                                            v22 = v155;
                                            v34 = sub_140006d90(v34, 1);
                                            v137 = v23;
                                            v155 = v22;
                                            v153 = v19;
                                            if (sub_140006ec0(v34, v23) <= 0 && (sub_140006ec0(v34, v23) || !((char)v155 & 1)))
                                            {
                                                v20 = 32;
LABEL_14000629e:
                                                if (v34->field_14 > 1)
                                                {
LABEL_1400062a8:
                                                    v138 = v88;
                                                    *(unsigned int *)&v19 = 16;
                                                    v151 = v153 + 1;
                                                    goto LABEL_140006135;
                                                }
                                                else
                                                {
                                                    if (v34->field_18)
                                                    {
                                                        *(unsigned int *)&v19 = 16;
                                                        v151 = v153 + 1;
                                                        v138 = v88;
                                                        goto LABEL_140006135;
                                                    }
                                                    else
                                                    {
                                                        v151 = v153 + 1;
                                                        *(int *)&v19 = v20;
                                                        v138 = v88;
                                                        goto LABEL_140006135;
                                                    }
                                                }
                                            }
                                            else if (v155 != 57)
                                            {
                                                v20 = 32;
                                                v155 = v144 + 49;
                                                goto LABEL_14000629e;
                                            }
                                            else
                                            {
                                                v138 = v88;
                                                v151 = v153 + 1;
LABEL_14000649b:
                                                *v153 = 57;
                                                v160 = v13;
                                                iter = v151;
                                                do
                                                {
LABEL_140005f09:
                                                    v151 = iter;
                                                    iter -= 1;
                                                    if (*(v151 - 1) != 57)
                                                    {
                                                        *(unsigned int *)&v19 = 32;
                                                        *iter = *(v151 - 1) + 1;
                                                        goto LABEL_140005b40;
                                                    }
                                                } while (iter != v160);
                                                v21 += 1;
                                                v19 = 0x20;
                                                *v13 = 49;
                                                goto LABEL_140005b40;
                                            }
                                        }
                                        else
                                        {
                                            v138 = v88;
                                            v151 = v153 + 1;
LABEL_140006135:
                                            *v153 = v155;
                                            goto LABEL_140005b40;
                                        }
                                    }
                                    v151 = v143 + 1;
                                    iter = v151;
                                    if ((int)v148 <= 0 || v20 == 2)
                                    {
                                        *(v151 - 1) = v145;
                                        if (k != v16)
                                        {
                                            v152 = v88;
                                            v34 = sub_140006910(v34, 10, 0);
                                            if (v88 != v139)
                                            {
                                                v88 = sub_140006910(v152, 10, 0);
                                                v139 = sub_140006910(v139, 10, 0);
                                            }
                                            else
                                            {
                                                v88 = sub_140006910(v152, 10, 0);
                                                v139 = v88;
                                            }
                                            v143 = v151;
                                            v142 = k + 1;
                                        }
                                        else
                                        {
                                            v136 = v145;
                                            v137 = v22;
                                            v138 = v88;
                                            v28 = v10;
LABEL_140005c56:
                                            if (!v20)
                                            {
                                                v23 = v137;
                                                v22 = v136;
                                                v34 = sub_140006d90(v34, 1);
                                                v137 = v23;
                                                if (sub_140006ec0(v34, v23) <= 0 && (sub_140006ec0(v34, v23) || !(v22 & 1)))
                                                    goto LABEL_14000604a;
LABEL_140005ef6:
                                                v160 = v13;
                                                goto LABEL_140005f09;
                                            }
                                            else if (v20 != 2)
                                            {
                                                if (v34->field_14 <= 1 && !(v161 = v34->field_18, v161))
                                                    goto LABEL_140005c81;
                                                goto LABEL_140005ef6;
                                            }
                                            else
                                            {
LABEL_14000604a:
                                                v18 = 16;
                                                if (v34->field_14 > 1)
                                                {
                                                    do
                                                    {
LABEL_140005c90:
                                                        v151 = iter;
                                                        iter -= 1;
                                                        v19 = (char *)v18;
                                                    } while (*iter == 48);
                                                }
                                                else
                                                {
                                                    v161 = v34->field_18;
LABEL_140005c81:
                                                    v18 = (v161 != 0) * 16;
                                                    goto LABEL_140005c90;
                                                }
                                            }
LABEL_140005b40:
                                            v88 = v139;
                                            sub_1400068a0(v137);
                                            if (v88)
                                            {
                                                if (v138 && v138 != v88)
                                                    sub_1400068a0(v138);
                                                v80 = v13;
                                                v13 = v151;
LABEL_1400056be:
                                                sub_1400068a0(v88);
                                            }
                                            else
                                            {
                                                v80 = v13;
                                                v13 = v151;
                                                break;
                                            }
                                        }
                                    }
                                    else
                                    {
                                        v153 = v143;
                                        v137 = v22;
                                        v28 = v10;
                                        if (v145 == 57)
                                            goto LABEL_140006495;
                                        v138 = v88;
                                        *(unsigned int *)&v19 = 32;
                                        *v153 = (char)v145 + 1;
                                        goto LABEL_140005b40;
                                    }
                                }
                            }
                        }
                    }
LABEL_1400056c6:
                    sub_1400068a0(v34);
                    *v13 = 0;
                    *a6 = v21;
                    v163 = a7;
                    if (v163)
                        *v163 = v13;
                    *v28 = *v28 | (unsigned int)v19;
                    return v80;
                }
                sub_1400068a0(v34);
            }
            *a6 = 1;
            return sub_140004cc0("0", a7, 1);
        }
        if (v29 != 4)
            return 0;
        v164 = a7;
        v165 = 3;
        v166 = "NaN";
        *a6 = -0x8000;
    }
    else
    {
        v164 = a7;
        v165 = 8;
        v166 = "Infinity";
        *a6 = -0x8000;
    }
    return sub_140004cc0(v166, v164, v165);
}



void sub_140006510(unsigned int *a0, unsigned int a1)
{
    unsigned long v1;  // rbx
    int v2;  // r12d
    unsigned int *v11;  // r8
    unsigned int *iter;  // rax
    unsigned int *node;  // rdi
    unsigned int v14;  // eax
    unsigned int *v3;  // r13
    unsigned long v4;  // r12
    unsigned int *v5;  // r11
    unsigned int *iter1;  // rsi
    char v7;  // dl
    unsigned int *i;  // r8
    unsigned int v9;  // r9d
    unsigned int *iter2;  // rsi

    v1 = a0[5];
    v2 = (int)(a1) >> 5;
    if ((int)v1 <= v2)
    {
        a0[5] = 0;
        a0[6] = 0;
        return;
    }
    v3 = a0 + 6;
    v4 = v2;
    v5 = &v3[v1];
    iter1 = &v3[v4];
    v7 = (char)a1 & 31;
    if (a1 & 31)
    {
        i = iter1 + 1;
        v9 = *iter1 >> (v7 & 31);
        if (i < v5)
        {
            iter2 = v3;
            do
            {
                iter2 += 1;
                v11 = i + 1;
                *(unsigned int *)((char *)iter2 - 4) = *i << ((char)(32 - v7) & 31) | v9;
                v9 = (unsigned int)(*(int *)((char *)v11 - 4)) >> (v7 & 31);
                i = v11;
            } while (i < v5);
            iter = (char *)&v3[v1 + -1 * v4] - 4;
            *iter = v9;
            if (v9)
                goto LABEL_1400065bb;
        }
        else
        {
            a0[6] = v9;
            if (!v9)
            {
                a0[5] = 0;
                a0[6] = 0;
                return;
            }
            iter = v3;
LABEL_1400065bb:
            iter += 1;
        }
    }
    else
    {
        node = v3;
        if (iter1 >= v5)
        {
            a0[5] = 0;
            a0[6] = 0;
            return;
        }
        do
        {
            *node = *iter1;
            node += 1;
            iter1 += 1;
        } while (iter1 < v5);
        iter = &v3[v1 + -1 * v4];
    }
    v14 = (long long)(iter - v3) >> 2;
    a0[5] = v14;
    if (v14)
        return;
    a0[6] = 0;
    return;
}


typedef struct st_140006620_0 {
    char padding_0[20];
    int field_14;
    unsigned int field_18;
} st_140006620_0;


unsigned int sub_140006620(st_140006620_0 *a0)
{
    unsigned int *v1;  // rax
    unsigned int *v2;  // rcx
    unsigned int v3;  // edx
    unsigned int v4;  // edx

    v1 = &a0->field_18;
    v2 = &v1[a0->field_14];
    v3 = 0;
    if (v1 >= v2)
        return 0;
    while (1)
    {
        v4 = v3;
        if (*v1)
            break;
        v1 += 1;
        v3 = v4 + 32;
        if (v1 >= v2)
            return v4 + 32;
    }
    if (v1 >= v2)
        return v4;
    return v4 + (unsigned int)(!*v1 ? 32 : CtzNat(*v1) & 0xffffffff);
}


typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern unsigned int g_14000caf0;
extern struct_g_14000cb00 g_14000cb00;
extern struct_g_14000cb28 g_14000cb28;

void sub_140006660(unsigned int a0)
{
    unsigned int v1;  // eax
    unsigned int v2;  // eax

    v1 = g_14000caf0;
    if (v1 != 2)
    {
        if (v1)
        {
            if (v1 != 1)
                return;
            goto LABEL_140006687;
        }
        InterlockedExchange(&g_14000caf0, 1);
        if (!g_14000caf0)
        {
            InitializeCriticalSection(&g_14000cb00.DebugInfo);
            InitializeCriticalSection(&g_14000cb28.DebugInfo);
            sub_140001440(sub_140006750);
LABEL_1400066ec:
            g_14000caf0 = 2;
        }
        else
        {
            if (g_14000caf0 == 2)
                goto LABEL_1400066ec;
            v2 = g_14000caf0;
            if (g_14000caf0 != 1)
                goto LABEL_1400066a2;
LABEL_140006687:
            do
            {
                Sleep(1);
                v2 = g_14000caf0;
            } while (g_14000caf0 == 1);
LABEL_1400066a2:
            if (v2 != 2)
                return;
        }
    }
    EnterCriticalSection((-a0 & 40) + (char *)&g_14000cb00.DebugInfo);
    return;
}


typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern unsigned int g_14000caf0;
extern struct_g_14000cb00 g_14000cb00;
extern struct_g_14000cb28 g_14000cb28;

unsigned int sub_140006750(void)
{
    InterlockedExchange(&g_14000caf0, 3);
    if (g_14000caf0 == 2)
    {
        DeleteCriticalSection(&g_14000cb00.DebugInfo);
        return (unsigned long long)DeleteCriticalSection(&g_14000cb28.DebugInfo);
    }
    return g_14000caf0;
}


typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern char *g_140008080;
extern char *g_14000caa0[];
extern unsigned int g_14000caf0;
extern struct_g_14000cb00 g_14000cb00;

char * sub_1400067a0(unsigned int a0)
{
    unsigned long idx;  // rcx
    char *ptr;  // rax
    unsigned long v4;  // 4116
    int v5;  // esi
    unsigned long long v6;  // rcx
    unsigned long v7;  // 4118
    char *v0;  // [bp-0x20]

    sub_140006660(0);
    if ((int)a0 <= 9)
    {
        idx = a0;
        ptr = g_14000caa0[idx];
        if (ptr)
        {
            v4 = g_14000caf0;
            g_14000caa0[idx] = *(long long *)ptr;
            if ((unsigned int)v4 == 2)
                goto LABEL_1400067dd;
        }
        else
        {
            v5 = 1 << ((char)a0 & 31);
            ptr = g_140008080;
            v6 = (v5 - 1) * 4 + 39 >> 3;
            if ((ptr - 5368758688 >> 3) + v6 > 288)
                goto LABEL_140006814;
            g_140008080 = &ptr[8 * v6];
LABEL_140006822:
            v7 = g_14000caf0;
            *(unsigned int *)&ptr[8] = a0;
            *(int *)&ptr[12] = v5;
            if ((unsigned int)v7 == 2)
            {
LABEL_1400067dd:
                v0 = ptr;
                LeaveCriticalSection(&g_14000cb00.DebugInfo);
                ptr = v0;
            }
        }
        *(unsigned long long *)&ptr[16] = 0;
        return ptr;
    }
    v5 = 1 << ((char)a0 & 31);
    v6 = (v5 - 1) * 4 + 39 >> 3 & 0xffffffff;
LABEL_140006814:
    ptr = malloc(v6 * 8);
    if (!ptr)
        return ptr;
    goto LABEL_140006822;
}


typedef struct st_1400068a0_0 {
    unsigned long long field_0;
    int field_8;
} st_1400068a0_0;

typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern unsigned long long g_14000caa0[];
extern unsigned int g_14000caf0;
extern struct_g_14000cb00 g_14000cb00;

void sub_1400068a0(st_1400068a0_0 *ptr)
{
    unsigned long idx;  // rdx
    unsigned long v2;  // 4129
    unsigned long long v3;  // rcx

    if (!ptr)
    {
        return;
    }
    else if (ptr->field_8 > 9)
    {
        free(ptr);
        return;
    }
    else
    {
        sub_140006660(0);
        idx = ptr->field_8;
        v2 = g_14000caf0;
        v3 = g_14000caa0[idx];
        g_14000caa0[idx] = ptr;
        ptr->field_0 = v3;
        if ((unsigned int)v2 != 2)
            return;
        LeaveCriticalSection(&g_14000cb00.DebugInfo);
        return;
    }
}


typedef struct st_140006910_0 {
    char padding_0[8];
    unsigned int field_8;
    int field_c;
    char field_10;
    char padding_11[3];
    int field_14;
} st_140006910_0;

typedef struct ustruct_12 {
    unsigned long long field_0;
    int field_8;
    int field_c;
    char field_10;
    char padding_11[3];
    int field_14;
} ustruct_12;


st_140006910_0 * sub_140006910(ustruct_12 *a0, int a1, int a2)
{
    int i;  // edi
    unsigned long long v2;  // rsi
    unsigned long long v3;  // rcx
    unsigned long long v4;  // rax
    st_140006910_0 *v5;  // r12
    st_140006910_0 *v6;  // r12

    i = a0->field_14;
    v2 = a2;
    v3 = 0;
    do
    {
        v4 = a1 * *(int *)((char *)a0 + 4 * v3 + 24) + v2;
        *(unsigned int *)((char *)a0 + 4 * v3 + 24) = v4;
        v3 += 1;
        v2 = v4 >> 32;
    } while (i > (int)v3);
    if (!v2)
    {
        return a0;
    }
    else if (a0->field_c > i)
    {
        *(unsigned int *)((char *)a0 + 4 * i + 24) = v2;
        a0->field_14 = i + 1;
        return a0;
    }
    else
    {
        v5 = sub_1400067a0(a0->field_8 + 1);
        if (v5)
        {
            memcpy(&v5->field_10, &a0->field_10, a0->field_14 * 4 + 8);
            sub_1400068a0(a0);
            v6 = v5;
            *(unsigned int *)&v6[1].padding_0[4 * i] = v2;
            v6->field_14 = i + 1;
            return v6;
        }
        return v5;
    }
}


typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern char *g_140008080;
extern char *g_14000caa8;
extern unsigned int g_14000caf0;
extern struct_g_14000cb00 g_14000cb00;

char * sub_1400069d0(unsigned int a0)
{
    char *ptr;  // rax
    unsigned long v3;  // 4112
    unsigned long v4;  // 4114
    char *v0;  // [bp-0x20]

    sub_140006660(0);
    ptr = g_14000caa8;
    if (ptr)
    {
        v3 = g_14000caf0;
        g_14000caa8 = *(long long *)ptr;
        if ((unsigned int)v3 == 2)
            goto LABEL_140006a68;
    }
    else
    {
        ptr = g_140008080;
        if ((ptr - 5368758688 >> 3) + 5 > 288)
        {
            ptr = malloc(40);
            if (!ptr)
                return ptr;
        }
        else
        {
            g_140008080 = ptr + 40;
        }
        v4 = g_14000caf0;
        *(unsigned long long *)&ptr[8] = 8589934593;
        if ((unsigned int)v4 == 2)
        {
LABEL_140006a68:
            v0 = ptr;
            LeaveCriticalSection(&g_14000cb00.DebugInfo);
            ptr = v0;
        }
    }
    *(unsigned int *)&ptr[24] = a0;
    *(unsigned long long *)&ptr[16] = 0x100000000;
    return ptr;
}


typedef struct st_140006a90_0 {
    char padding_0[8];
    unsigned int field_8;
    int field_c;
    char padding_10[4];
    int field_14;
    unsigned int field_18;
    char field_19;
} st_140006a90_0;


int * sub_140006a90(st_140006a90_0 *a0, st_140006a90_0 *a1)
{
    unsigned long v1;  // r14
    unsigned long v2;  // r13
    st_140006a90_0 *v11;  // r9
    unsigned int *v12;  // rsi
    unsigned int *v13;  // r9
    unsigned int *v14;  // r11
    unsigned int *v15;  // r14
    unsigned int *v16;  // r13
    unsigned long long v17;  // rax
    unsigned long v18;  // r10
    unsigned long long v19;  // r8
    st_140006a90_0 *v3;  // r15
    unsigned int *v20;  // rcx
    unsigned int *i;  // rdx
    unsigned int *v22;  // rdx
    unsigned int *v23;  // rcx
    unsigned long long v24;  // rax
    int v25;  // ebx
    unsigned long v26;  // rsi
    st_140006a90_0 *v4;  // r9
    st_140006a90_0 *v6;  // r15
    unsigned int v7;  // ecx
    int v8;  // ebx
    int *v9;  // rdi
    unsigned int *iter;  // r12
    unsigned long long v0;  // [bp-0x50]

    v1 = a0->field_14;
    v2 = a1->field_14;
    v3 = a1;
    v4 = a0;
    if ((int)v1 >= (int)v2)
    {
        v1 = (int)v2;
        v3 = a0;
        v2 = (int)v1;
        v4 = a1;
    }
    v6 = v3;
    v7 = v6->field_8;
    v8 = (unsigned int)v2 + (unsigned int)v1;
    if (v6->field_c < v8)
        v7 = v6->field_8 + 1;
    v11 = v4;
    v9 = sub_1400067a0(v7);
    if (!v9)
        return v9;
    iter = v9 + 6;
    v12 = &iter[v8];
    if (iter < v12)
        memset(iter, 0, (v12 - v9 - 25 >> 2) * 4 + 4);
    v13 = &v11->field_18;
    v14 = &v6->field_18;
    v15 = &v13[v1];
    v16 = &v14[v2];
    if (v13 < v15)
    {
        v17 = 4;
        if ((char *)&v6->field_18 + 1 <= v16)
            v17 = (v16 - v6 - 25 >> 2) * 4 + 4;
        v0 = v17;
        while (1)
        {
            v18 = *v13;
            v13 += 1;
            if (!(unsigned int)v18)
            {
                iter += 1;
                if (v13 >= v15)
                    break;
            }
            else
            {
                v19 = 0;
                v20 = iter;
                i = v14;
                do
                {
                    v22 = i + 1;
                    v23 = v20 + 1;
                    v24 = v18 * *i + *v20 + v19;
                    *(unsigned int *)((char *)v23 - 4) = v24;
                    v19 = v24 >> 32;
                    v20 = v23;
                    i = v22;
                } while (i < v16);
                iter += 1;
                *(unsigned int *)((char *)iter + v0 - 4) = v19;
                if (v13 >= v15)
                    break;
            }
        }
    }
    v8 = v8;
    if (v8 > 0)
    {
        do
        {
            v25 = v8;
            v26 = (char *)v12 - 4;
            if (*(int *)((char *)v12 - 4))
                break;
            v8 = v25 - 1;
            v12 = v26;
        } while (v25 != 1);
    }
    v9[5] = v8;
    return v9;
}


typedef struct ustruct_14 {
    unsigned long long field_0;
    unsigned int field_8;
    int field_c;
    char padding_10[4];
    int field_14;
    unsigned int field_18;
    char field_1c;
} ustruct_14;

typedef struct ustruct_15 {
    unsigned long long field_0;
    unsigned int field_8;
    int field_c;
    char field_10;
    char padding_11[3];
    int field_14;
    unsigned int field_18;
    char field_1c;
} ustruct_15;

typedef struct st_140006c00_0 {
    struct st_140006c00_0 *field_0;
    char padding_8[12];
    unsigned long long field_14;
} st_140006c00_0;

typedef struct ustruct_16 {
    void* field_0;
    unsigned int field_8;
    int field_c;
    char padding_10[4];
    int field_14;
    unsigned long long field_18;
} ustruct_16;

typedef struct LIST_ENTRY {
    struct LIST_ENTRY *Flink;
    struct LIST_ENTRY *Blink;
} LIST_ENTRY;

typedef struct CRITICAL_SECTION_DEBUG {
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    struct CRITICAL_SECTION *CriticalSection;
    LIST_ENTRY ProcessLocksList;
    unsigned int EntryCount;
    unsigned int ContentionCount;
    unsigned int Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short Identifier;
} CRITICAL_SECTION_DEBUG;

typedef struct CRITICAL_SECTION {
    struct CRITICAL_SECTION_DEBUG *DebugInfo;
    int LockCount;
    int RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    UIntPtr SpinCount;
} CRITICAL_SECTION;

extern int g_140009680[];
extern ustruct_16 *g_14000c180;
extern unsigned int g_14000caf0;
extern struct_g_14000cb28 g_14000cb28;

void* sub_140006c00(ustruct_15 *a0, int a1)
{
    int v1;  // ebx
    ustruct_16 *v2;  // rdi
    ustruct_14 *v3;  // r12
    int v4;  // ebx
    void* v5;  // rax
    st_140006c00_0 *v6;  // rsi
    st_140006c00_0 *v7;  // rax

    if (!(a1 & 3) || (a0 = sub_140006910(a0, *(int *)((char *)&g_140009680[a1 & 3] - 4), 0), a0))
    {
        v1 = a1 >> 2;
        if (!(a1 >> 2))
            return a0;
        v2 = g_14000c180;
        if (v2)
        {
LABEL_140006c37:
            v3 = a0;
            while (1)
            {
                if (!(v1 & 1))
                {
                    v4 = v1 >> 1;
                    if (!(v1 >> 1))
                        return v3;
                }
                else
                {
                    v5 = sub_140006a90(v3, v2);
                    if (!v5)
                        break;
                    sub_1400068a0(v3);
                    v4 = v1 >> 1;
                    v3 = v5;
                    if (!(v1 >> 1))
                        return v5;
                }
                v6 = v2->field_0;
                if (!v6)
                {
                    sub_140006660(1);
                    v6 = v2->field_0;
                    if (!v6)
                    {
                        v7 = sub_140006a90(v2, v2);
                        v2->field_0 = v7;
                        v6 = v7;
                        if (!v6)
                            break;
                        v6->field_0 = 0;
                    }
                    if (g_14000caf0 == 2)
                        LeaveCriticalSection(&g_14000cb28.DebugInfo);
                }
                v2 = v6;
                v1 = v4;
            }
            goto LABEL_140006d08;
        }
        sub_140006660(1);
        v2 = g_14000c180;
        if (v2)
        {
LABEL_140006d26:
            if (g_14000caf0 == 2)
            {
                LeaveCriticalSection(&g_14000cb28.DebugInfo);
                goto LABEL_140006c37;
            }
        }
        else
        {
            v2 = sub_1400067a0(1);
            if (v2)
            {
                g_14000c180 = v2;
                *(unsigned long long *)&v2->field_14 = 2684354560001;
                v2->field_0 = 0;
                goto LABEL_140006d26;
            }
            else
            {
                g_14000c180 = 0;
            }
        }
    }
LABEL_140006d08:
    return 0;
}


typedef struct ustruct_14 {
    unsigned long long field_0;
    unsigned int field_8;
    int field_c;
    char padding_10[4];
    int field_14;
    unsigned int field_18;
    char field_1c;
} ustruct_14;

typedef struct st_140006d90_0 {
    char padding_0[20];
    int field_14;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned int field_20;
} st_140006d90_0;


st_140006d90_0 * sub_140006d90(ustruct_14 *a0, unsigned int a1)
{
    unsigned int v1;  // ecx
    unsigned long long v2;  // rsi
    unsigned int *v11;  // r8
    char v12;  // r14b
    unsigned int v13;  // edx
    unsigned int *iter;  // r9
    unsigned int *v15;  // rsi
    unsigned long long v16;  // rax
    unsigned int *v17;  // rdi
    unsigned int *v18;  // rsi
    unsigned int v3;  // eax
    unsigned int v4;  // ebx
    unsigned int i;  // r12d
    st_140006d90_0 *v6;  // rax
    unsigned int *v7;  // rdi
    unsigned int *v8;  // rdi
    unsigned long long n;  // rsi
    unsigned int *j;  // rsi

    v1 = a0->field_8;
    v2 = (int)(a1) >> 5;
    v3 = a0->field_c;
    v4 = a0->field_14 + (unsigned int)v2;
    i = v4 + 1;
    if ((int)i > a0->field_c)
    {
        do
        {
            v3 *= 2;
            v1 += 1;
        } while ((int)i > (int)v3);
    }
    v6 = sub_1400067a0(v1);
    if (!v6)
        return v6;
    v7 = &v6->field_18;
    v8 = v7;
    if ((int)v2 > 0)
    {
        n = v2 * 4;
        v8 = (char *)v7 + n;
        memset(v7, 0, n);
    }
    j = &a0->field_18;
    v11 = &j[a0->field_14];
    v12 = (char)a1 & 31;
    if (a1 & 31)
    {
        v13 = 0;
        iter = v8;
        do
        {
            iter += 1;
            v15 = j + 1;
            *(unsigned int *)((char *)iter - 4) = *j << (v12 & 31) | v13;
            v13 = (unsigned int)(*(int *)((char *)v15 - 4)) >> ((char)(32 - v12) & 31);
            j = v15;
        } while (j < v11);
        v16 = (v11 - a0 - 25 >> 2) * 4 + 4;
        if (v11 < (char *)&a0->field_18 + 1)
            v16 = 4;
        *(unsigned int *)((char *)v8 + v16) = v13;
        if (v13)
        {
            v6->field_14 = i;
            sub_1400068a0(a0);
            return v6;
        }
    }
    else
    {
        do
        {
            *v8 = *j;
            v17 = v8 + 1;
            v18 = j + 1;
            if (v18 >= v11)
                break;
            *v17 = *v18;
            v8 = v17 + 1;
            j = v18 + 1;
        } while (j < v11);
    }
    v6->field_14 = v4;
    sub_1400068a0(a0);
    return v6;
}


typedef struct st_140006ec0_0 {
    char padding_0[20];
    int field_14;
} st_140006ec0_0;


int sub_140006ec0(unsigned int *a0, st_140006ec0_0 *a1)
{
    unsigned long v1;  // rax
    unsigned int v2;  // r9d
    unsigned long long v3;  // r8
    unsigned int *v4;  // rcx
    unsigned int *v5;  // rax
    unsigned int *v6;  // rdx

    v1 = a1->field_14;
    v2 = a0[5] - v1;
    if (a0[5] != (unsigned int)v1)
        return v2;
    v3 = v1 * 4;
    v4 = a0 + 6;
    v5 = (char *)v4 + v3;
    v6 = &a1->padding_0[v3 + 24];
    while (1)
    {
        v5 = (char *)v5 - 4;
        v6 = (char *)v6 - 4;
        if (*v5 != *v6)
        {
            return -(*v5 < *v6) | 1;
        }
        else if (v4 >= v5)
        {
            return v2;
        }
    }
}


typedef struct st_140006f10_0 {
    unsigned int field_0;
    char padding_4[4];
    unsigned int field_8;
    char padding_c[8];
    int field_14;
    unsigned int field_18;
    char field_19;
} st_140006f10_0;


void* sub_140006f10(st_140006f10_0 *a0, st_140006f10_0 *a1)
{
    unsigned long v1;  // rax
    st_140006f10_0 *v2;  // rbx
    void* v11;  // rax
    unsigned long long v12;  // 4102
    st_140006f10_0 *v13;  // rsi
    void* v14;  // r9
    unsigned long v15;  // rax
    unsigned int *v16;  // r13
    unsigned long v17;  // r12
    unsigned long long v18;  // rcx
    unsigned long long v19;  // rdx
    unsigned int v20;  // r10d
    st_140006f10_0 *v3;  // rsi
    unsigned int *v21;  // r11
    unsigned long long i;  // r8
    unsigned long long v23;  // rax
    unsigned int v24;  // edi
    unsigned long long v25;  // r14
    unsigned long long v26;  // rax
    unsigned int *v27;  // r13
    unsigned int *v28;  // r8
    unsigned int *iter;  // rbx
    unsigned int *j;  // rcx
    unsigned long long v4;  // rdx
    unsigned int *v31;  // rcx
    unsigned long long v32;  // rax
    unsigned int *v33;  // rax
    unsigned long long v34;  // r14
    unsigned int *v35;  // rax
    unsigned int *v5;  // rcx
    unsigned int *v6;  // rax
    unsigned int *v7;  // rdx
    unsigned int v8;  // edi
    st_140006f10_0 *v9;  // rsi
    st_140006f10_0 *v10;  // rbx

    v1 = a1->field_14;
    v2 = a0;
    v3 = a1;
    if (a0->field_14 == (unsigned int)v1)
    {
        v4 = v1 * 4;
        v5 = &a0->field_18;
        v6 = (char *)v5 + v4;
        v7 = (char *)v3 + v4 + 24;
        while (1)
        {
            v6 = (char *)v6 - 4;
            v7 = (char *)v7 - 4;
            if (*v6 != *v7)
                break;
            if (v5 >= v6)
            {
                v11 = sub_1400067a0(0);
                if (v11)
                {
                    *(unsigned long long *)&v11[20] = 1;
                    return v11;
                }
                return v11;
            }
        }
        v8 = 1;
        v9 = v3;
        v10 = v2;
        if (*v6 >= *v7)
            goto LABEL_140006f6e;
    }
    else
    {
        v8 = 1;
        v12 = _ccall(8, 7, a0->field_14, v1 & 0xffffffff, 0);
        v9 = v3;
        v10 = v2;
        if (!(v12 & 1))
        {
LABEL_140006f6e:
            v8 = 0;
            v9 = v2;
            v10 = v3;
        }
    }
    v13 = v9;
    v14 = sub_1400067a0(v13->field_8);
    if (!v14)
        return v14;
    *(unsigned int *)&v14[16] = v8;
    v15 = v13->field_14;
    v16 = &v13->field_18;
    v17 = v14 + 24;
    v18 = 24;
    v19 = 0;
    v20 = v15;
    v21 = &v16[v15];
    i = &(&v10->field_0)[v10->field_14 + 6];
    do
    {
        v23 = *(int *)((char *)v13 + v18) - *(int *)((char *)v10 + v18) - v19;
        *(unsigned int *)((char *)v14 + v18) = v23;
        v18 += 4;
        v24 = v23;
        v19 = (unsigned int)(v23 >> 32) & 1;
    } while (v18 + (char *)v10 < i);
    v25 = i - (char *)v10 - 25 >> 2;
    v26 = v25 * 4 + 4;
    if ((char *)&v10->field_18 + 1 > i)
        v26 = 4;
    v27 = (char *)v16 + v26;
    v28 = v17 + v26;
    iter = v28;
    j = v27;
    if (j < v21)
    {
        do
        {
            v31 = j + 1;
            iter += 1;
            v32 = *j - v19;
            *(unsigned int *)((char *)iter - 4) = v32;
            v24 = v32;
            v19 = (unsigned int)(v32 >> 32) & 1;
            j = v31;
        } while (j < v21);
        v33 = (char *)v28 + ((char *)v21 - 1 - v27 & 0xfffffffffffffffc);
    }
    else
    {
        v34 = v25 * 4;
        if ((char *)&v10->field_18 + 1 > i)
            v34 = 0;
        v33 = v17 + v34;
    }
    if (!v24)
    {
        do
        {
            v35 = v33;
            v20 -= 1;
            v33 = (char *)v35 - 4;
        } while (!*(int *)((char *)v35 - 4));
    }
    *(unsigned int *)&v14[20] = v20;
    return v14;
}


typedef struct st_1400070e0_0 {
    char padding_0[20];
    int field_14;
} st_1400070e0_0;


double sub_1400070e0(st_1400070e0_0 *a0, unsigned int *a1)
{
    unsigned long v1;  // r11
    unsigned int *v2;  // r10
    char v11;  // cl
    unsigned int v3;  // r9d
    unsigned long v4;  // rsi
    unsigned int v5;  // edi
    unsigned int v6;  // ebx
    unsigned long v7;  // rdx
    unsigned long v8;  // rdx
    unsigned long long v9;  // rax
    unsigned int v10;  // r8d

    v1 = a0 + 1;
    v2 = v1 + a0->field_14 * 4;
    v3 = *(int *)((char *)v2 - 4);
    v4 = (char *)v2 - 4;
    v5 = (unsigned int)(ExpCmpNE(v3, 0) ? 63 - Clz(v3) : a0 & 0xffffffff) ^ 31;
    *a1 = 32 - v5;
    if ((int)v5 > 10)
    {
        v6 = v5 - 11;
        if (v1 < v4)
        {
            v7 = *(int *)((char *)v2 - 8);
            if (!v6)
                goto LABEL_140007177;
            v8 = (unsigned int)v7 << ((char)v6 & 31);
            v9 = (v3 << ((char)v6 & 31) | (unsigned int)v7 >> ((char)(32 - v6) & 31) | 0x3ff00000) * 0x100000000;
            if (v1 < (char *)v2 - 8)
                return __longlong_as_double((unsigned long long)(v3 << ((char)v6 & 31) | (unsigned int)v7 >> ((char)(32 - (unsigned long long)v6) & 31) | 0x3ff00000) * 0x100000000 | (unsigned long long)((unsigned int)v7 << ((char)v6 & 31) | (unsigned int)(*(int *)((char *)v2 - 12)) >> ((char)(32 - (unsigned long long)v6) & 31)));
        }
        else
        {
            v7 = 0;
            if (v5 != 11)
                return __longlong_as_double((unsigned long long)((unsigned int)((unsigned long long)v3 << ((char)v6 & 31)) | 0x3ff00000) * 0x100000000);
LABEL_140007177:
            v9 = (v3 | 0x3ff00000) * 0x100000000;
            v8 = v7;
        }
        return __longlong_as_double(v9 | v8);
    }
    else
    {
        v10 = 0;
        v11 = 11 - v5;
        if (v1 < v4)
            v10 = (unsigned int)(*(int *)((char *)v2 - 8)) >> (v11 & 31);
        return __longlong_as_double((unsigned long long)(v3 >> (v11 & 31) | 0x3ff00000) * 0x100000000 | (unsigned long long)((unsigned int)((unsigned long long)v3 << ((char)v5 + 21 & 31)) | v10));
    }
}


typedef struct st_1400071f0_1 {
    char padding_0[20];
    int field_14;
    unsigned int field_18;
    unsigned int field_1c;
} st_1400071f0_1;


st_1400071f0_1 * sub_1400071f0(double a0, unsigned int *a1, unsigned int *a2)
{
    st_1400071f0_1 *v1;  // rdx
    unsigned long v2;  // rax
    unsigned long v11;  // rcx
    unsigned int v12;  // ecx
    unsigned int v3;  // ecx
    unsigned int v4;  // ecx
    unsigned int v5;  // r9d
    unsigned int v6;  // r10d
    unsigned int v7;  // r8d
    unsigned int v8;  // eax
    int v9;  // eax
    unsigned int v10;  // ecx

    v1 = sub_1400067a0(1);
    if (!v1)
        return v1;
    v2 = __double_as_longlong(a0);
    v3 = v2 >> 32;
    v4 = v3 >> 20;
    v5 = v3 & 0xfffff;
    if (v4 & 0x7ff)
        v5 |= 0x100000;
    v6 = v4 & 0x7ff;
    if ((unsigned int)v2)
    {
        v7 = (!(v2 & 0xffffffff) ? 32 : (unsigned int)CtzNat(v2 & 0xffffffff));
        v8 = (unsigned int)v2 >> ((char)v7 & 31);
        if (v7)
        {
            v8 |= (unsigned int)(v5 << ((char)(32 - v7) & 31));
            v5 >>= (char)v7 & 31;
        }
        v1->field_18 = v8;
        v9 = 2 - (v5 < 1);
        v1->field_1c = v5;
        v1->field_14 = v9;
        if (v6)
        {
            *a1 = v6 + v7 - 1075;
            *a2 = 53 - v7;
            return v1;
        }
    }
    else
    {
        v9 = 1;
        v10 = (!v5 ? 32 : CtzNat(v5));
        v1->field_14 = 1;
        v7 = v10 + 32;
        v1->field_18 = v5 >> ((char)v10 & 31);
        if (v6)
        {
            *a1 = v6 + v7 - 1075;
            *a2 = 53 - v7;
            return v1;
        }
    }
    v11 = v9;
    v12 = (ExpCmpNE((&v1->field_14)[v11], 0) ? 63 - Clz((&v1->field_14)[v11]) : v11 & 0xffffffff);
    *a1 = v7 - 1074;
    *a2 = v9 * 32 - (v12 ^ 31);
    return v1;
}



char * sub_140007310(char *a0, char *a1)
{
    char *iter;  // rax
    char *node;  // rcx
    char v3;  // dl
    char i;  // dl

    iter = a0;
    node = a1 + 1;
    v3 = *a1;
    *iter = v3;
    if (v3)
    {
        do
        {
            i = *node;
            iter += 1;
            node += 1;
            *iter = i;
        } while (i);
    }
    return iter;
}



char * sub_140007340(char *a0, char *a1)
{
    char *v1;  // r8
    char *v2;  // rax

    v1 = 0;
    v2 = a0;
    if (a1)
    {
        do
        {
            if (!*v2)
                break;
            v2 += 1;
            v1 = v2 - a0;
        } while (v1 < a1);
    }
    return v1;
}



unsigned long long sub_140007370(unsigned short *a0, unsigned long long a1)
{
    unsigned long long v1;  // r8

    v1 = 0;
    if (!a1)
        return a1;
    while (a0[v1])
    {
        v1 += 1;
        if (a1 == v1)
            return a1;
    }
    return v1;
}


extern unsigned long long __imp__fmode;

long long sub_1400073a0(void)
{
    return __imp__fmode;
}


extern unsigned long long __imp__commode;

long long sub_1400073b0(void)
{
    return __imp__commode;
}


typedef struct st_1400073c0_0 {
    char padding_0[24];
    unsigned int field_18;
} st_1400073c0_0;


void sub_1400073c0(st_1400073c0_0 *a0)
{
    long long v1;  // rax

    if (a0 >= (unsigned long long)sub_1400074c0(0) && a0 <= (unsigned long long)sub_1400074c0(19))
    {
        v1 = sub_1400074c0(0);
        _lock((unsigned int)(&a0->padding_0[-1 * v1] >> 4) * 2863311531 + 16, v1);
        a0->field_18 = a0->field_18 | 0x8000;
        return;
    }
    EnterCriticalSection(&a0[1].padding_0[20]);
    return;
}


typedef struct st_140007430_0 {
    char padding_0[24];
    unsigned int field_18;
} st_140007430_0;


void sub_140007430(st_140007430_0 *a0)
{
    if (a0 >= (unsigned long long)sub_1400074c0(0) && a0 <= (unsigned long long)sub_1400074c0(19))
    {
        a0->field_18 = a0->field_18 & 0xffff7fff;
        _unlock((unsigned int)(&a0->padding_0[-1 * sub_1400074c0(0)] >> 4) * 2863311531 + 16);
        return;
    }
    LeaveCriticalSection(&a0[1].padding_0[20]);
    return;
}


extern unsigned long long g_14000cb60;

long long sub_1400074a0(void)
{
    return g_14000cb60;
}


extern char g_14000cb60;

void sub_1400074b0(unsigned long a0)
{
    InterlockedExchange64(&g_14000cb60, a0);
    return;
}


long long sub_1400074c0(unsigned int a0)
{
    return __iob_func() + a0 * 48;
}



unsigned int sub_1400074f0(unsigned short *a0, Byte *a1, unsigned long long a2, void* a3, unsigned int a4, unsigned int a5)
{
    unsigned int v4;  // eax
    char v5;  // dl
    Byte *v6;  // r8
    unsigned short *v0;  // [bp-0x38]
    int v1;  // [bp-0x30]
    Byte v2;  // [bp-0x1c]

    if (!a1)
    {
        return 0;
    }
    else if (a2)
    {
        v4 = *(int *)a3;
        v5 = *a1;
        *(unsigned int *)a3 = 0;
        v2 = v4;
        if (!v5)
        {
            *a0 = 0;
            return 0;
        }
        if (a5 > 1)
        {
            if (!v2)
            {
                if (!IsDBCSLeadByteEx(a4, v5))
                    goto LABEL_1400075a0;
                if (a2 == 1)
                {
                    *(Byte *)a3 = *a1;
                    return 0xfffffffe;
                }
                v0 = a0;
                v6 = a1;
                v1 = 1;
            }
            else
            {
                (&v2)[1] = v5;
                v6 = &v2;
                v1 = 1;
                v0 = a0;
            }
            if (MultiByteToWideChar(a4, MB_ERR_INVALID_CHARS, v6, 2, v0, v1))
                return 2;
        }
        else
        {
LABEL_1400075a0:
            if (!a4)
            {
                *a0 = *a1;
                return 1;
            }
            else if (MultiByteToWideChar(a4, MB_ERR_INVALID_CHARS, a1, 1, a0, 1))
            {
                return 1;
            }
        }
        errno = 42;
        return 0xffffffff;
    }
    else
    {
        return 0xfffffffe;
    }
}


extern void g_14000cb78;

int sub_140007640(unsigned short *a0, Byte *a1, unsigned long long a2, void* a3)
{
    void* v2;  // rsi
    unsigned int v3;  // eax
    unsigned int v4;  // eax
    void* v5;  // r9
    unsigned short v0;  // [bp-0x3a]

    v0 = 0;
    v2 = a3;
    if (!a0)
        a0 = &v0;
    v3 = ___mb_cur_max_func();
    v4 = ___lc_codepage_func();
    v5 = &g_14000cb78;
    if (!v2)
        v2 = v5;
    return sub_1400074f0(a0, a1, a2, v2, v4, v3);
}


extern void g_14000cb74;

unsigned long long sub_1400076b0(unsigned short *a0, unsigned long long *a1, unsigned long long a2, void* a3)
{
    unsigned short *v2;  // r15
    unsigned int v3;  // r13d
    unsigned int v4;  // r12d
    unsigned long long v5;  // rdx
    unsigned long long v6;  // r14
    unsigned int v7;  // eax
    unsigned long v8;  // rax
    unsigned long long v9;  // r14
    unsigned int v10;  // eax
    unsigned short v0[5];  // [bp-0x4a]

    v2 = a0;
    if (!a3)
        a3 = &g_14000cb74;
    v3 = ___lc_codepage_func();
    v4 = ___mb_cur_max_func();
    if (!a1)
        return 0;
    v5 = *a1;
    if (v5)
    {
        if (v2)
        {
            v6 = 0;
            if (!a2)
                return 0;
            while (1)
            {
                v7 = sub_1400074f0(v2, v5, a2 - v6, a3, v3, v4);
                if ((int)v7 <= 0)
                    break;
                v8 = v7;
                v2 += 1;
                v6 += v8;
                v5 = *a1 + v8;
                *a1 = v5;
                if (v6 >= a2)
                    return v6;
            }
            if (v6 >= a2 || v7)
                return v6;
            *a1 = 0;
            return v6;
        }
        else
        {
            v9 = 0;
            v0 = (unsigned short (16 bits)[5])0;
            while (1)
            {
                v10 = sub_1400074f0(v0, v5 + v9, v4, a3, v3, v4);
                if ((int)v10 <= 0)
                    break;
                v5 = *a1;
                v9 += v10;
            }
            return v9;
        }
    }
    return 0;
}


extern void g_14000cb70;

int sub_1400077d0(Byte *a0, unsigned long long a1, void* a2)
{
    void* v2;  // rbx
    unsigned int v3;  // eax
    unsigned int v4;  // eax
    unsigned short v0;  // [bp-0x2a]

    v2 = a2;
    v0 = 0;
    v3 = ___mb_cur_max_func();
    v4 = ___lc_codepage_func();
    if (!v2)
        v2 = &g_14000cb70;
    return sub_1400074f0(&v0, a0, a1, v2, v4, v3);
}


/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .data @ 0x140008000 (512 bytes) */
static const unsigned char data_140008030[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00};
static const unsigned char data_140008050[] = {0xff, 0xff, 0xff, 0xff, 0x00};
static const unsigned char data_140008064[] = {0xc3, 0xbf, 0xff, 0xff, 0xc0, 0x3f, 0x00};
/* bytes 140008001:90 140008003:4001 140008008:1a90 14000800b:4001 140008010:3890 140008013:4001 140008020:d079 140008023:4001 140008040:02 140008060:40 14000806c:01 140008074:0e */
/* bytes 140008080:a0c1 140008083:4001 140008090:a073 140008093:4001 1400080a0:b073 1400080a3:4001 1400080b0:3074 1400080b3:4001 1400080b8:c073 1400080bb:4001 1400080c0:a074 1400080c3:4001 */
/* bytes 1400080c8:b074 1400080cb:4001 1400080d0:c074 1400080d3:4001 */
/* section .rdata @ 0x140009000 (4096 bytes) */
static const wchar_t data_140009000[] = L"wide-c2.test";
static const wchar_t data_14000901a[] = L"203.0.113.78";
static const wchar_t data_140009038[] = L"HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce\\WideSvc";
static const wchar_t data_1400090b6[] = L"%ls %ls %ls";
static const char data_140009140[] = "Argument domain error (DOMAIN)";
static const char data_14000915f[] = "Argument singularity (SIGN)";
static const char data_140009180[] = "Overflow range error (OVERFLOW)";
static const char data_1400091a0[] = "Partial loss of significance (PLOSS)";
static const char data_1400091c8[] = "Total loss of significance (TLOSS)";
static const char data_1400091f0[] = "The result is too small to be represented (UNDERFLOW)";
static const char data_140009226[] = "Unknown error";
static const char data_140009238[] = "_matherr(): %s in %s(%g, %g)  (retval=%g)\x0a";
static const unsigned char data_140009264[] = {0x78, 0x85, 0xff, 0xff, 0x2c, 0x85, 0xff, 0xff, 0xc4, 0x84, 0xff, 0xff, 0x4c, 0x85, 0xff, 0xff, 0x5c, 0x85, 0xff, 0xff, 0x6c, 0x85, 0xff, 0xff, 0x3c, 0x85, 0xff, 0xff, 0x4d, 0x69, 0x6e, 0x67, 0x77, 0x2d, 0x77, 0x36, 0x34, 0x20, 0x72, 0x75, 0x6e, 0x74, 0x69, 0x6d, 0x65, 0x20, 0x66, 0x61, 0x69, 0x6c, 0x75, 0x72, 0x65, 0x3a, 0x0a, 0x00};
static const char data_1400092a0[] = "Address %p has no image-section";
static const char data_1400092c0[] = "  VirtualQuery failed for %d bytes at address %p";
static const char data_1400092f8[] = "  VirtualProtect failed with code 0x%x";
static const char data_140009320[] = "  Unknown pseudo relocation protocol version %d.\x0a";
static const char data_140009358[] = "  Unknown pseudo relocation bit size %d.\x0a";
static const char data_140009388[] = "%d bit pseudo relocation at %p out of range, targeting %p, yielding the value %p.\x0a";
static const unsigned char data_1400093e0[] = {0x08, 0x8a, 0xff, 0xff, 0x08, 0x8a, 0xff, 0xff, 0x08, 0x8a, 0xff, 0xff, 0x08, 0x8a, 0xff, 0xff, 0x08, 0x8a, 0xff, 0xff, 0x80, 0x8a, 0xff, 0xff, 0x08, 0x8a, 0xff, 0xff, 0xc0, 0x8a, 0xff, 0xff, 0x80, 0x8a, 0xff, 0xff, 0x5b, 0x8a, 0xff, 0xff, 0x00};
static const wchar_t data_140009410[] = L"%*.*S";
static const wchar_t data_14000941c[] = L"%-*.*S";
static const wchar_t data_14000942a[] = L"%.*S";
static const char data_140009434[] = "(null)";
static const wchar_t data_14000943c[] = L"%*.*s";
static const wchar_t data_140009448[] = L"%-*.*s";
static const wchar_t data_140009456[] = L"%.*s";
static const wchar_t data_140009460[] = L"(null)";
static const unsigned char data_14000947c[] = {0xca, 0xb2, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xe4, 0xb2, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x4e, 0xb0, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x6d, 0xb0, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xda, 0xb0, 0xff, 0xff, 0x02, 0xb1, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x1f, 0xb1, 0xff, 0xff, 0x3c, 0xb1, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x59, 0xb1, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x83, 0xb1, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x13, 0xb2, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xa4, 0xb2, 0xff, 0xff, 0x47, 0xb2, 0xff, 0xff, 0x7e, 0xb2, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x96, 0xb3, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xe4, 0xb3, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x9c, 0xb5, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x24, 0xaf, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xfb, 0xb3, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x09, 0xb4, 0xff, 0xff, 0xa2, 0xaf, 0xff, 0xff, 0x8b, 0xb4, 0xff, 0xff, 0x6f, 0xb4, 0xff, 0xff, 0x7d, 0xb4, 0xff, 0xff, 0x01, 0xb3, 0xff, 0xff, 0xa2, 0xaf, 0xff, 0xff, 0x7d, 0xaf, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x24, 0xb3, 0xff, 0xff, 0x47, 0xb3, 0xff, 0xff, 0x60, 0xb3, 0xff, 0xff, 0x24, 0xaf, 0xff, 0xff, 0xfa, 0xaf, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x45, 0xb4, 0xff, 0xff, 0x7d, 0xaf, 0xff, 0xff, 0x24, 0xaf, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x24, 0xaf, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x7d, 0xaf, 0xff, 0xff, 0x00};
static const char data_1400095f0[] = "Infinity";
static const unsigned char data_140009606[] = {0xf8, 0x3f, 0x61, 0x43, 0x6f, 0x63, 0xa7, 0x87, 0xd2, 0x3f, 0xb3, 0xc8, 0x60, 0x8b, 0x28, 0x8a, 0xc6, 0x3f, 0xfb, 0x79, 0x9f, 0x50, 0x13, 0x44, 0xd3, 0x3f, 0x04, 0xfa, 0x7d, 0x9d, 0x16, 0x2d, 0x94, 0x3c, 0x32, 0x5a, 0x47, 0x55, 0x13, 0x44, 0xd3, 0x3f, 0x00};
static const unsigned char data_1400096d4[] = {0x80, 0x84, 0x2e, 0x41, 0x00};
static const unsigned char data_1400096dc[] = {0xd0, 0x12, 0x63, 0x41, 0x00};
static const unsigned char data_1400096e4[] = {0x84, 0xd7, 0x97, 0x41, 0x00};
static const unsigned char data_1400096ec[] = {0x65, 0xcd, 0xcd, 0x41, 0x00};
static const unsigned char data_1400096f3[] = {0x20, 0x5f, 0xa0, 0x02, 0x42, 0x00};
static const unsigned char data_1400096fb[] = {0xe8, 0x76, 0x48, 0x37, 0x42, 0x00};
static const unsigned char data_140009703[] = {0xa2, 0x94, 0x1a, 0x6d, 0x42, 0x00};
static const unsigned char data_14000970a[] = {0x40, 0xe5, 0x9c, 0x30, 0xa2, 0x42, 0x00};
static const unsigned char data_140009712[] = {0x90, 0x1e, 0xc4, 0xbc, 0xd6, 0x42, 0x00};
static const unsigned char data_14000971a[] = {0x34, 0x26, 0xf5, 0x6b, 0x0c, 0x43, 0x00};
static const unsigned char data_140009721[] = {0x80, 0xe0, 0x37, 0x79, 0xc3, 0x41, 0x43, 0x00};
static const unsigned char data_140009729[] = {0xa0, 0xd8, 0x85, 0x57, 0x34, 0x76, 0x43, 0x00};
static const unsigned char data_140009731[] = {0xc8, 0x4e, 0x67, 0x6d, 0xc1, 0xab, 0x43, 0x00};
static const unsigned char data_140009739[] = {0x3d, 0x91, 0x60, 0xe4, 0x58, 0xe1, 0x43, 0x40, 0x8c, 0xb5, 0x78, 0x1d, 0xaf, 0x15, 0x44, 0x50, 0xef, 0xe2, 0xd6, 0xe4, 0x1a, 0x4b, 0x44, 0x92, 0xd5, 0x4d, 0x06, 0xcf, 0xf0, 0x80, 0x44, 0x00};
static const unsigned char data_140009760[] = {0xbc, 0x89, 0xd8, 0x97, 0xb2, 0xd2, 0x9c, 0x3c, 0x33, 0xa7, 0xa8, 0xd5, 0x23, 0xf6, 0x49, 0x39, 0x3d, 0xa7, 0xf4, 0x44, 0xfd, 0x0f, 0xa5, 0x32, 0x9d, 0x97, 0x8c, 0xcf, 0x08, 0xba, 0x5b, 0x25, 0x43, 0x6f, 0xac, 0x64, 0x28, 0x06, 0xc8, 0x0a, 0x00};
static const unsigned char data_1400097a1[] = {0x80, 0xe0, 0x37, 0x79, 0xc3, 0x41, 0x43, 0x17, 0x6e, 0x05, 0xb5, 0xb5, 0xb8, 0x93, 0x46, 0xf5, 0xf9, 0x3f, 0xe9, 0x03, 0x4f, 0x38, 0x4d, 0x32, 0x1d, 0x30, 0xf9, 0x48, 0x77, 0x82, 0x5a, 0x3c, 0xbf, 0x73, 0x7f, 0xdd, 0x4f, 0x15, 0x75, 0x01, 0x00};
static const char data_1400099a0[] = "GCC: (GNU) 13-win32";
static const char data_1400099c0[] = "GCC: (GNU) 13-win32";
static const char data_1400099e0[] = "GCC: (GNU) 13-win32";
static const char data_140009a00[] = "GCC: (GNU) 13-win32";
static const char data_140009a20[] = "GCC: (GNU) 13-win32";
static const char data_140009a40[] = "GCC: (GNU) 13-win32";
static const char data_140009a60[] = "GCC: (GNU) 13-win32";
static const char data_140009a80[] = "GCC: (GNU) 13-win32";
static const char data_140009aa0[] = "GCC: (GNU) 13-win32";
static const char data_140009ac0[] = "GCC: (GNU) 13-win32";
static const char data_140009ae0[] = "GCC: (GNU) 13-win32";
static const char data_140009b00[] = "GCC: (GNU) 13-win32";
static const char data_140009b20[] = "GCC: (GNU) 13-win32";
static const char data_140009b40[] = "GCC: (GNU) 13-win32";
static const char data_140009b60[] = "GCC: (GNU) 13-win32";
static const char data_140009b80[] = "GCC: (GNU) 13-win32";
static const char data_140009ba0[] = "GCC: (GNU) 13-win32";
static const char data_140009bc0[] = "GCC: (GNU) 13-win32";
static const char data_140009be0[] = "GCC: (GNU) 13-win32";
static const char data_140009c00[] = "GCC: (GNU) 13-win32";
static const char data_140009c20[] = "GCC: (GNU) 13-win32";
static const char data_140009c40[] = "GCC: (GNU) 13-win32";
static const char data_140009c60[] = "GCC: (GNU) 13-win32";
static const char data_140009c80[] = "GCC: (GNU) 13-win32";
static const char data_140009ca0[] = "GCC: (GNU) 13-win32";
static const char data_140009cc0[] = "GCC: (GNU) 13-win32";
static const char data_140009ce0[] = "GCC: (GNU) 13-win32";
static const char data_140009d00[] = "GCC: (GNU) 13-win32";
static const char data_140009d20[] = "GCC: (GNU) 13-win32";
static const char data_140009d40[] = "GCC: (GNU) 13-win32";
static const char data_140009d60[] = "GCC: (GNU) 13-win32";
static const char data_140009d80[] = "GCC: (GNU) 13-win32";
static const char data_140009da0[] = "GCC: (GNU) 13-win32";
static const char data_140009dc0[] = "GCC: (GNU) 13-win32";
static const char data_140009de0[] = "GCC: (GNU) 13-win32";
static const char data_140009e00[] = "GCC: (GNU) 13-win32";
static const char data_140009e20[] = "GCC: (GNU) 13-win32";
static const char data_140009e40[] = "GCC: (GNU) 13-win32";
static const char data_140009e60[] = "GCC: (GNU) 13-win32";
/* bytes 1400090cc:0a 1400090e0:5016 1400090e3:4001 140009101:f0 140009103:4001 140009108:08f0 14000910b:4001 140009110:7cc0 140009113:4001 140009118:38e0 14000911b:4001 14000946e:25 */
/* bytes 140009472:4e614e 140009476:496e66 1400095f9:4e614e 1400095fd:30 140009636:f03f 14000963e:2440 140009646:0840 14000964e:1c40 140009656:1440 140009667:80 140009676:e03f 140009680:05 */
/* bytes 140009684:19 140009688:7d 1400096a6:f03f 1400096ae:2440 1400096b6:5940 1400096bd:408f40 1400096c5:88c340 1400096cd:6af840 1400097cc:02 1400097d4:01 1400097e0:4080 1400097e3:4001 */
/* bytes 1400097f0:5080 1400097f3:4001 140009800:b079 140009803:4001 140009810:809e 140009813:4001 140009820:809e 140009823:4001 140009830:e090 140009833:4001 140009843:4001 140009850:50d2 */
/* bytes 140009853:4001 140009860:80d2 140009863:4001 140009870:98d2 140009873:4001 140009880:90c0 140009883:4001 140009890:78c0 140009893:4001 1400098a0:74c0 1400098a3:4001 1400098b0:70c0 */
/* bytes 1400098b3:4001 1400098c0:d0c0 1400098c3:4001 1400098d0:40c0 1400098d3:4001 1400098e0:48c0 1400098e3:4001 1400098f0:a096 1400098f3:4001 140009901:e0 140009903:4001 140009910:10e0 */
/* bytes 140009913:4001 140009920:18e0 140009923:4001 140009930:28e0 140009933:4001 140009940:80c0 140009943:4001 140009950:50c0 140009953:4001 140009960:c0c0 140009963:4001 140009970:901d */
/* bytes 140009973:4001 140009980:f016 140009983:4001 140009990:60c0 140009993:4001 */
