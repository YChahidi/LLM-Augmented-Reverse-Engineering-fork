/* decompiled by Ghidra from S10 */


char * processEntry entry(void)

{
  char *pcVar1;
  int in_EDI;
  
  if (in_EDI == 0) {
    pcVar1 = "203.0.113.7";
  }
  else {
    pcVar1 = "198.51.100.8";
  }
  return pcVar1;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .rodata @ 0x402000 (25 bytes) */
static const char data_402000[] = "198.51.100.8";
static const char data_40200d[] = "203.0.113.7";
