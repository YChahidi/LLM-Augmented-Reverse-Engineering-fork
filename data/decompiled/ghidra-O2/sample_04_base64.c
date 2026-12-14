/* decompiled by Ghidra from sample_04_base64.elf */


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
  
  (*(code *)PTR___libc_start_main_00103fd8)(&LAB_00101100,param_2,&param_3,0,0,param_1,auStack_8);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}




/* WARNING: Removing unreachable block (ram,0x00101163) */
/* WARNING: Removing unreachable block (ram,0x0010116f) */

void FUN_00101150(void)

{
  return;
}




/* WARNING: Removing unreachable block (ram,0x001011a4) */
/* WARNING: Removing unreachable block (ram,0x001011b0) */

void FUN_00101180(void)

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
  FUN_00101150();
  DAT_00104010 = 1;
  return;
}




undefined1 * FUN_00101210(char *param_1,long *param_2)

{
  char *pcVar1;
  size_t sVar2;
  undefined1 *puVar3;
  char *pcVar4;
  undefined1 *puVar5;
  uint uVar6;
  long lVar7;
  int iVar8;
  
  sVar2 = strlen(param_1);
  puVar3 = malloc((sVar2 * 3 >> 2) + 1);
  if (puVar3 != (undefined1 *)0x0) {
    lVar7 = 0;
    puVar5 = puVar3;
    if (sVar2 != 0) {
      pcVar1 = param_1 + sVar2;
      uVar6 = 0;
      lVar7 = 0;
      iVar8 = 0;
      do {
        while( true ) {
          if (*param_1 == '=') goto LAB_001012f2;
          pcVar4 = strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/",
                          (int)*param_1);
          if ((pcVar4 != (char *)0x0) && (-1 < (int)pcVar4 + -0x1020e0)) break;
LAB_0010129c:
          param_1 = param_1 + 1;
          if (param_1 == pcVar1) goto LAB_001012f2;
        }
        uVar6 = uVar6 << 6 | (int)pcVar4 - 0x1020e0U;
        if (7 < iVar8 + 6) {
          iVar8 = iVar8 + -2;
          lVar7 = lVar7 + 1;
          *puVar5 = (char)((int)uVar6 >> ((byte)iVar8 & 0x1f));
          puVar5 = puVar3 + lVar7;
          goto LAB_0010129c;
        }
        param_1 = param_1 + 1;
        iVar8 = iVar8 + 6;
      } while (param_1 != pcVar1);
    }
LAB_001012f2:
    *puVar5 = 0;
    if (param_2 != (long *)0x0) {
      *param_2 = lVar7;
    }
  }
  return puVar3;
}




void FUN_00101320(void)

{
  void *__ptr;
  void *__ptr_00;
  void *__ptr_01;
  long in_FS_OFFSET;
  undefined1 auStack_28 [8];
  long local_20;
  
  local_20 = *(long *)(in_FS_OFFSET + 0x28);
  __ptr = (void *)FUN_00101210("MTk4LjUxLjEwMC4zMw==",auStack_28);
  __ptr_00 = (void *)FUN_00101210("ZHJvcC5leGZpbC1sYWIudGVzdA==",auStack_28);
  __ptr_01 = (void *)FUN_00101210("SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz"
                                  ,auStack_28);
  __printf_chk(2,"[*] Drop server: %s / %s\n",__ptr,__ptr_00);
  __printf_chk(2,"[*] Persist at : %s\n",__ptr_01);
  free(__ptr);
  free(__ptr_00);
  if (local_20 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  free(__ptr_01);
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (289 bytes) */
static const char data_102004[] = "[*] Drop server: %s / %s\x0a";
static const char data_10201e[] = "[*] Persist at : %s\x0a";
static const char data_102040[] = "SEtMTVxTb2Z0d2FyZVxNaWNyb3NvZnRcV2luZG93c1xDdXJyZW50VmVyc2lvblxSdW5cVGFza0hvc3Rz";
static const char data_1020a0[] = "ZHJvcC5leGZpbC1sYWIudGVzdA==";
static const char data_1020c0[] = "MTk4LjUxLjEwMC4zMw==";
static const char data_1020e0[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (16 bytes) */
/* bytes 104008:084010 */
