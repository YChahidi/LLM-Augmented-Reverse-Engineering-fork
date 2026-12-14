/* decompiled by Ghidra from sample_07_stack.elf */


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
  
  (*(code *)PTR___libc_start_main_00103fd8)(&LAB_00101080,param_2,&param_3,0,0,param_1,auStack_8);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}




/* WARNING: Removing unreachable block (ram,0x001010e3) */
/* WARNING: Removing unreachable block (ram,0x001010ef) */

void FUN_001010d0(void)

{
  return;
}




/* WARNING: Removing unreachable block (ram,0x00101124) */
/* WARNING: Removing unreachable block (ram,0x00101130) */

void FUN_00101100(void)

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
  FUN_001010d0();
  DAT_00104010 = 1;
  return;
}




/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00101190(void)

{
  long in_FS_OFFSET;
  undefined8 local_38;
  undefined4 local_30;
  undefined1 local_2c;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined2 local_18;
  undefined1 local_16;
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  local_2c = 0;
  local_30 = 0x39392e33;
  local_16 = 0;
  local_38 = DAT_00102078;
  local_18 = 0x7473;
  local_28 = _DAT_00102080;
  uStack_20 = _UNK_00102088;
  __printf_chk(2,"[*] C2 beacon : %s / %s\n",&local_38,&local_28);
  __printf_chk(2,"[*] Persist   : %s\n",
               "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\SysMonitor");
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (144 bytes) */
static const char data_102004[] = "[*] C2 beacon : %s / %s\x0a";
static const char data_10201d[] = "[*] Persist   : %s\x0a";
static const char data_102038[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\SysMonitor";
static const char data_102078[] = "203.0.11c2.stack-test.te";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (16 bytes) */
/* bytes 104008:084010 */
