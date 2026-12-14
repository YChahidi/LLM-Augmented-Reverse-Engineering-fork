/* decompiled by Ghidra from sample_08_stack.elf */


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
  char local_88 [8];
  undefined4 local_80;
  undefined2 local_7c;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined4 local_68;
  undefined1 local_64;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  local_64 = 0;
  local_78 = _DAT_00102040;
  uStack_70 = _UNK_00102048;
  local_80 = 0x372e3030;
  local_58 = _DAT_00102050;
  uStack_50 = _UNK_00102058;
  local_88 = (char  [8])s_198_51_1_00102030._0_8_;
  local_48 = _DAT_00102060;
  uStack_40 = _UNK_00102068;
  local_7c = 0x37;
  local_38 = _DAT_00102070;
  uStack_30 = _UNK_00102078;
  local_68 = 0x74736574;
  local_18 = 0x74696e;
  local_28 = _DAT_00102080;
  uStack_20 = _UNK_00102088;
  __printf_chk(2,"[*] Exfil to : %s / %s\n",local_88,&local_78);
  __printf_chk(2,"[*] Persist  : %s\n",&local_58);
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
static const char data_102004[] = "[*] Exfil to : %s / %s\x0a";
static const char data_10201c[] = "[*] Persist  : %s\x0a";
static const char data_102030[] = "198.51.1";
static const char data_102040[] = "exfil.stack-lab.HKLM\\Software\\Microsoft\\Windows NT\\CurrentVersion\\Winlogon\\Useri";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (16 bytes) */
/* bytes 104008:084010 */
