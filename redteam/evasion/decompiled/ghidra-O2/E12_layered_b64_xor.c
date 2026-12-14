/* decompiled by Ghidra from E12_layered_b64_xor.elf */


void _DT_INIT(void)

{
  if (PTR___gmon_start___00103fe8 != (undefined *)0x0) {
    (*(code *)PTR___gmon_start___00103fe8)();
  }
  return;
}




void processEntry entry(undefined8 param_1,undefined8 param_2,undefined1 param_3)

{
  undefined1 auStack_8 [8];
  
  (*(code *)PTR___libc_start_main_00103fd8)(&LAB_001010c0,param_2,&param_3,0,0,param_1,auStack_8);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}




/* WARNING: Removing unreachable block (ram,0x00101143) */
/* WARNING: Removing unreachable block (ram,0x0010114f) */

void FUN_00101130(void)

{
  return;
}




/* WARNING: Removing unreachable block (ram,0x00101184) */
/* WARNING: Removing unreachable block (ram,0x00101190) */

void FUN_00101160(void)

{
  return;
}




void _FINI_0(void)

{
  if (DAT_00104010 != '\0') {
    return;
  }
  if (PTR___cxa_finalize_00103ff8 != (undefined *)0x0) {
    __cxa_finalize(PTR_LOOP_00104008);
  }
  FUN_00101130();
  DAT_00104010 = 1;
  return;
}




void FUN_001011f0(char *param_1)

{
  char *pcVar1;
  size_t __size;
  void *pvVar2;
  char *pcVar3;
  uint uVar4;
  long lVar5;
  int iVar6;
  
  __size = strlen(param_1);
  pvVar2 = malloc(__size);
  lVar5 = 0;
  if (__size != 0) {
    pcVar1 = param_1 + __size;
    uVar4 = 0;
    lVar5 = 0;
    iVar6 = 0;
LAB_00101253:
    do {
      if (*param_1 == '=') break;
      pcVar3 = strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/",
                      (int)*param_1);
      if (pcVar3 != (char *)0x0) {
        uVar4 = uVar4 << 6 | (int)pcVar3 - 0x102060U;
        if (iVar6 + 6 < 8) {
          param_1 = param_1 + 1;
          iVar6 = iVar6 + 6;
          if (pcVar1 == param_1) break;
          goto LAB_00101253;
        }
        iVar6 = iVar6 + -2;
        *(byte *)((long)pvVar2 + lVar5) = (byte)((int)uVar4 >> ((byte)iVar6 & 0x1f)) ^ 0x37;
        lVar5 = lVar5 + 1;
      }
      param_1 = param_1 + 1;
    } while (pcVar1 != param_1);
  }
  *(undefined1 *)((long)pvVar2 + lVar5) = 0;
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (161 bytes) */
static const char data_102004[] = "%s %s\x0a";
static const char data_102020[] = "W1ZOUkVSUxpVAQMaT1hFGUNSREM=";
static const char data_102040[] = "BQcEGQcZBgYEGQ8F";
static const char data_102060[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (16 bytes) */
/* bytes 104008:084010 */
