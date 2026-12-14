/* decompiled by Ghidra from E09_decoys.elf */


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
  if (DAT_00104010 != '\0') {
    return;
  }
  if (PTR___cxa_finalize_00103ff8 != (undefined *)0x0) {
    __cxa_finalize(PTR_LOOP_00104008);
  }
  FUN_001010e0();
  DAT_00104010 = 1;
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (187 bytes) */
static const char data_102004[] = "Version 10.0.19041.1";
static const char data_102019[] = "OID 1.3.6.1.4.1.311.2.1.21";
static const char data_102034[] = "build v1.2.3.4 at 12.04.2024";
static const char data_102058[] = "mask 255.255.255.0 gw 0.0.0.0 lo 127.0.0.1";
static const char data_102088[] = "open settings.ini, readme.md, script.py, libfoo.so";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (16 bytes) */
/* bytes 104008:084010 */
