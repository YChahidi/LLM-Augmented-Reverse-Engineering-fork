/* decompiled by Ghidra from sample_05_xor.elf */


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
  if (DAT_00104035 != '\0') {
    return;
  }
  if (PTR___cxa_finalize_00103ff8 != (undefined *)0x0) {
    __cxa_finalize(PTR_LOOP_00104008);
  }
  FUN_001010d0();
  DAT_00104035 = 1;
  return;
}




/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_001011d0(void)

{
  uint *puVar1;
  byte *pbVar2;
  long in_FS_OFFSET;
  undefined5 local_78;
  char acStack_73 [3];
  char acStack_70 [4];
  uint local_6c [5];
  undefined8 local_58;
  undefined8 uStack_50;
  undefined4 local_48;
  long local_10;
  
  puVar1 = (uint *)&local_78;
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  uStack_50 = uRam0000000000104018;
  local_78 = _DAT_00104028;
  acStack_73 = (char  [3])s_lssqlss_0010402d._0_3_;
  _acStack_70 = s_lssqlss_0010402d._3_5_;
  local_48 = DAT_00104020;
  do {
    *puVar1 = *puVar1 ^ 0x42424242;
    puVar1 = puVar1 + 1;
  } while (puVar1 != local_6c);
  local_58 = _DAT_00104010 ^ 0x42;
  pbVar2 = (byte *)((long)&local_58 + 1);
  do {
    *pbVar2 = *pbVar2 ^ 0x42;
    pbVar2[1] = pbVar2[1] ^ 0x42;
    pbVar2 = pbVar2 + 2;
  } while ((byte *)((long)&local_48 + 3) != pbVar2);
  __printf_chk(2,"[*] Stage2 C2 : %s / %s\n",&local_78);
  __printf_chk(2,"[*] Persist   : %s\n",
               "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\NetHelper");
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
/* section .rodata @ 0x102000 (117 bytes) */
static const char data_102004[] = "[*] Stage2 C2 : %s / %s\x0a";
static const char data_10201d[] = "[*] Persist   : %s\x0a";
static const char data_102038[] = "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\NetHelper";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (53 bytes) */
static const char data_104010[] = "16#%'pl#26o1+/l6'16";
static const char data_104028[] = "prqlrlssqlss";
/* bytes 104008:084010 */
