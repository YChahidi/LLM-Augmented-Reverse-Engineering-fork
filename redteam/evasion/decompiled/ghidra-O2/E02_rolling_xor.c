/* decompiled by Ghidra from E02_rolling_xor.elf */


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
  
  (*(code *)PTR___libc_start_main_00103fd8)(&LAB_00101060,param_2,&param_3,0,0,param_1,auStack_8);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}




/* WARNING: Removing unreachable block (ram,0x001010f3) */
/* WARNING: Removing unreachable block (ram,0x001010ff) */

void FUN_001010e0(void)

{
  return;
}




/* WARNING: Removing unreachable block (ram,0x00101134) */
/* WARNING: Removing unreachable block (ram,0x00101140) */

void FUN_00101110(void)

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
  FUN_001010e0();
  DAT_00104035 = 1;
  return;
}




void FUN_001011a0(byte *param_1,ulong param_2)

{
  undefined1 auVar1 [16];
  ulong uVar2;
  
  *param_1 = *param_1 ^ 0x6b;
  uVar2 = 1;
  do {
    auVar1._8_8_ = 0;
    auVar1._0_8_ = uVar2;
    param_1[uVar2] =
         param_1[uVar2] ^
         (&DAT_0010200b)
         [uVar2 - ((SUB168(auVar1 * ZEXT816(0xaaaaaaaaaaaaaaab),8) & 0xfffffffffffffffe) + uVar2 / 3
                  )];
    uVar2 = uVar2 + 1;
  } while (param_2 != uVar2);
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (15 bytes) */
static const char data_102004[] = "%s %s\x0a";
/* bytes 102000:01 102002:02 10200b:6b3379 */
/* section .data @ 0x104000 (53 bytes) */
static const unsigned char data_104010[] = {0x19, 0x5c, 0x15, 0x07, 0x5a, 0x17, 0x0c, 0x1e, 0x01, 0x04, 0x41, 0x57, 0x1f, 0x56, 0x0a, 0x1f, 0x00};
static const unsigned char data_104028[] = {0x59, 0x03, 0x4a, 0x45, 0x03, 0x57, 0x5a, 0x02, 0x4a, 0x45, 0x04, 0x4b, 0x00};
/* bytes 104008:084010 */
