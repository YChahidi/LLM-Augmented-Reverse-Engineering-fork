/* decompiled by Ghidra from sample_06_xor.elf */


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
  if (DAT_00104096 != '\0') {
    return;
  }
  if (PTR___cxa_finalize_00103ff8 != (undefined *)0x0) {
    __cxa_finalize(PTR_LOOP_00104008);
  }
  FUN_001010d0();
  DAT_00104096 = 1;
  return;
}




/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_001011d0(void)

{
  byte *pbVar1;
  byte *pbVar2;
  long in_FS_OFFSET;
  byte local_f8;
  undefined1 auStack_f7 [5];
  char acStack_f2 [2];
  char acStack_f0 [5];
  byte local_eb [19];
  undefined8 local_d8;
  undefined8 uStack_d0;
  char local_c8 [8];
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined8 uStack_54;
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  local_f8 = (byte)_DAT_00104088;
  auStack_f7 = SUB65((uint6)_DAT_00104088 >> 8,0);
  local_f8 = local_f8 ^ 0x42;
  acStack_f2 = (char  [2])s_lsrrlww_0010408e._0_2_;
  _acStack_f0 = s_lsrrlww_0010408e._2_6_;
  pbVar2 = auStack_f7;
  do {
    *pbVar2 = *pbVar2 ^ 0x42;
    pbVar1 = pbVar2 + 2;
    pbVar2[1] = pbVar2[1] ^ 0x42;
    pbVar2 = pbVar1;
  } while (pbVar1 != local_eb);
  uStack_d0 = uRam0000000000104078;
  local_d8 = _DAT_00104070 ^ 0x42;
  local_c8 = s___l6_16_00104080;
  pbVar2 = (byte *)((long)&local_d8 + 1);
  do {
    *pbVar2 = *pbVar2 ^ 0x42;
    pbVar1 = pbVar2 + 2;
    pbVar2[1] = pbVar2[1] ^ 0x42;
    pbVar2 = pbVar1;
  } while (pbVar1 != (byte *)(local_c8 + 7));
  local_98 = _DAT_00104020;
  uStack_90 = uRam0000000000104028;
  local_68 = _DAT_00104050;
  uStack_60 = uRam0000000000104058;
  local_88 = _DAT_00104030;
  uStack_80 = uRam0000000000104038;
  local_78 = _DAT_00104040;
  uStack_70 = uRam0000000000104048;
  uStack_5c = _DAT_0010405c;
  uStack_58 = uRam0000000000104060;
  uStack_54 = uRam0000000000104064;
  pbVar2 = (byte *)&local_98;
  do {
    *pbVar2 = *pbVar2 ^ 0x42;
    pbVar2[1] = pbVar2[1] ^ 0x42;
    pbVar1 = pbVar2 + 3;
    pbVar2[2] = pbVar2[2] ^ 0x42;
    pbVar2 = pbVar1;
  } while (pbVar1 != (byte *)((long)&uStack_54 + 7));
  __printf_chk(2,"C2=%s dom=%s reg=%s\n",&local_f8,&local_d8);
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
/* section .rodata @ 0x102000 (25 bytes) */
static const char data_102004[] = "C2=%s dom=%s reg=%s\x0a";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (150 bytes) */
static const unsigned char data_104020[] = {0x0a, 0x09, 0x0e, 0x0f, 0x1e, 0x11, 0x2d, 0x24, 0x36, 0x35, 0x23, 0x30, 0x27, 0x1e, 0x0f, 0x2b, 0x21, 0x30, 0x2d, 0x31, 0x2d, 0x24, 0x36, 0x1e, 0x15, 0x2b, 0x2c, 0x26, 0x2d, 0x35, 0x31, 0x1e, 0x01, 0x37, 0x30, 0x30, 0x27, 0x2c, 0x36, 0x14, 0x27, 0x30, 0x31, 0x2b, 0x2d, 0x2c, 0x1e, 0x12, 0x2d, 0x2e, 0x2b, 0x21, 0x2b, 0x27, 0x31, 0x1e, 0x07, 0x3a, 0x32, 0x2e, 0x2d, 0x30, 0x27, 0x30, 0x1e, 0x10, 0x37, 0x2c, 0x1e, 0x15, 0x2b, 0x2c, 0x11, 0x34, 0x21, 0x00};
static const char data_104070[] = "2#;.-#&l/#.,'6o.# l6'16";
static const char data_104088[] = "s{zlwslsrrlww";
/* bytes 104008:084010 */
