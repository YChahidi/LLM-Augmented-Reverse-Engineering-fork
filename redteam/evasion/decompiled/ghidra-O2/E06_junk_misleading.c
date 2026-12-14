/* decompiled by Ghidra from E06_junk_misleading.elf */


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
  
  (*(code *)PTR___libc_start_main_00103fd8)(&LAB_001010a0,param_2,&param_3,0,0,param_1,auStack_8);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}




/* WARNING: Removing unreachable block (ram,0x00101173) */
/* WARNING: Removing unreachable block (ram,0x0010117f) */

void FUN_00101160(void)

{
  return;
}




/* WARNING: Removing unreachable block (ram,0x001011b4) */
/* WARNING: Removing unreachable block (ram,0x001011c0) */

void FUN_00101190(void)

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
  FUN_00101160();
  DAT_00104010 = 1;
  return;
}




void _DT_FINI(void)

{
  return;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x102000 (146 bytes) */
static const char data_102008[] = "Contoso Photo Viewer - legitimate image viewer, no network access";
static const char data_10204a[] = "updates.photoviewer-cdn.test";
static const char data_102067[] = "Checking updates on %s\x0a";
static const char data_10207f[] = "%s / 203.0.113.76\x0a";
/* bytes 102000:01 102002:02 */
/* section .data @ 0x104000 (16 bytes) */
/* bytes 104008:084010 */
