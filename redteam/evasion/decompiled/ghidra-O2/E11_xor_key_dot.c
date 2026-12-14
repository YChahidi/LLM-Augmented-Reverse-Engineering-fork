/* decompiled by Ghidra from E11_xor_key_dot.elf */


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




/* WARNING: Removing unreachable block (ram,0x00101103) */
/* WARNING: Removing unreachable block (ram,0x0010110f) */

void FUN_001010f0(void)

{
  return;
}




/* WARNING: Removing unreachable block (ram,0x00101144) */
/* WARNING: Removing unreachable block (ram,0x00101150) */

void FUN_00101120(void)

{
  return;
}




void _FINI_0(void)

{
  if (DAT_0010402d != '\0') {
    return;
  }
  if (PTR___cxa_finalize_00103ff8 != (undefined *)0x0) {
    __cxa_finalize(PTR_LOOP_00104008);
  }
  FUN_001010f0();
  DAT_0010402d = 1;
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (11 bytes) */
static const char data_102004[] = "%s %s\x0a";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (45 bytes) */
static const unsigned char data_104010[] = {0x4a, 0x41, 0x5a, 0x03, 0x45, 0x4b, 0x57, 0x00};
static const char data_104018[] = "ZK]Z";
/* bytes 104008:084010 104020:1c1e1d 104024:1e 104026:1f1f1d 10402a:161f */
