/* decompiled by Ghidra from E08_wide_strings.exe */


void FUN_140001000(void)

{
  return;
}




undefined8 FUN_140001010(void)

{
  int *piVar1;
  undefined4 *puVar2;
  
  DAT_14000c00c = 0;
  *(undefined4 *)PTR_DAT_140009890 = 1;
  *(undefined4 *)PTR_DAT_1400098a0 = 1;
  *(undefined4 *)PTR_DAT_1400098b0 = 1;
  if ((*(short *)PTR_IMAGE_DOS_HEADER_140009840 == 0x5a4d) &&
     (piVar1 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                      *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar1 == 0x4550)) {
    if ((short)piVar1[6] == 0x10b) {
      if (0xe < (uint)piVar1[0x1d]) {
        DAT_14000c00c = (uint)(piVar1[0x3a] != 0);
      }
    }
    else if (((short)piVar1[6] == 0x20b) && (0xe < (uint)piVar1[0x21])) {
      DAT_14000c00c = (uint)(piVar1[0x3e] != 0);
    }
  }
  if (*(int *)PTR_DAT_140009880 == 0) {
    __set_app_type(1);
  }
  else {
    __set_app_type(2);
  }
  puVar2 = (undefined4 *)FUN_140007350();
  *puVar2 = *(undefined4 *)PTR_DAT_140009960;
  puVar2 = (undefined4 *)FUN_140007360();
  *puVar2 = *(undefined4 *)PTR_DAT_140009940;
  FUN_1400015c0();
  if (*(int *)PTR_DAT_1400097f0 == 1) {
    FUN_140001d30(PTR_FUN_140009980);
    return 0;
  }
  return 0;
}




/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140001140(void)

{
  _DAT_14000c004 = *(undefined4 *)PTR_DAT_140009990;
  __getmainargs(&DAT_14000c028,&DAT_14000c020,&DAT_14000c018,*(undefined4 *)PTR_DAT_140009950,
                &DAT_14000c004);
  return;
}




ulonglong FUN_140001190(undefined *param_1,undefined *param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar1;
  longlong lVar2;
  bool bVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  longlong lVar7;
  LPTOP_LEVEL_EXCEPTION_FILTER pPVar8;
  undefined8 *puVar9;
  size_t sVar10;
  void *_Dst;
  ulonglong uVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  size_t _Size;
  undefined8 *puVar15;
  longlong unaff_GS_OFFSET;
  
  puVar4 = PTR_DAT_1400098d0;
  lVar2 = *(longlong *)(*(longlong *)(unaff_GS_OFFSET + 0x30) + 8);
  while( true ) {
    lVar7 = 0;
    LOCK();
    if (*(longlong *)puVar4 == 0) {
      *(longlong *)puVar4 = lVar2;
    }
    else {
      lVar7 = *(longlong *)puVar4;
    }
    puVar13 = PTR_DAT_140009930;
    puVar12 = PTR_DAT_140009920;
    puVar5 = PTR_DAT_1400098e0;
    UNLOCK();
    if (lVar7 == 0) break;
    if (lVar2 == lVar7) {
      bVar3 = true;
      iVar1 = *(int *)PTR_DAT_1400098e0;
joined_r0x000140001349:
      if (iVar1 == 1) {
        puVar12 = (undefined *)0x1f;
        _amsg_exit(0x1f);
        iVar1 = *(int *)puVar5;
        puVar13 = PTR_DAT_140009900;
        puVar14 = PTR_DAT_140009910;
      }
      else {
        if (*(int *)PTR_DAT_1400098e0 == 0) {
          *(undefined4 *)PTR_DAT_1400098e0 = 1;
          _initterm();
        }
        else {
          DAT_14000c008 = 1;
          puVar12 = param_1;
          puVar13 = param_2;
        }
        iVar1 = *(int *)puVar5;
        param_2 = puVar13;
        puVar13 = PTR_DAT_140009900;
        puVar14 = PTR_DAT_140009910;
      }
      PTR_DAT_140009900 = puVar13;
      PTR_DAT_140009910 = puVar14;
      if (iVar1 == 1) {
        _initterm();
        *(undefined4 *)puVar5 = 2;
        puVar12 = puVar13;
        param_2 = puVar14;
      }
      if (!bVar3) {
        LOCK();
        *(undefined8 *)puVar4 = 0;
        UNLOCK();
      }
      if (*(code **)PTR_PTR_140009830 != (code *)0x0) {
        param_3 = 0;
        param_2 = (undefined *)0x2;
        puVar12 = (undefined *)0x0;
        (**(code **)PTR_PTR_140009830)();
      }
      FUN_140001990(puVar12,param_2,param_3,param_4);
      pPVar8 = SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)PTR_FUN_140009970);
      *(LPTOP_LEVEL_EXCEPTION_FILTER *)PTR_DAT_1400098c0 = pPVar8;
      FUN_140007460(FUN_140001000);
      FUN_1400017a0();
      iVar6 = DAT_14000c028;
      iVar1 = DAT_14000c028 + 1;
      _Size = (longlong)iVar1 * 8;
      puVar9 = malloc(_Size);
      lVar2 = (longlong)DAT_14000c020;
      if (iVar6 < 1) {
        puVar15 = puVar9;
      }
      else {
        lVar7 = 0;
        do {
          sVar10 = strlen(*(char **)(lVar2 + lVar7));
          _Dst = malloc(sVar10 + 1);
          *(void **)((longlong)puVar9 + lVar7) = _Dst;
          puVar15 = (undefined8 *)(lVar2 + lVar7);
          lVar7 = lVar7 + 8;
          memcpy(_Dst,(void *)*puVar15,sVar10 + 1);
        } while (_Size - 8 != lVar7);
        puVar15 = puVar9 + (longlong)iVar1 + -1;
      }
      *puVar15 = 0;
      DAT_14000c020 = puVar9;
      FUN_1400015a0();
      **(undefined8 **)PTR___imp___initenv_140009850 = DAT_14000c018;
      uVar11 = FUN_140007950();
      DAT_14000c010 = (uint)uVar11;
      if (DAT_14000c00c == 0) {
                    /* WARNING: Subroutine does not return */
        exit(DAT_14000c010);
      }
      if (DAT_14000c008 == 0) {
        _cexit();
        return (ulonglong)DAT_14000c010;
      }
      return uVar11;
    }
    param_1 = (undefined *)0x3e8;
    Sleep(1000);
  }
  bVar3 = false;
  iVar1 = *(int *)PTR_DAT_1400098e0;
  goto joined_r0x000140001349;
}




void entry(undefined *param_1,undefined *param_2,ulonglong param_3,ulonglong param_4)

{
  *(undefined4 *)PTR_DAT_140009880 = 0;
  FUN_140001190(param_1,param_2,param_3,param_4);
  return;
}




int FUN_140001440(_onexit_t param_1)

{
  _onexit_t p_Var1;
  
  p_Var1 = _onexit(param_1);
  return -(uint)(p_Var1 == (_onexit_t)0x0);
}




void FUN_140001460(void)

{
  FUN_140001440(FUN_140001470);
  return;
}




void FUN_140001470(void)

{
  return;
}




void FUN_140001480(undefined8 param_1,double param_2,undefined8 param_3,undefined8 param_4)

{
  FILE *pFVar1;
  double local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  pFVar1 = (FILE *)(*(code *)PTR_FUN_1400080b0)(1);
  FUN_1400025e0(pFVar1,(ushort *)L"%ls %ls %ls\n",&local_res10);
  return;
}




void FUN_1400014d0(void)

{
  code *pcVar1;
  
  pcVar1 = *(code **)PTR_DAT_140008000;
  while (pcVar1 != (code *)0x0) {
    (*pcVar1)();
    pcVar1 = *(code **)(PTR_DAT_140008000 + 8);
    PTR_DAT_140008000 = PTR_DAT_140008000 + 8;
  }
  return;
}




void FUN_140001520(void)

{
  undefined8 *puVar1;
  uint uVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  
  uVar2 = (uint)*(undefined8 *)PTR_DAT_140009800;
  if (uVar2 == 0xffffffff) {
    uVar3 = 0;
    do {
      uVar2 = (uint)uVar3;
      uVar3 = (ulonglong)(uVar2 + 1);
    } while (*(longlong *)(PTR_DAT_140009800 + uVar3 * 8) != 0);
  }
  if (uVar2 != 0) {
    puVar4 = (undefined8 *)(PTR_DAT_140009800 + (ulonglong)uVar2 * 8);
    puVar1 = (undefined8 *)
             (PTR_DAT_140009800 + ((ulonglong)uVar2 - (ulonglong)(uVar2 - 1)) * 8 + -8);
    do {
      (*(code *)*puVar4)();
      puVar4 = puVar4 + -1;
    } while (puVar4 != puVar1);
  }
  FUN_140001440(FUN_1400014d0);
  return;
}




void FUN_1400015a0(void)

{
  if (DAT_14000c030 == 0) {
    DAT_14000c030 = 1;
    FUN_140001520();
    return;
  }
  return;
}




undefined8 FUN_1400015c0(void)

{
  return 0;
}




undefined8 tls_callback_1(undefined8 param_1,uint param_2)

{
  if ((param_2 == 3) || (param_2 == 0)) {
    FUN_1400020a0(param_1,param_2);
    return 1;
  }
  return 1;
}




/* WARNING: Removing unreachable block (ram,0x00014000164b) */
/* WARNING: Removing unreachable block (ram,0x000140001650) */
/* WARNING: Removing unreachable block (ram,0x000140001658) */
/* WARNING: Removing unreachable block (ram,0x00014000165a) */
/* WARNING: Removing unreachable block (ram,0x000140001663) */

undefined8 tls_callback_0(undefined8 param_1,int param_2)

{
  if (*(int *)PTR_DAT_1400097e0 != 2) {
    *(undefined4 *)PTR_DAT_1400097e0 = 2;
  }
  if ((param_2 == 2) || (param_2 != 1)) {
    return 1;
  }
  FUN_1400020a0(param_1,1);
  return 1;
}




undefined8 FUN_140001690(void)

{
  return 0;
}




undefined8 FUN_1400016a0(undefined4 *param_1)

{
  double param6;
  double param5;
  double param4;
  char *param3;
  FILE *param0;
  char *param2;
  
  switch(*param_1) {
  default:
    param2 = "Unknown error";
    break;
  case 1:
    param2 = "Argument domain error (DOMAIN)";
    break;
  case 2:
    param2 = "Argument singularity (SIGN)";
    break;
  case 3:
    param2 = "Overflow range error (OVERFLOW)";
    break;
  case 4:
    param2 = "The result is too small to be represented (UNDERFLOW)";
    break;
  case 5:
    param2 = "Total loss of significance (TLOSS)";
    break;
  case 6:
    param2 = "Partial loss of significance (PLOSS)";
  }
  param6 = *(double *)(param_1 + 8);
  param5 = *(double *)(param_1 + 6);
  param4 = *(double *)(param_1 + 4);
  param3 = *(char **)(param_1 + 2);
  param0 = FUN_140007470(2);
  fprintf(param0,"_matherr(): %s in %s(%g, %g)  (retval=%g)\n",param2,param3,param4,param5,param6);
  return 0;
}




void FUN_1400017a0(void)

{
  return;
}




void FUN_1400017b0(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  FILE *pFVar1;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  pFVar1 = FUN_140007470(2);
  fwrite("Mingw-w64 runtime failure:\n",1,0x1b,pFVar1);
  pFVar1 = FUN_140007470(2);
  vfprintf(pFVar1,param_1,(va_list)&local_res10);
                    /* WARNING: Subroutine does not return */
  abort();
}




void FUN_140001820(ulonglong param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  BOOL BVar1;
  DWORD DVar2;
  ulonglong *puVar3;
  IMAGE_SECTION_HEADER *pIVar4;
  undefined4 *puVar5;
  IMAGE_DOS_HEADER *pIVar6;
  SIZE_T SVar7;
  PDWORD lpflOldProtect;
  longlong lVar8;
  undefined8 uVar9;
  uint uVar10;
  _MEMORY_BASIC_INFORMATION local_58;
  
  lVar8 = (longlong)(int)DAT_14000c0a4;
  if ((int)DAT_14000c0a4 < 1) {
    lVar8 = 0;
  }
  else {
    param_4 = 0;
    puVar3 = (ulonglong *)(DAT_14000c0a8 + 0x18);
    do {
      param_3 = *puVar3;
      if ((param_3 <= param_1) && (param_3 = param_3 + *(uint *)(puVar3[1] + 8), param_1 < param_3))
      {
        return;
      }
      uVar10 = (int)param_4 + 1;
      param_4 = (ulonglong)uVar10;
      puVar3 = puVar3 + 5;
    } while (uVar10 != DAT_14000c0a4);
  }
  pIVar4 = FUN_1400022d0(param_1);
  if (pIVar4 == (IMAGE_SECTION_HEADER *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_1400017b0("Address %p has no image-section",param_1,param_3,param_4);
  }
  lVar8 = lVar8 * 0x28;
  puVar5 = (undefined4 *)(DAT_14000c0a8 + lVar8);
  *(IMAGE_SECTION_HEADER **)(puVar5 + 8) = pIVar4;
  *puVar5 = 0;
  pIVar6 = FUN_140002410();
  uVar10 = pIVar4->VirtualAddress;
  *(char **)(DAT_14000c0a8 + 0x18 + lVar8) = pIVar6->e_magic + uVar10;
  SVar7 = VirtualQuery(pIVar6->e_magic + uVar10,&local_58,0x30);
  if (SVar7 == 0) {
                    /* WARNING: Subroutine does not return */
    FUN_1400017b0("  VirtualQuery failed for %d bytes at address %p",
                  (ulonglong)(pIVar4->Misc).PhysicalAddress,
                  *(undefined8 *)(DAT_14000c0a8 + 0x18 + lVar8),param_4);
  }
  if (((local_58.Protect - 4 & 0xfffffffb) != 0) && ((local_58.Protect - 0x40 & 0xffffffbf) != 0)) {
    uVar9 = 0x40;
    if (local_58.Protect == 2) {
      uVar9 = 4;
    }
    lpflOldProtect = (PDWORD)(lVar8 + DAT_14000c0a8);
    *(PVOID *)(lpflOldProtect + 2) = local_58.BaseAddress;
    *(SIZE_T *)(lpflOldProtect + 4) = local_58.RegionSize;
    BVar1 = VirtualProtect(local_58.BaseAddress,local_58.RegionSize,(DWORD)uVar9,lpflOldProtect);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
                    /* WARNING: Subroutine does not return */
      FUN_1400017b0("  VirtualProtect failed with code 0x%x",(ulonglong)DVar2,uVar9,lpflOldProtect);
    }
  }
  DAT_14000c0a4 = DAT_14000c0a4 + 1;
  return;
}




void FUN_140001990(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4)

{
  byte bVar1;
  ushort uVar2;
  DWORD flNewProtect;
  uint uVar3;
  int iVar4;
  SIZE_T dwSize;
  LPVOID lpAddress;
  longlong lVar5;
  undefined *puVar6;
  undefined *puVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong *puVar10;
  DWORD *pDVar11;
  uint uVar12;
  ulonglong uVar13;
  uint *puVar14;
  int *piVar15;
  longlong lVar16;
  int *piVar17;
  uint *puVar18;
  int iVar19;
  undefined8 auStack_90 [5];
  longlong alStack_68 [2];
  undefined1 auStack_58 [12];
  DWORD local_4c [3];
  
  if (DAT_14000c0a0 != 0) {
    return;
  }
  DAT_14000c0a0 = 1;
  auStack_90[0] = 0x1400019d7;
  FUN_140002350();
  auStack_90[0] = 0x1400019ee;
  uVar9 = FUN_1400025a0();
  puVar7 = PTR_IMAGE_DOS_HEADER_140009840;
  puVar6 = PTR_DAT_140009810;
  DAT_14000c0a4 = 0;
  lVar5 = -uVar9;
  DAT_14000c0a8 = auStack_58 + lVar5;
  if ((longlong)PTR_DAT_140009810 - (longlong)PTR_DAT_140009820 < 8) {
    DAT_14000c0a4 = 0;
    return;
  }
  uVar9 = (ulonglong)*(uint *)PTR_DAT_140009820;
  piVar15 = (int *)PTR_DAT_140009820;
  if ((longlong)PTR_DAT_140009810 - (longlong)PTR_DAT_140009820 < 0xc) {
LAB_140001a2d:
    if (*piVar15 == 0) {
      uVar8 = piVar15[1];
LAB_140001a3a:
      if (uVar8 == 0) {
        uVar8 = piVar15[2];
        if (uVar8 != 1) {
                    /* WARNING: Subroutine does not return */
          *(undefined **)((longlong)auStack_90 + lVar5) = &UNK_140001cec;
          FUN_1400017b0("  Unknown pseudo relocation protocol version %d.\n",(ulonglong)uVar8,
                        param_3,param_4);
        }
        puVar14 = (uint *)(piVar15 + 3);
        if (PTR_DAT_140009810 <= puVar14) {
          DAT_14000c0a4 = 0;
          return;
        }
        do {
          while( true ) {
            uVar8 = puVar14[2];
            puVar10 = (ulonglong *)(puVar7 + *puVar14);
            uVar13 = (ulonglong)uVar8 & 0xff;
            uVar9 = *puVar10;
            puVar18 = (uint *)(puVar7 + puVar14[1]);
            uVar12 = (uint)uVar13;
            if (uVar12 != 0x20) break;
            uVar3 = *puVar18;
            if ((int)uVar3 < 0) {
              lVar16 = ((ulonglong)uVar3 | 0xffffffff00000000) - (longlong)puVar10;
            }
            else {
              lVar16 = (ulonglong)uVar3 - (longlong)puVar10;
            }
            lVar16 = lVar16 + uVar9;
            if (((uVar8 & 0xc0) == 0) && ((0xffffffff < lVar16 || (lVar16 < -0x80000000))))
            goto LAB_140001b13;
            *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001c3f;
            FUN_140001820((ulonglong)puVar18,(ulonglong)(uVar8 & 0xc0),param_3,uVar9);
            *puVar18 = (uint)lVar16;
LAB_140001ac2:
            puVar14 = puVar14 + 3;
            if (puVar6 <= puVar14) goto LAB_140001ba0;
          }
          if (0x20 < uVar12) {
            if (uVar12 != 0x40) {
LAB_140001cd2:
                    /* WARNING: Subroutine does not return */
              *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001ce0;
              FUN_1400017b0("  Unknown pseudo relocation bit size %d.\n",uVar13,param_3,uVar9);
            }
            lVar16 = (*(longlong *)puVar18 - (longlong)puVar10) + uVar9;
            if ((uVar8 & 0xc0) == 0) {
              uVar12 = 0;
              if (-1 < lVar16) goto LAB_140001b13;
            }
            else {
              *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001c58;
              FUN_140001820((ulonglong)puVar18,(ulonglong)uVar8,param_3,uVar9);
              *(longlong *)puVar18 = lVar16;
            }
            goto LAB_140001ac2;
          }
          if (uVar12 != 8) {
            if (uVar12 != 0x10) goto LAB_140001cd2;
            uVar2 = (ushort)*puVar18;
            if ((short)uVar2 < 0) {
              lVar16 = ((ulonglong)uVar2 | 0xffffffffffff0000) - (longlong)puVar10;
            }
            else {
              lVar16 = (ulonglong)uVar2 - (longlong)puVar10;
            }
            lVar16 = lVar16 + uVar9;
            if (((uVar8 & 0xc0) == 0) && ((lVar16 < -0x8000 || (0xffff < lVar16))))
            goto LAB_140001b13;
            *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001abf;
            FUN_140001820((ulonglong)puVar18,(ulonglong)(uVar8 & 0xc0),param_3,uVar9);
            *(ushort *)puVar18 = (ushort)lVar16;
            goto LAB_140001ac2;
          }
          bVar1 = (byte)*puVar18;
          if ((char)bVar1 < '\0') {
            lVar16 = ((ulonglong)bVar1 | 0xffffffffffffff00) - (longlong)puVar10;
          }
          else {
            lVar16 = (ulonglong)bVar1 - (longlong)puVar10;
          }
          lVar16 = lVar16 + uVar9;
          if (((uVar8 & 0xc0) == 0) && ((0xff < lVar16 || (lVar16 < -0x80)))) {
LAB_140001b13:
            *(longlong *)((longlong)alStack_68 + lVar5) = lVar16;
                    /* WARNING: Subroutine does not return */
            *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001b29;
            FUN_1400017b0("%d bit pseudo relocation at %p out of range, targeting %p, yielding the value %p.\n"
                          ,(ulonglong)uVar12,puVar18,uVar9);
          }
          puVar14 = puVar14 + 3;
          *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001b8e;
          FUN_140001820((ulonglong)puVar18,(ulonglong)(uVar8 & 0xc0),param_3,uVar9);
          *(byte *)puVar18 = (byte)lVar16;
        } while (puVar14 < puVar6);
        goto LAB_140001ba0;
      }
    }
  }
  else if (*(uint *)PTR_DAT_140009820 == 0) {
    uVar8 = *(uint *)(PTR_DAT_140009820 + 4);
    uVar9 = (ulonglong)(uVar8 | *(uint *)(PTR_DAT_140009820 + 8));
    if ((uVar8 | *(uint *)(PTR_DAT_140009820 + 8)) == 0) {
      piVar15 = (int *)(PTR_DAT_140009820 + 0xc);
      goto LAB_140001a2d;
    }
    goto LAB_140001a3a;
  }
  if (PTR_DAT_140009810 <= piVar15) {
    DAT_14000c0a4 = 0;
    return;
  }
  do {
    puVar14 = (uint *)(piVar15 + 1);
    iVar19 = *piVar15;
    piVar15 = piVar15 + 2;
    piVar17 = (int *)(puVar7 + *puVar14);
    iVar4 = *piVar17;
    *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001cc6;
    FUN_140001820((ulonglong)piVar17,uVar9,param_3,param_4);
    *piVar17 = iVar19 + iVar4;
  } while (piVar15 < puVar6);
LAB_140001ba0:
  if (0 < DAT_14000c0a4) {
    lVar16 = 0;
    iVar19 = 0;
    do {
      pDVar11 = (DWORD *)(DAT_14000c0a8 + lVar16);
      flNewProtect = *pDVar11;
      if (flNewProtect != 0) {
        dwSize = *(SIZE_T *)(pDVar11 + 4);
        lpAddress = *(LPVOID *)(pDVar11 + 2);
        *(undefined8 *)((longlong)auStack_90 + lVar5) = 0x140001bdf;
        VirtualProtect(lpAddress,dwSize,flNewProtect,local_4c);
      }
      iVar19 = iVar19 + 1;
      lVar16 = lVar16 + 0x28;
    } while (iVar19 < DAT_14000c0a4);
  }
  return;
}




void FUN_140001d30(undefined8 param_1)

{
  DAT_14000c0b0 = param_1;
  __setusermatherr();
  return;
}




undefined8 FUN_140001d40(undefined8 *param_1)

{
  uint uVar1;
  code *extraout_RAX;
  code *pcVar2;
  undefined8 uVar3;
  code *extraout_RAX_00;
  code *extraout_RAX_01;
  code *extraout_RAX_02;
  
  uVar1 = *(uint *)*param_1;
  if (((uVar1 & 0x20ffffff) == 0x20474343) && ((((uint *)*param_1)[1] & 1) == 0)) {
    return 0xffffffff;
  }
  if (0xc0000096 < uVar1) goto LAB_140001db7;
  if (uVar1 < 0xc000008c) {
    if (uVar1 == 0xc0000005) {
      signal(0xb);
      if (extraout_RAX_02 == (code *)0x1) {
        signal(0xb);
        return 0xffffffff;
      }
      if (extraout_RAX_02 != (code *)0x0) {
        (*extraout_RAX_02)(0xb);
        return 0xffffffff;
      }
      goto LAB_140001db7;
    }
    if (uVar1 < 0xc0000006) {
      if (uVar1 == 0x80000002) {
        return 0xffffffff;
      }
      goto LAB_140001db7;
    }
    if (uVar1 == 0xc0000008) {
      return 0xffffffff;
    }
    if (uVar1 != 0xc000001d) goto LAB_140001db7;
switchD_140001d91_caseD_c0000096:
    signal(4);
    if (extraout_RAX_00 == (code *)0x1) {
      signal(4);
    }
    else {
      if (extraout_RAX_00 == (code *)0x0) goto LAB_140001db7;
      (*extraout_RAX_00)(4);
    }
  }
  else {
    switch(uVar1) {
    case 0xc000008d:
    case 0xc000008e:
    case 0xc000008f:
    case 0xc0000090:
    case 0xc0000091:
    case 0xc0000093:
      signal(8);
      pcVar2 = extraout_RAX;
      if (extraout_RAX == (code *)0x1) {
        signal(8);
        FUN_1400017a0();
        return 0xffffffff;
      }
      break;
    default:
      goto switchD_140001d91_caseD_c0000092;
    case 0xc0000094:
      signal(8);
      pcVar2 = extraout_RAX_01;
      if (extraout_RAX_01 == (code *)0x1) {
        signal(8);
        return 0xffffffff;
      }
      break;
    case 0xc0000096:
      goto switchD_140001d91_caseD_c0000096;
    }
    if (pcVar2 == (code *)0x0) {
LAB_140001db7:
      if (DAT_14000c0d0 == (code *)0x0) {
        return 0;
      }
                    /* WARNING: Could not recover jumptable at 0x000140001dcc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar3 = (*DAT_14000c0d0)(param_1);
      return uVar3;
    }
    (*pcVar2)(8);
  }
switchD_140001d91_caseD_c0000092:
  return 0xffffffff;
}




void FUN_140001f00(void)

{
  DWORD *pDVar1;
  DWORD DVar2;
  LPVOID pvVar3;
  
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
  for (pDVar1 = DAT_14000c0e0; pDVar1 != (DWORD *)0x0; pDVar1 = *(DWORD **)(pDVar1 + 4)) {
    pvVar3 = TlsGetValue(*pDVar1);
    DVar2 = GetLastError();
    if ((pvVar3 != (LPVOID)0x0) && (DVar2 == 0)) {
      (**(code **)(pDVar1 + 2))(pvVar3);
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000140001f74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
  return;
}




undefined8 FUN_140001f80(undefined4 param_1,undefined8 param_2)

{
  undefined4 *puVar1;
  
  if (DAT_14000c0e8 != 0) {
    puVar1 = calloc(1,0x18);
    if (puVar1 == (undefined4 *)0x0) {
      return 0xffffffff;
    }
    *(undefined8 *)(puVar1 + 2) = param_2;
    *puVar1 = param_1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
    *(undefined4 **)(puVar1 + 4) = DAT_14000c0e0;
    DAT_14000c0e0 = puVar1;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
  }
  return 0;
}




undefined8 FUN_140002000(int param_1)

{
  int *piVar1;
  int *_Memory;
  int *piVar2;
  
  if (DAT_14000c0e8 == 0) {
    return 0;
  }
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
  if (DAT_14000c0e0 != (int *)0x0) {
    piVar1 = DAT_14000c0e0;
    piVar2 = (int *)0x0;
    while (_Memory = piVar1, piVar1 = *(int **)(_Memory + 4), *_Memory != param_1) {
      if (piVar1 == (int *)0x0) goto LAB_140002073;
      piVar2 = _Memory;
    }
    if (piVar2 == (int *)0x0) {
      DAT_14000c0e0 = piVar1;
    }
    else {
      *(int **)(piVar2 + 4) = piVar1;
    }
    free(_Memory);
  }
LAB_140002073:
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
  return 0;
}




undefined8 FUN_1400020a0(undefined8 param_1,uint param_2)

{
  void *pvVar1;
  void *_Memory;
  
  if (param_2 == 2) {
    FUN_1400017a0();
    return 1;
  }
  if (param_2 < 3) {
    if (param_2 == 0) {
      if (DAT_14000c0e8 != 0) {
        FUN_140001f00();
      }
      if (DAT_14000c0e8 == 1) {
        DAT_14000c0e8 = 1;
        _Memory = DAT_14000c0e0;
        while (_Memory != (void *)0x0) {
          pvVar1 = *(void **)((longlong)_Memory + 0x10);
          free(_Memory);
          _Memory = pvVar1;
        }
        DAT_14000c0e0 = (void *)0x0;
        DAT_14000c0e8 = 0;
        DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
      }
    }
    else {
      if (DAT_14000c0e8 == 0) {
        InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_14000c100);
      }
      DAT_14000c0e8 = 1;
    }
  }
  else if ((param_2 == 3) && (DAT_14000c0e8 != 0)) {
    FUN_140001f00();
  }
  return 1;
}




bool FUN_1400021a0(short *param_1)

{
  if ((*param_1 == 0x5a4d) &&
     (*(int *)((longlong)param_1 + (longlong)*(int *)(param_1 + 0x1e)) == 0x4550)) {
    return (short)((int *)((longlong)param_1 + (longlong)*(int *)(param_1 + 0x1e)))[6] == 0x20b;
  }
  return false;
}




longlong FUN_1400021d0(longlong param_1,ulonglong param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  
  lVar3 = param_1 + *(int *)(param_1 + 0x3c);
  lVar2 = lVar3 + 0x18 + (ulonglong)*(ushort *)(lVar3 + 0x14);
  if (*(ushort *)(lVar3 + 6) != 0) {
    lVar1 = lVar2 + 0x28;
    do {
      if ((*(uint *)(lVar2 + 0xc) <= param_2) &&
         (param_2 < *(uint *)(lVar2 + 0xc) + *(int *)(lVar2 + 8))) {
        return lVar2;
      }
      lVar2 = lVar2 + 0x28;
    } while (lVar2 != lVar1 + (ulonglong)(*(ushort *)(lVar3 + 6) - 1) * 0x28);
  }
  return 0;
}




IMAGE_SECTION_HEADER * FUN_140002220(char *param_1)

{
  IMAGE_SECTION_HEADER *pIVar1;
  int iVar2;
  size_t sVar3;
  int *piVar4;
  IMAGE_SECTION_HEADER *_Str1;
  
  sVar3 = strlen(param_1);
  if (sVar3 < 9) {
    if (((*(short *)PTR_IMAGE_DOS_HEADER_140009840 != 0x5a4d) ||
        (piVar4 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                         *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar4 != 0x4550)) ||
       ((short)piVar4[6] != 0x20b)) {
      return (IMAGE_SECTION_HEADER *)0x0;
    }
    _Str1 = (IMAGE_SECTION_HEADER *)((longlong)piVar4 + (ulonglong)*(ushort *)(piVar4 + 5) + 0x18);
    if (*(ushort *)((longlong)piVar4 + 6) != 0) {
      pIVar1 = _Str1 + (ulonglong)(*(ushort *)((longlong)piVar4 + 6) - 1) + 1;
      do {
        iVar2 = strncmp(_Str1->Name,param_1,8);
        if (iVar2 == 0) {
          return _Str1;
        }
        _Str1 = _Str1 + 1;
      } while (_Str1 != pIVar1);
    }
  }
  return (IMAGE_SECTION_HEADER *)0x0;
}




IMAGE_SECTION_HEADER * FUN_1400022d0(longlong param_1)

{
  IMAGE_SECTION_HEADER *pIVar1;
  IMAGE_SECTION_HEADER *pIVar2;
  int *piVar3;
  
  if (((*(short *)PTR_IMAGE_DOS_HEADER_140009840 != 0x5a4d) ||
      (piVar3 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                       *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar3 != 0x4550)) ||
     ((short)piVar3[6] != 0x20b)) {
    return (IMAGE_SECTION_HEADER *)0x0;
  }
  pIVar2 = (IMAGE_SECTION_HEADER *)((longlong)piVar3 + (ulonglong)*(ushort *)(piVar3 + 5) + 0x18);
  if (*(ushort *)((longlong)piVar3 + 6) != 0) {
    pIVar1 = pIVar2 + (ulonglong)(*(ushort *)((longlong)piVar3 + 6) - 1) + 1;
    do {
      if (((ulonglong)(uint)pIVar2->VirtualAddress <=
           (ulonglong)(param_1 - (longlong)PTR_IMAGE_DOS_HEADER_140009840)) &&
         ((ulonglong)(param_1 - (longlong)PTR_IMAGE_DOS_HEADER_140009840) <
          (ulonglong)(pIVar2->VirtualAddress + (pIVar2->Misc).PhysicalAddress))) {
        return pIVar2;
      }
      pIVar2 = pIVar2 + 1;
    } while (pIVar2 != pIVar1);
  }
  return (IMAGE_SECTION_HEADER *)0x0;
}




undefined8 FUN_140002350(void)

{
  int *piVar1;
  
  if (((*(short *)PTR_IMAGE_DOS_HEADER_140009840 == 0x5a4d) &&
      (piVar1 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                       *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar1 == 0x4550)) &&
     ((short)piVar1[6] == 0x20b)) {
    return (ulonglong)*(ushort *)((longlong)piVar1 + 6);
  }
  return 0;
}




/* WARNING: Enum "SectionFlags": Some values do not have unique names */

IMAGE_SECTION_HEADER * FUN_140002390(longlong param_1)

{
  IMAGE_SECTION_HEADER *pIVar1;
  IMAGE_SECTION_HEADER *pIVar2;
  int *piVar3;
  
  if (((*(short *)PTR_IMAGE_DOS_HEADER_140009840 != 0x5a4d) ||
      (piVar3 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                       *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar3 != 0x4550)) ||
     ((short)piVar3[6] != 0x20b)) {
    return (IMAGE_SECTION_HEADER *)0x0;
  }
  pIVar2 = (IMAGE_SECTION_HEADER *)((longlong)piVar3 + (ulonglong)*(ushort *)(piVar3 + 5) + 0x18);
  if (*(ushort *)((longlong)piVar3 + 6) != 0) {
    pIVar1 = pIVar2 + (ulonglong)(*(ushort *)((longlong)piVar3 + 6) - 1) + 1;
    do {
      if ((pIVar2->Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0) {
        if (param_1 == 0) {
          return pIVar2;
        }
        param_1 = param_1 + -1;
      }
      pIVar2 = pIVar2 + 1;
    } while (pIVar1 != pIVar2);
  }
  return (IMAGE_SECTION_HEADER *)0x0;
}




IMAGE_DOS_HEADER * FUN_140002410(void)

{
  IMAGE_DOS_HEADER *pIVar1;
  
  if ((*(short *)PTR_IMAGE_DOS_HEADER_140009840 != 0x5a4d) ||
     (*(int *)(PTR_IMAGE_DOS_HEADER_140009840 + *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)) !=
      0x4550)) {
    return (IMAGE_DOS_HEADER *)0x0;
  }
  pIVar1 = (IMAGE_DOS_HEADER *)0x0;
  if ((short)*(int *)((longlong)
                      (PTR_IMAGE_DOS_HEADER_140009840 +
                      *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)) + 0x18) == 0x20b) {
    pIVar1 = (IMAGE_DOS_HEADER *)PTR_IMAGE_DOS_HEADER_140009840;
  }
  return pIVar1;
}




uint FUN_140002450(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  int *piVar3;
  
  if (((*(short *)PTR_IMAGE_DOS_HEADER_140009840 == 0x5a4d) &&
      (piVar3 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                       *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar3 == 0x4550)) &&
     ((short)piVar3[6] == 0x20b)) {
    lVar2 = (longlong)piVar3 + (ulonglong)*(ushort *)(piVar3 + 5) + 0x18;
    if (*(ushort *)((longlong)piVar3 + 6) != 0) {
      lVar1 = lVar2 + 0x28;
      while (((ulonglong)(param_1 - (longlong)PTR_IMAGE_DOS_HEADER_140009840) <
              (ulonglong)*(uint *)(lVar2 + 0xc) ||
             ((ulonglong)(*(uint *)(lVar2 + 0xc) + *(int *)(lVar2 + 8)) <=
              (ulonglong)(param_1 - (longlong)PTR_IMAGE_DOS_HEADER_140009840)))) {
        lVar2 = lVar2 + 0x28;
        if (lVar2 == lVar1 + (ulonglong)(*(ushort *)((longlong)piVar3 + 6) - 1) * 0x28) {
          return 0;
        }
      }
      return ~*(uint *)(lVar2 + 0x24) >> 0x1f;
    }
  }
  return 0;
}




char * FUN_1400024e0(int param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  undefined *puVar3;
  int *piVar4;
  longlong lVar5;
  
  if ((((*(short *)PTR_IMAGE_DOS_HEADER_140009840 == 0x5a4d) &&
       (piVar4 = (int *)(PTR_IMAGE_DOS_HEADER_140009840 +
                        *(int *)(PTR_IMAGE_DOS_HEADER_140009840 + 0x3c)), *piVar4 == 0x4550)) &&
      ((short)piVar4[6] == 0x20b)) && (uVar2 = (ulonglong)(uint)piVar4[0x24], piVar4[0x24] != 0)) {
    lVar5 = (longlong)piVar4 + (ulonglong)*(ushort *)(piVar4 + 5) + 0x18;
    if (*(ushort *)((longlong)piVar4 + 6) != 0) {
      lVar1 = lVar5 + 0x28;
      while ((uVar2 < *(uint *)(lVar5 + 0xc) ||
             (*(uint *)(lVar5 + 0xc) + *(int *)(lVar5 + 8) <= uVar2))) {
        lVar5 = lVar5 + 0x28;
        if (lVar1 + (ulonglong)(*(ushort *)((longlong)piVar4 + 6) - 1) * 0x28 == lVar5) {
          return (char *)0x0;
        }
      }
      for (puVar3 = PTR_IMAGE_DOS_HEADER_140009840 + uVar2;
          (*(int *)(puVar3 + 4) != 0 || (*(int *)(puVar3 + 0xc) != 0)); puVar3 = puVar3 + 0x14) {
        if (param_1 < 1) {
          return PTR_IMAGE_DOS_HEADER_140009840 + *(uint *)(puVar3 + 0xc);
        }
        param_1 = param_1 + -1;
      }
      return (char *)0x0;
    }
  }
  return (char *)0x0;
}




ulonglong FUN_1400025a0(void)

{
  ulonglong in_RAX;
  ulonglong uVar1;
  undefined8 *puVar2;
  undefined8 local_res8 [4];
  
  puVar2 = local_res8;
  uVar1 = in_RAX;
  if (0xfff < in_RAX) {
    do {
      puVar2 = puVar2 + -0x200;
      *puVar2 = *puVar2;
      uVar1 = uVar1 - 0x1000;
    } while (0x1000 < uVar1);
  }
  *(undefined8 *)((longlong)puVar2 - uVar1) = *(undefined8 *)((longlong)puVar2 - uVar1);
  return in_RAX;
}




int FUN_1400025e0(FILE *param_1,ushort *param_2,double *param_3)

{
  int iVar1;
  
  FUN_140007370(param_1);
  iVar1 = FUN_1400041a0(0x6000,param_1,0,param_2,param_3);
  FUN_1400073e0(param_1);
  return iVar1;
}




void FUN_140002630(wchar_t param_1,undefined8 *param_2)

{
  int iVar1;
  
  if (((*(uint *)(param_2 + 1) & 0x4000) != 0) ||
     (iVar1 = *(int *)((longlong)param_2 + 0x24), iVar1 < *(int *)(param_2 + 5))) {
    if ((*(uint *)(param_2 + 1) & 0x2000) != 0) {
      fputwc(param_1,(FILE *)*param_2);
      *(int *)((longlong)param_2 + 0x24) = *(int *)((longlong)param_2 + 0x24) + 1;
      return;
    }
    iVar1 = *(int *)((longlong)param_2 + 0x24);
    *(wchar_t *)((longlong)&((FILE *)*param_2)->_ptr + (longlong)iVar1 * 2) = param_1;
  }
  *(int *)((longlong)param_2 + 0x24) = iVar1 + 1;
  return;
}




void FUN_140002690(byte *param_1,uint param_2,undefined8 *param_3)

{
  uint uVar1;
  uint uVar2;
  FILE *param0;
  int iVar3;
  size_t sVar4;
  longlong lVar5;
  uint uVar6;
  byte local_60 [8];
  wchar_t local_58 [20];
  
  uVar1 = *(uint *)(param_3 + 2);
  uVar6 = uVar1;
  if ((int)param_2 <= (int)uVar1) {
    uVar6 = param_2;
  }
  uVar2 = *(uint *)(param_3 + 1);
  iVar3 = *(int *)((longlong)param_3 + 0xc);
  if (-1 < (int)uVar1) {
    param_2 = uVar6;
  }
  if ((~uVar2 & 0x6000) == 0) {
    param0 = (FILE *)*param_3;
    if ((int)param_2 < iVar3) {
      if ((uVar2 & 0x400) == 0) {
        iVar3 = fwprintf(param0,L"%*.*S",iVar3,param_2,(wchar_t *)param_1);
      }
      else {
        iVar3 = fwprintf(param0,L"%-*.*S",iVar3,param_2,(wchar_t *)param_1);
      }
    }
    else {
      iVar3 = fwprintf(param0,L"%.*S",param_2,(wchar_t *)param_1);
    }
    if (0 < iVar3) {
      *(int *)((longlong)param_3 + 0x24) = *(int *)((longlong)param_3 + 0x24) + iVar3;
    }
    *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
    return;
  }
  if ((int)param_2 < iVar3) {
    if ((uVar2 & 0x400) == 0) {
      *(uint *)((longlong)param_3 + 0xc) = (iVar3 - param_2) + -1;
      do {
        FUN_140002630(L' ',param_3);
        iVar3 = *(int *)((longlong)param_3 + 0xc);
        *(int *)((longlong)param_3 + 0xc) = iVar3 + -1;
      } while (iVar3 != 0);
    }
    else {
      *(uint *)((longlong)param_3 + 0xc) = iVar3 - param_2;
    }
  }
  else {
    *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
  }
  if (0 < (int)param_2) {
    do {
      local_60[0] = 0;
      local_60[1] = 0;
      local_60[2] = 0;
      local_60[3] = 0;
      local_60[4] = 0;
      local_60[5] = 0;
      local_60[6] = 0;
      local_60[7] = 0;
      param_2 = param_2 - 1;
      sVar4 = strlen((char *)param_1);
      lVar5 = FUN_1400075f0(local_58,param_1,sVar4,local_60);
      if (lVar5 == 0) break;
      if (lVar5 < 0) {
        local_58[0] = (wchar_t)(char)*param_1;
        lVar5 = 1;
      }
      param_1 = param_1 + lVar5;
      FUN_140002630(local_58[0],param_3);
    } while (param_2 != 0);
  }
  while (iVar3 = *(int *)((longlong)param_3 + 0xc), *(int *)((longlong)param_3 + 0xc) = iVar3 + -1,
        0 < iVar3) {
    FUN_140002630(L' ',param_3);
  }
  return;
}




void FUN_140002810(int param_1,longlong param_2,undefined8 *param_3)

{
  uint uVar1;
  byte bVar2;
  longlong lVar3;
  byte *pbVar4;
  byte local_c [4];
  
  uVar1 = *(uint *)(param_3 + 1);
  *(undefined4 *)(param_3 + 2) = 0xffffffff;
  if (param_1 == 0) {
    bVar2 = 0x2b;
    if ((uVar1 & 0x100) == 0) {
      if ((uVar1 & 0x40) == 0) {
        pbVar4 = local_c;
      }
      else {
        pbVar4 = local_c + 1;
        local_c[0] = 0x20;
      }
      goto LAB_14000284c;
    }
  }
  else {
    bVar2 = 0x2d;
  }
  pbVar4 = local_c + 1;
  local_c[0] = bVar2;
LAB_14000284c:
  lVar3 = 0;
  do {
    pbVar4[lVar3] = *(byte *)(param_2 + lVar3) & 0xdf | (byte)uVar1 & 0x20;
    lVar3 = lVar3 + 1;
  } while (lVar3 != 3);
  FUN_140002690(local_c,((int)pbVar4 + 3) - (int)local_c,param_3);
  return;
}




void FUN_1400028b0(undefined8 *param_1)

{
  lconv *plVar1;
  longlong lVar2;
  wchar_t local_22;
  byte local_20 [8];
  
  if (*(int *)((longlong)param_1 + 0x14) == -3) {
    local_20[0] = 0;
    local_20[1] = 0;
    local_20[2] = 0;
    local_20[3] = 0;
    local_20[4] = 0;
    local_20[5] = 0;
    local_20[6] = 0;
    local_20[7] = 0;
    plVar1 = localeconv();
    lVar2 = FUN_1400075f0(&local_22,(byte *)plVar1->decimal_point,0x10,local_20);
    if ((int)lVar2 < 1) {
      local_22 = *(wchar_t *)(param_1 + 3);
    }
    else {
      *(wchar_t *)(param_1 + 3) = local_22;
    }
    *(int *)((longlong)param_1 + 0x14) = (int)lVar2;
  }
  else {
    local_22 = *(wchar_t *)(param_1 + 3);
  }
  if (local_22 == L'\0') {
    local_22 = L'.';
  }
  FUN_140002630(local_22,param_1);
  return;
}




void FUN_140002930(char *param_1,undefined8 *param_2)

{
  uint uVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (param_1 == (char *)0x0) {
    param_1 = "(null)";
  }
  if (*(int *)(param_2 + 2) < 0) {
    sVar3 = strlen(param_1);
    uVar1 = (uint)sVar3;
  }
  else {
    uVar2 = FUN_1400072f0(param_1,(longlong)*(int *)(param_2 + 2));
    uVar1 = (uint)uVar2;
  }
  FUN_140002690((byte *)param_1,uVar1,param_2);
  return;
}




void FUN_140002980(uint param_1,ulonglong *param_2,uint param_3,uint *param_4,uint *param_5)

{
  uint uVar1;
  int iVar2;
  ushort uVar3;
  uint local_24;
  undefined8 local_20;
  ulonglong local_18;
  uint local_10;
  
  local_18 = *param_2;
  local_10 = (uint)param_2[1];
  uVar3 = (ushort)param_2[1] & 0x7fff;
  if ((local_10 & 0x7fff) == 0) {
    if ((int)local_18 == 0 && (int)(local_18 >> 0x20) == 0) {
      local_24 = 0;
      iVar2 = 0;
    }
    else {
      if ((longlong)local_18 < 0) goto LAB_1400029bd;
      local_24 = 2;
      iVar2 = -0x403d;
    }
  }
  else if (uVar3 == 0x7fff) {
    if ((local_18 & 0x7fffffff00000000) != 0 || (int)local_18 != 0) {
      local_24 = 4;
      iVar2 = 0;
      uVar1 = 0;
      goto LAB_1400029d5;
    }
    local_24 = 3;
    iVar2 = 0;
  }
  else {
LAB_1400029bd:
    local_24 = 1;
    iVar2 = (int)(short)(uVar3 + 0xbfc2);
  }
  uVar1 = local_10 & 0x8000;
LAB_1400029d5:
  *param_5 = uVar1;
  FUN_140004ea0((int *)&DAT_140008040,iVar2,(uint *)&local_18,&local_24,param_1,param_3,param_4,
                &local_20);
  return;
}




void FUN_140002a70(longlong param_1,uint param_2,undefined8 *param_3)

{
  wchar_t _Ch;
  uint uVar1;
  uint uVar2;
  FILE *param0;
  int iVar3;
  uint uVar4;
  longlong lVar5;
  
  uVar1 = *(uint *)(param_3 + 2);
  uVar4 = uVar1;
  if ((int)param_2 <= (int)uVar1) {
    uVar4 = param_2;
  }
  uVar2 = *(uint *)(param_3 + 1);
  iVar3 = *(int *)((longlong)param_3 + 0xc);
  if (-1 < (int)uVar1) {
    param_2 = uVar4;
  }
  if ((~uVar2 & 0x6000) == 0) {
    param0 = (FILE *)*param_3;
    if ((int)param_2 < iVar3) {
      if ((uVar2 & 0x400) == 0) {
        iVar3 = fwprintf(param0,L"%*.*s",iVar3,param_2,(char *)param_1);
      }
      else {
        iVar3 = fwprintf(param0,L"%-*.*s",iVar3,param_2,(char *)param_1);
      }
    }
    else {
      iVar3 = fwprintf(param0,L"%.*s",param_2,(char *)param_1);
    }
    if (0 < iVar3) {
      *(int *)((longlong)param_3 + 0x24) = *(int *)((longlong)param_3 + 0x24) + iVar3;
    }
    *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
    return;
  }
  if ((int)param_2 < iVar3) {
    *(uint *)((longlong)param_3 + 0xc) = iVar3 - param_2;
    if ((uVar2 & 0x400) == 0) {
      *(uint *)((longlong)param_3 + 0xc) = (iVar3 - param_2) + -1;
      do {
        FUN_140002630(L' ',param_3);
        iVar3 = *(int *)((longlong)param_3 + 0xc);
        *(int *)((longlong)param_3 + 0xc) = iVar3 + -1;
      } while (iVar3 != 0);
      if ((int)param_2 < 1) goto LAB_140002b88;
    }
    else if ((int)param_2 < 1) {
      *(int *)((longlong)param_3 + 0xc) = *(int *)((longlong)param_3 + 0xc) + -1;
      goto LAB_140002b95;
    }
  }
  else {
    *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
    if ((int)param_2 < 1) {
      *(undefined4 *)((longlong)param_3 + 0xc) = 0xfffffffe;
      return;
    }
  }
  lVar5 = 0;
  do {
    _Ch = *(wchar_t *)(param_1 + lVar5 * 2);
    if (_Ch == L'\0') break;
    if (((*(uint *)(param_3 + 1) & 0x4000) != 0) ||
       (iVar3 = *(int *)((longlong)param_3 + 0x24), iVar3 < *(int *)(param_3 + 5))) {
      if ((*(uint *)(param_3 + 1) & 0x2000) == 0) {
        iVar3 = *(int *)((longlong)param_3 + 0x24);
        *(wchar_t *)((longlong)&((FILE *)*param_3)->_ptr + (longlong)iVar3 * 2) = _Ch;
      }
      else {
        fputwc(_Ch,(FILE *)*param_3);
        iVar3 = *(int *)((longlong)param_3 + 0x24);
      }
    }
    lVar5 = lVar5 + 1;
    *(int *)((longlong)param_3 + 0x24) = iVar3 + 1;
  } while (0 < (int)(param_2 - (int)lVar5));
LAB_140002b88:
  while (iVar3 = *(int *)((longlong)param_3 + 0xc), *(int *)((longlong)param_3 + 0xc) = iVar3 + -1,
        0 < iVar3) {
LAB_140002b95:
    if (((*(uint *)(param_3 + 1) & 0x4000) != 0) ||
       (iVar3 = *(int *)((longlong)param_3 + 0x24), iVar3 < *(int *)(param_3 + 5))) {
      if ((*(uint *)(param_3 + 1) & 0x2000) == 0) {
        iVar3 = *(int *)((longlong)param_3 + 0x24);
        *(undefined2 *)((longlong)&((FILE *)*param_3)->_ptr + (longlong)iVar3 * 2) = 0x20;
      }
      else {
        fputwc(L' ',(FILE *)*param_3);
        iVar3 = *(int *)((longlong)param_3 + 0x24);
      }
    }
    *(int *)((longlong)param_3 + 0x24) = iVar3 + 1;
  }
  return;
}




void FUN_140002c40(int param_1,char *param_2,int param_3,undefined8 *param_4)

{
  char cVar1;
  int iVar2;
  wchar_t wVar3;
  int iVar4;
  uint uVar5;
  
  iVar2 = *(int *)((longlong)param_4 + 0xc);
  if (param_3 < 1) {
    if (iVar2 < 1) {
      if ((iVar2 != 0) || (-1 < *(int *)(param_4 + 2))) goto LAB_140002dc7;
      iVar2 = -*(int *)(param_4 + 2);
      *(int *)((longlong)param_4 + 0xc) = iVar2;
      if ((*(byte *)((longlong)param_4 + 9) & 8) != 0) goto LAB_140002c89;
LAB_140002ca4:
      if (param_1 == 0) {
        uVar5 = *(uint *)(param_4 + 1);
        if ((uVar5 & 0x1c0) != 0) {
          *(int *)((longlong)param_4 + 0xc) = iVar2 + -1;
          if ((iVar2 + -1 != 0) && ((uVar5 & 0x600) == 0)) goto LAB_140002ea3;
          goto LAB_140002cef;
        }
        if ((uVar5 & 0x600) == 0) {
          iVar2 = iVar2 + -1;
          goto LAB_140002ea6;
        }
        goto LAB_140002d10;
      }
      *(int *)((longlong)param_4 + 0xc) = iVar2 + -1;
      if ((iVar2 + -1 != 0) && ((*(uint *)(param_4 + 1) & 0x600) == 0)) {
LAB_140002ea3:
        iVar2 = iVar2 + -2;
LAB_140002ea6:
        *(int *)((longlong)param_4 + 0xc) = iVar2;
        do {
          FUN_140002630(L' ',param_4);
          iVar2 = *(int *)((longlong)param_4 + 0xc);
          *(int *)((longlong)param_4 + 0xc) = iVar2 + -1;
        } while (0 < iVar2);
        goto LAB_140002ce3;
      }
    }
    else {
      iVar4 = *(int *)(param_4 + 2);
      iVar2 = iVar2 + -1;
      if (iVar4 < iVar2) goto LAB_140002c7c;
LAB_140002dc7:
      *(undefined4 *)((longlong)param_4 + 0xc) = 0xffffffff;
      if (param_1 == 0) goto LAB_140002cec;
    }
LAB_140002de0:
    FUN_140002630(L'-',param_4);
  }
  else {
    if (iVar2 < param_3) {
      *(undefined4 *)((longlong)param_4 + 0xc) = 0xffffffff;
      if (((*(byte *)((longlong)param_4 + 9) & 0x10) != 0) && (*(short *)(param_4 + 4) != 0)) {
        iVar2 = -1;
LAB_140002f21:
        uVar5 = (param_3 + 2U) / 3;
        iVar4 = (uVar5 - 1) - iVar2;
        if (uVar5 != 1) {
          do {
            if (iVar2 < 1) goto LAB_140002ce3;
            iVar2 = iVar2 + -1;
            *(int *)((longlong)param_4 + 0xc) = iVar2;
          } while (iVar4 + iVar2 != 0);
        }
        goto LAB_140002ca0;
      }
    }
    else {
      iVar4 = *(int *)(param_4 + 2);
      iVar2 = iVar2 - param_3;
      if (iVar4 < iVar2) {
LAB_140002c7c:
        iVar2 = iVar2 - iVar4;
        *(int *)((longlong)param_4 + 0xc) = iVar2;
        if ((iVar4 < 1) && ((*(uint *)(param_4 + 1) & 0x800) == 0)) {
          if ((param_3 < 1) || ((*(uint *)(param_4 + 1) & 0x1000) == 0)) goto LAB_140002ca4;
        }
        else {
LAB_140002c89:
          iVar2 = iVar2 + -1;
          *(int *)((longlong)param_4 + 0xc) = iVar2;
          if ((param_3 < 1) || ((*(byte *)((longlong)param_4 + 9) & 0x10) == 0)) goto LAB_140002ca0;
        }
LAB_140002f97:
        if (*(short *)(param_4 + 4) != 0) goto LAB_140002f21;
      }
      else {
        *(undefined4 *)((longlong)param_4 + 0xc) = 0xffffffff;
        iVar2 = -1;
        if ((*(byte *)((longlong)param_4 + 9) & 0x10) != 0) goto LAB_140002f97;
      }
LAB_140002ca0:
      if (0 < iVar2) goto LAB_140002ca4;
    }
LAB_140002ce3:
    if (param_1 != 0) goto LAB_140002de0;
LAB_140002cec:
    uVar5 = *(uint *)(param_4 + 1);
LAB_140002cef:
    if ((uVar5 & 0x100) == 0) {
      if ((uVar5 & 0x40) != 0) {
        FUN_140002630(L' ',param_4);
      }
    }
    else {
      FUN_140002630(L'+',param_4);
    }
  }
LAB_140002d10:
  if ((0 < *(int *)((longlong)param_4 + 0xc)) && ((*(uint *)(param_4 + 1) & 0x600) == 0x200)) {
    *(int *)((longlong)param_4 + 0xc) = *(int *)((longlong)param_4 + 0xc) + -1;
    do {
      FUN_140002630(L'0',param_4);
      iVar2 = *(int *)((longlong)param_4 + 0xc);
      *(int *)((longlong)param_4 + 0xc) = iVar2 + -1;
    } while (0 < iVar2);
  }
  if (param_3 < 1) {
    FUN_140002630(L'0',param_4);
    iVar2 = *(int *)(param_4 + 2);
    if ((0 < iVar2) || ((*(byte *)((longlong)param_4 + 9) & 8) != 0)) goto LAB_140002e58;
    if (param_3 == 0) goto LAB_140002d99;
  }
  else {
    while( true ) {
      cVar1 = *param_2;
      wVar3 = L'0';
      if (cVar1 != '\0') {
        param_2 = param_2 + 1;
        wVar3 = (wchar_t)cVar1;
      }
      FUN_140002630(wVar3,param_4);
      param_3 = param_3 + -1;
      if (param_3 == 0) break;
      if ((((*(byte *)((longlong)param_4 + 9) & 0x10) != 0) && (*(short *)(param_4 + 4) != 0)) &&
         ((uint)(param_3 * -0x55555555) < 0x55555556)) {
        FUN_140002a70((longlong)(param_4 + 4),1,param_4);
      }
    }
    iVar2 = *(int *)(param_4 + 2);
    if (0 < iVar2) {
      FUN_1400028b0(param_4);
      goto LAB_140002e23;
    }
    param_3 = 0;
    if ((*(byte *)((longlong)param_4 + 9) & 8) == 0) {
LAB_140002d99:
      *(int *)(param_4 + 2) = iVar2 + -1;
      return;
    }
LAB_140002e58:
    FUN_1400028b0(param_4);
    if (param_3 == 0) goto LAB_140002e23;
    iVar2 = *(int *)(param_4 + 2);
  }
  *(int *)(param_4 + 2) = iVar2 + param_3;
  do {
    FUN_140002630(L'0',param_4);
    param_3 = param_3 + 1;
  } while (param_3 != 0);
LAB_140002e23:
  while (iVar2 = *(int *)(param_4 + 2), *(int *)(param_4 + 2) = iVar2 + -1, 0 < iVar2) {
    cVar1 = *param_2;
    wVar3 = L'0';
    if (cVar1 != '\0') {
      param_2 = param_2 + 1;
      wVar3 = (wchar_t)cVar1;
    }
    FUN_140002630(wVar3,param_4);
  }
  return;
}




void FUN_140003020(undefined1 (*param_1) [10],undefined8 *param_2)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 local_38 [2] [10];
  uint local_20;
  uint local_1c;
  
  uVar4 = *(uint *)(param_2 + 2);
  local_38[0] = *param_1;
  if ((int)uVar4 < 0) {
    *(undefined4 *)(param_2 + 2) = 6;
    uVar4 = 6;
  }
  pcVar1 = (char *)FUN_140002980(3,(ulonglong *)local_38,uVar4,&local_1c,&local_20);
  if (local_1c == 0xffff8000) {
    FUN_140002810(local_20,(longlong)pcVar1,param_2);
  }
  else {
    FUN_140002c40(local_20,pcVar1,local_1c,param_2);
    iVar2 = *(int *)((longlong)param_2 + 0xc);
    while( true ) {
      iVar3 = iVar2 + -1;
      *(int *)((longlong)param_2 + 0xc) = iVar3;
      if (iVar2 < 1) break;
      iVar2 = iVar3;
      if (((*(uint *)(param_2 + 1) & 0x4000) != 0) ||
         (iVar3 = *(int *)((longlong)param_2 + 0x24), iVar3 < *(int *)(param_2 + 5))) {
        if ((*(uint *)(param_2 + 1) & 0x2000) == 0) {
          iVar3 = *(int *)((longlong)param_2 + 0x24);
          *(undefined2 *)((longlong)&((FILE *)*param_2)->_ptr + (longlong)iVar3 * 2) = 0x20;
        }
        else {
          fputwc(L' ',(FILE *)*param_2);
          iVar3 = *(int *)((longlong)param_2 + 0x24);
          iVar2 = *(int *)((longlong)param_2 + 0xc);
        }
      }
      *(int *)((longlong)param_2 + 0x24) = iVar3 + 1;
    }
  }
  FUN_140004cf0((longlong)pcVar1);
  return;
}




void FUN_140003110(int param_1,ulonglong param_2,undefined8 *param_3)

{
  FILE *pFVar1;
  longlong lVar2;
  int iVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  ulonglong uVar7;
  byte bVar8;
  int iVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  byte *pbVar12;
  byte *pbVar13;
  byte *pbVar14;
  uint uVar15;
  byte bVar16;
  byte bVar17;
  byte *pbVar18;
  byte bVar19;
  int iVar20;
  int iVar21;
  bool bVar22;
  undefined1 auStack_78 [32];
  byte abStack_58 [8];
  byte *local_50;
  
  bVar19 = (byte)param_1;
  if (param_1 == 0x6f) {
    iVar20 = *(int *)(param_3 + 2);
    uVar15 = *(uint *)(param_3 + 1);
    if ((uVar15 & 0x1000) != 0) {
      bVar8 = 3;
      goto LAB_140003159;
    }
    iVar21 = *(int *)((longlong)param_3 + 0xc);
    uVar7 = FUN_1400025a0();
    bVar8 = 3;
    bVar17 = 7;
    puVar11 = auStack_78 + -uVar7;
    pbVar12 = abStack_58 + -uVar7;
LAB_140003265:
    puVar10 = puVar11;
    if (param_2 == 0) goto LAB_1400031b8;
LAB_14000326e:
    local_50 = pbVar12;
    do {
      pbVar13 = pbVar12;
      pbVar14 = pbVar13 + 1;
      bVar4 = bVar17 & (byte)param_2;
      bVar16 = bVar4 + 0x30;
      bVar4 = bVar4 + 0x37 | bVar19 & 0x20;
      if (bVar16 < 0x3a) {
        bVar4 = bVar16;
      }
      param_2 = param_2 >> (bVar8 & 0x3f);
      *pbVar13 = bVar4;
      pbVar18 = local_50;
      pbVar12 = pbVar14;
    } while (param_2 != 0);
    puVar10 = puVar11;
    pbVar12 = local_50;
    if (pbVar14 == local_50) goto LAB_1400031b8;
    iVar5 = (int)pbVar14;
    iVar3 = (int)local_50;
    if (0 < iVar20) {
      iVar9 = iVar5 - iVar3;
      iVar6 = iVar20 - iVar9;
      if (iVar6 < 1) {
        if (param_1 != 0x6f) {
          if (iVar21 <= iVar9) goto LAB_140003580;
          iVar21 = iVar21 - iVar9;
          *(int *)((longlong)param_3 + 0xc) = iVar21;
          goto LAB_1400032ef;
        }
        goto LAB_140003518;
      }
      goto LAB_1400031d1;
    }
    if (param_1 == 0x6f) {
LAB_140003518:
      if ((uVar15 & 0x800) != 0) {
        *pbVar14 = 0x30;
        pbVar12 = pbVar13 + 2;
        goto LAB_1400031ea;
      }
      iVar5 = iVar5 - iVar3;
      if (iVar21 <= iVar5) {
        *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
        pbVar12 = pbVar14;
        goto LAB_140003215;
      }
      goto LAB_1400034ca;
    }
    if (iVar21 <= iVar5 - iVar3) {
LAB_140003580:
      *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
      goto LAB_140003587;
    }
    iVar21 = iVar21 - (iVar5 - iVar3);
    *(int *)((longlong)param_3 + 0xc) = iVar21;
LAB_1400032ef:
    if ((uVar15 & 0x800) == 0) {
      pbVar12 = pbVar14;
      if ((-1 < iVar20) || ((uVar15 & 0x600) != 0x200)) goto LAB_140003304;
LAB_1400035db:
      *(undefined8 *)(puVar11 + -8) = 0x1400035ee;
      memset(pbVar14,0x30,(longlong)iVar21);
      pbVar14 = pbVar14 + iVar21;
      if ((uVar15 & 0x800) == 0) goto LAB_14000350d;
      *pbVar14 = bVar19;
      iVar21 = -1;
      pbVar12 = pbVar14 + 2;
      pbVar14[1] = 0x30;
    }
    else {
      iVar21 = iVar21 + -2;
      if (0 < iVar21) {
        if ((iVar20 < 0) && ((uVar15 & 0x600) == 0x200)) goto LAB_1400035db;
        *pbVar14 = bVar19;
        pbVar12 = pbVar14 + 2;
        pbVar14[1] = 0x30;
LAB_140003304:
        iVar20 = iVar21 + -1;
        if ((uVar15 & 0x400) == 0) {
          do {
            *(undefined8 *)(puVar11 + -8) = 0x14000332d;
            FUN_140002630(L' ',param_3);
            bVar22 = iVar20 != 0;
            iVar20 = iVar20 + -1;
          } while (bVar22);
          iVar20 = -2;
          iVar21 = -1;
          if (pbVar18 < pbVar12) goto LAB_14000335f;
          return;
        }
        if (pbVar12 <= pbVar18) goto LAB_1400033c9;
        goto LAB_140003362;
      }
      *pbVar14 = bVar19;
      pbVar12 = pbVar14 + 2;
      pbVar14[1] = 0x30;
    }
  }
  else {
    iVar20 = *(int *)(param_3 + 2);
    uVar15 = *(uint *)(param_3 + 1);
    if ((uVar15 & 0x1000) == 0) {
      iVar21 = *(int *)((longlong)param_3 + 0xc);
      uVar7 = FUN_1400025a0();
      bVar8 = 4;
      bVar17 = 0xf;
      puVar11 = auStack_78 + -uVar7;
      pbVar12 = abStack_58 + -uVar7;
      goto LAB_140003265;
    }
    bVar8 = 4;
LAB_140003159:
    iVar21 = *(int *)((longlong)param_3 + 0xc);
    uVar7 = FUN_1400025a0();
    lVar2 = -uVar7;
    puVar11 = auStack_78 + lVar2;
    puVar10 = auStack_78 + lVar2;
    pbVar12 = abStack_58 + lVar2;
    bVar17 = (param_1 != 0x6f) * '\b' + 7;
    if (param_2 != 0) goto LAB_14000326e;
LAB_1400031b8:
    *(uint *)(param_3 + 1) = uVar15 & 0xfffff7ff;
    pbVar18 = pbVar12;
    if (iVar20 < 1) {
LAB_1400034a3:
      pbVar14 = pbVar12;
      if (iVar20 == 0) goto LAB_1400031f3;
      pbVar14 = pbVar12 + 1;
      *pbVar12 = 0x30;
      iVar5 = (int)pbVar14 - (int)pbVar18;
      if (iVar21 <= iVar5) goto LAB_140003204;
LAB_1400034c7:
      uVar15 = *(uint *)(param_3 + 1);
      puVar11 = puVar10;
LAB_1400034ca:
      iVar21 = iVar21 - iVar5;
      *(int *)((longlong)param_3 + 0xc) = iVar21;
      if (param_1 != 0x6f) goto LAB_1400032ef;
      pbVar12 = pbVar14;
      if ((-1 < iVar20) || ((uVar15 & 0x600) != 0x200)) goto LAB_140003304;
      *(undefined8 *)(puVar11 + -8) = 0x140003509;
      memset(pbVar14,0x30,(longlong)iVar21);
      pbVar14 = pbVar14 + iVar21;
LAB_14000350d:
      iVar21 = -1;
      pbVar12 = pbVar14;
    }
    else {
      puVar11 = puVar10;
      pbVar14 = pbVar12;
      iVar6 = iVar20;
LAB_1400031d1:
      pbVar12 = pbVar14 + iVar6;
      *(undefined8 *)(puVar11 + -8) = 0x1400031ea;
      memset(pbVar14,0x30,(longlong)iVar6);
      puVar10 = puVar11;
LAB_1400031ea:
      pbVar14 = pbVar12;
      if (pbVar12 == pbVar18) goto LAB_1400034a3;
LAB_1400031f3:
      iVar5 = (int)pbVar14 - (int)pbVar18;
      if (iVar5 < iVar21) goto LAB_1400034c7;
LAB_140003204:
      *(undefined4 *)((longlong)param_3 + 0xc) = 0xffffffff;
      puVar11 = puVar10;
      pbVar12 = pbVar14;
      if (param_1 == 0x6f) {
LAB_140003215:
        if (pbVar12 <= pbVar18) {
          return;
        }
        uVar15 = *(uint *)(param_3 + 1);
        iVar20 = -2;
        iVar21 = -1;
        goto LAB_140003362;
      }
      uVar15 = *(uint *)(param_3 + 1);
LAB_140003587:
      iVar21 = -1;
      pbVar12 = pbVar14;
      if ((uVar15 & 0x800) != 0) {
        *pbVar14 = bVar19;
        iVar21 = -1;
        pbVar14[1] = 0x30;
        pbVar12 = pbVar14 + 2;
      }
    }
  }
  if (pbVar12 <= pbVar18) {
    return;
  }
  uVar15 = *(uint *)(param_3 + 1);
  iVar20 = iVar21 + -1;
LAB_140003362:
  do {
    pbVar12 = pbVar12 + -1;
    if (((uVar15 & 0x4000) == 0) &&
       (iVar5 = *(int *)((longlong)param_3 + 0x24), *(int *)(param_3 + 5) <= iVar5)) {
LAB_140003354:
      *(int *)((longlong)param_3 + 0x24) = iVar5 + 1;
    }
    else {
      bVar19 = *pbVar12;
      pFVar1 = (FILE *)*param_3;
      if ((uVar15 & 0x2000) == 0) {
        iVar5 = *(int *)((longlong)param_3 + 0x24);
        *(short *)((longlong)&pFVar1->_ptr + (longlong)iVar5 * 2) = (short)(char)bVar19;
        goto LAB_140003354;
      }
      *(undefined8 *)(puVar11 + -8) = 0x14000338c;
      fputwc((short)(char)bVar19,pFVar1);
      *(int *)((longlong)param_3 + 0x24) = *(int *)((longlong)param_3 + 0x24) + 1;
    }
    if (pbVar12 <= pbVar18) break;
LAB_14000335f:
    uVar15 = *(uint *)(param_3 + 1);
  } while( true );
  if (iVar21 < 1) {
    return;
  }
  do {
    while( true ) {
      uVar15 = *(uint *)(param_3 + 1);
LAB_1400033c9:
      if (((uVar15 & 0x4000) != 0) ||
         (iVar21 = *(int *)((longlong)param_3 + 0x24), iVar21 < *(int *)(param_3 + 5))) break;
LAB_1400033ba:
      *(int *)((longlong)param_3 + 0x24) = iVar21 + 1;
      bVar22 = iVar20 == 0;
      iVar20 = iVar20 + -1;
      if (bVar22) {
        return;
      }
    }
    pFVar1 = (FILE *)*param_3;
    if ((uVar15 & 0x2000) == 0) {
      iVar21 = *(int *)((longlong)param_3 + 0x24);
      *(undefined2 *)((longlong)&pFVar1->_ptr + (longlong)iVar21 * 2) = 0x20;
      goto LAB_1400033ba;
    }
    *(undefined8 *)(puVar11 + -8) = 0x1400033ee;
    fputwc(L' ',pFVar1);
    *(int *)((longlong)param_3 + 0x24) = *(int *)((longlong)param_3 + 0x24) + 1;
    bVar22 = iVar20 == 0;
    iVar20 = iVar20 + -1;
    if (bVar22) {
      return;
    }
  } while( true );
}




void FUN_140003640(ulonglong param_1,undefined8 *param_2)

{
  char *pcVar1;
  char cVar2;
  FILE *pFVar3;
  longlong lVar4;
  int iVar5;
  ulonglong uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  char *pcVar13;
  char *_Dst;
  bool bVar14;
  undefined8 uStack_70;
  undefined1 auStack_68 [32];
  char local_48 [8];
  
  iVar5 = *(int *)(param_2 + 2);
  uVar11 = *(uint *)(param_2 + 1);
  iVar10 = *(int *)((longlong)param_2 + 0xc);
  uStack_70 = 0x140003695;
  uVar6 = FUN_1400025a0();
  lVar4 = -uVar6;
  puVar8 = auStack_68 + lVar4;
  puVar7 = auStack_68 + lVar4;
  puVar9 = auStack_68 + lVar4;
  pcVar1 = local_48 + lVar4;
  if ((uVar11 & 0x80) == 0) {
LAB_1400036b3:
    if (param_1 != 0) goto LAB_1400036bc;
    bVar14 = true;
    pcVar13 = pcVar1;
    _Dst = pcVar1;
    iVar12 = iVar5;
    if (0 < iVar5) goto LAB_14000375a;
LAB_140003776:
    puVar9 = puVar8;
    if ((iVar5 == 0) || (!bVar14)) goto LAB_140003783;
  }
  else {
    if (-1 < (longlong)param_1) {
      uVar11 = uVar11 & 0xffffff7f;
      *(uint *)(param_2 + 1) = uVar11;
      goto LAB_1400036b3;
    }
    param_1 = -param_1;
LAB_1400036bc:
    pcVar13 = pcVar1;
    while( true ) {
      if ((((pcVar1 != pcVar13) && ((uVar11 & 0x1000) != 0)) && (*(short *)(param_2 + 4) != 0)) &&
         (((longlong)pcVar13 - (longlong)pcVar1 & 0x8000000000000003U) == 3)) {
        *pcVar13 = ',';
        pcVar13 = pcVar13 + 1;
      }
      _Dst = pcVar13 + 1;
      *pcVar13 = (char)param_1 + (char)(param_1 / 10) * -10 + '0';
      if (param_1 < 10) break;
      param_1 = param_1 / 10;
      pcVar13 = _Dst;
    }
    if (iVar5 < 1) {
LAB_140003770:
      bVar14 = pcVar1 == _Dst;
      puVar8 = puVar7;
      goto LAB_140003776;
    }
    iVar12 = iVar5 - ((int)_Dst - (int)pcVar1);
    pcVar13 = _Dst;
    if (0 < iVar12) {
LAB_14000375a:
      _Dst = pcVar13 + iVar12;
      *(undefined8 *)(auStack_68 + lVar4 + -8) = 0x140003770;
      memset(pcVar13,0x30,(longlong)iVar12);
      puVar7 = auStack_68 + lVar4;
      goto LAB_140003770;
    }
    if (pcVar1 != _Dst) goto LAB_140003783;
    _Dst = pcVar1;
    puVar9 = auStack_68 + lVar4;
  }
  *_Dst = '0';
  _Dst = _Dst + 1;
LAB_140003783:
  if (0 < iVar10) {
    iVar10 = iVar10 - ((int)_Dst - (int)pcVar1);
    *(int *)((longlong)param_2 + 0xc) = iVar10;
    if (0 < iVar10) {
      if ((uVar11 & 0x1c0) != 0) {
        *(int *)((longlong)param_2 + 0xc) = iVar10 + -1;
      }
      if ((iVar5 < 0) && ((uVar11 & 0x600) == 0x200)) {
        iVar5 = *(int *)((longlong)param_2 + 0xc);
        *(int *)((longlong)param_2 + 0xc) = iVar5 + -1;
        if (0 < iVar5) {
          *(undefined8 *)(puVar9 + -8) = 0x140003988;
          memset(_Dst,0x30,(longlong)iVar5);
          *(undefined4 *)((longlong)param_2 + 0xc) = 0xffffffff;
          _Dst = _Dst + iVar5;
        }
      }
      else if (((uVar11 & 0x400) == 0) &&
              (iVar5 = *(int *)((longlong)param_2 + 0xc),
              *(int *)((longlong)param_2 + 0xc) = iVar5 + -1, 0 < iVar5)) {
        do {
          *(undefined8 *)(puVar9 + -8) = 0x1400039bd;
          FUN_140002630(L' ',param_2);
          iVar5 = *(int *)((longlong)param_2 + 0xc);
          *(int *)((longlong)param_2 + 0xc) = iVar5 + -1;
        } while (0 < iVar5);
        uVar11 = *(uint *)(param_2 + 1);
      }
    }
  }
  if ((uVar11 & 0x80) == 0) {
    if ((uVar11 & 0x100) == 0) {
      if ((uVar11 & 0x40) != 0) {
        *_Dst = ' ';
        _Dst = _Dst + 1;
      }
    }
    else {
      *_Dst = '+';
      _Dst = _Dst + 1;
    }
  }
  else {
    *_Dst = '-';
    _Dst = _Dst + 1;
  }
  if (_Dst <= pcVar1) {
LAB_140003832:
    iVar5 = *(int *)((longlong)param_2 + 0xc);
    while( true ) {
      iVar10 = iVar5 + -1;
      *(int *)((longlong)param_2 + 0xc) = iVar10;
      if (iVar5 < 1) break;
      iVar5 = iVar10;
      if (((*(uint *)(param_2 + 1) & 0x4000) != 0) ||
         (iVar10 = *(int *)((longlong)param_2 + 0x24), iVar10 < *(int *)(param_2 + 5))) {
        pFVar3 = (FILE *)*param_2;
        if ((*(uint *)(param_2 + 1) & 0x2000) == 0) {
          iVar10 = *(int *)((longlong)param_2 + 0x24);
          *(undefined2 *)((longlong)&pFVar3->_ptr + (longlong)iVar10 * 2) = 0x20;
        }
        else {
          *(undefined8 *)(puVar9 + -8) = 0x140003889;
          fputwc(L' ',pFVar3);
          iVar10 = *(int *)((longlong)param_2 + 0x24);
          iVar5 = *(int *)((longlong)param_2 + 0xc);
        }
      }
      *(int *)((longlong)param_2 + 0x24) = iVar10 + 1;
    }
    return;
  }
  do {
    _Dst = _Dst + -1;
    if (((uVar11 & 0x4000) == 0) &&
       (iVar5 = *(int *)((longlong)param_2 + 0x24), *(int *)(param_2 + 5) <= iVar5)) {
LAB_1400037ec:
      *(int *)((longlong)param_2 + 0x24) = iVar5 + 1;
    }
    else {
      cVar2 = *_Dst;
      pFVar3 = (FILE *)*param_2;
      if ((uVar11 & 0x2000) == 0) {
        iVar5 = *(int *)((longlong)param_2 + 0x24);
        *(short *)((longlong)&pFVar3->_ptr + (longlong)iVar5 * 2) = (short)cVar2;
        goto LAB_1400037ec;
      }
      *(undefined8 *)(puVar9 + -8) = 0x140003824;
      fputwc((short)cVar2,pFVar3);
      *(int *)((longlong)param_2 + 0x24) = *(int *)((longlong)param_2 + 0x24) + 1;
    }
    if (pcVar1 == _Dst) goto LAB_140003832;
    uVar11 = *(uint *)(param_2 + 1);
  } while( true );
}




void FUN_140003a00(ulonglong param_1,short param_2,undefined8 *param_3)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  byte *pbVar7;
  short sVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  ulonglong uVar12;
  int iVar13;
  short local_5a;
  byte local_58;
  byte local_57 [31];
  
  uVar10 = *(uint *)(param_3 + 2);
  cVar1 = (char)uVar10;
  if ((param_2 == 0) && (param_1 == 0)) {
    if (uVar10 < 0xf) {
      uVar12 = 0;
      sVar8 = 0;
      uVar6 = 4L << (('\x0e' - cVar1) * '\x04' & 0x3fU);
LAB_140003b3b:
      param_1 = uVar6 * 2 >> (('\x0f' - cVar1) * '\x04' & 0x3fU);
      if ((param_1 == 0) && (uVar10 == 0)) goto LAB_140003b59;
      goto LAB_140003b0c;
    }
    if (0 < (int)uVar10) {
      uVar12 = 0;
      sVar8 = 0;
      param_1 = 0;
      iVar5 = 0x10;
      goto LAB_140003a4d;
    }
    uVar10 = *(uint *)(param_3 + 1);
    uVar12 = 0;
    sVar8 = 0;
LAB_140003b61:
    pbVar7 = &local_58;
    if ((uVar10 & 0x800) != 0) {
LAB_140003b6d:
      local_58 = 0x2e;
      pbVar7 = local_57;
    }
    iVar5 = *(int *)((longlong)param_3 + 0xc);
    *pbVar7 = 0x30;
    pbVar7 = pbVar7 + 1;
  }
  else {
    sVar8 = param_2 + -3;
    if (uVar10 < 0xf) {
      uVar6 = (4L << (('\x0e' - cVar1) * '\x04' & 0x3fU)) + (param_1 >> 1);
      if (-1 < (longlong)uVar6) {
        uVar12 = (ulonglong)sVar8;
        goto LAB_140003b3b;
      }
      sVar8 = param_2 + 1;
      uVar12 = (ulonglong)sVar8;
      param_1 = (uVar6 >> 3) >> (('\x0f' - cVar1) * '\x04' & 0x3fU);
LAB_140003b0c:
      iVar5 = uVar10 + 1;
    }
    else {
      uVar12 = (ulonglong)sVar8;
      iVar5 = 0x10;
      if ((param_1 == 0) && ((int)uVar10 < 1)) {
LAB_140003b59:
        uVar10 = *(uint *)(param_3 + 1);
        goto LAB_140003b61;
      }
    }
LAB_140003a4d:
    uVar10 = *(uint *)(param_3 + 1);
    pbVar7 = &local_58;
    do {
      uVar3 = (uint)param_1 & 0xf;
      cVar1 = (char)uVar3;
      if (iVar5 == 1) {
        if (((&local_58 < pbVar7) || ((uVar10 & 0x800) != 0)) || (0 < *(int *)(param_3 + 2))) {
          *pbVar7 = 0x2e;
          pbVar7 = pbVar7 + 1;
          goto LAB_140003ab5;
        }
        if ((param_1 & 0xf) == 0) {
          if (*(int *)(param_3 + 2) == 0) {
            *pbVar7 = 0x30;
            pbVar7 = pbVar7 + 1;
          }
          break;
        }
LAB_140003ab9:
        if (uVar3 < 10) {
LAB_140003a80:
          bVar2 = cVar1 + 0x30;
        }
        else {
          bVar2 = cVar1 + 0x37U | (byte)uVar10 & 0x20;
        }
        *pbVar7 = bVar2;
        pbVar7 = pbVar7 + 1;
      }
      else {
        if (0 < *(int *)(param_3 + 2)) {
          *(int *)(param_3 + 2) = *(int *)(param_3 + 2) + -1;
        }
LAB_140003ab5:
        if ((param_1 & 0xf) != 0) goto LAB_140003ab9;
        if ((&local_58 < pbVar7) || (-1 < *(int *)(param_3 + 2))) goto LAB_140003a80;
      }
      param_1 = param_1 >> 4;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    if (pbVar7 == &local_58) {
      if (*(int *)(param_3 + 2) < 1) goto LAB_140003b61;
      goto LAB_140003b6d;
    }
    iVar5 = *(int *)((longlong)param_3 + 0xc);
  }
  iVar13 = 2;
  if (0 < iVar5) {
    iVar13 = 2;
    iVar9 = (int)pbVar7 - (int)&local_58;
    if (0 < *(int *)(param_3 + 2)) {
      iVar9 = *(int *)(param_3 + 2) + iVar9;
    }
    iVar4 = (iVar9 + 6) - (uint)((uVar10 & 0x1c0) == 0);
    iVar9 = ((int)sVar8 / 10 + (int)((longlong)sVar8 >> 0x3f)) - ((int)sVar8 >> 0x1f);
    iVar11 = iVar4;
    if (iVar9 != 0) {
      do {
        iVar11 = iVar11 + 1;
        iVar9 = iVar9 / 10;
      } while (iVar9 != 0);
      iVar13 = (int)(short)(((short)iVar11 - (short)iVar4) + 2);
    }
    if (iVar11 < iVar5) {
      iVar5 = iVar5 - iVar11;
      if ((uVar10 & 0x600) == 0) {
        *(int *)((longlong)param_3 + 0xc) = iVar5 + -1;
        do {
          FUN_140002630(L' ',param_3);
          iVar5 = *(int *)((longlong)param_3 + 0xc);
          *(int *)((longlong)param_3 + 0xc) = iVar5 + -1;
        } while (0 < iVar5);
        uVar10 = *(uint *)(param_3 + 1);
        goto joined_r0x000140003b93;
      }
    }
    else {
      iVar5 = -1;
    }
    *(int *)((longlong)param_3 + 0xc) = iVar5;
  }
joined_r0x000140003b93:
  if ((uVar10 & 0x80) == 0) {
    if ((uVar10 & 0x100) == 0) {
      if ((uVar10 & 0x40) != 0) {
        FUN_140002630(L' ',param_3);
      }
    }
    else {
      FUN_140002630(L'+',param_3);
    }
  }
  else {
    FUN_140002630(L'-',param_3);
  }
  FUN_140002630(L'0',param_3);
  FUN_140002630((ushort)*(undefined4 *)(param_3 + 1) & 0x20 | 0x58,param_3);
  if ((0 < *(int *)((longlong)param_3 + 0xc)) && ((*(byte *)((longlong)param_3 + 9) & 2) != 0)) {
    *(int *)((longlong)param_3 + 0xc) = *(int *)((longlong)param_3 + 0xc) + -1;
    do {
      FUN_140002630(L'0',param_3);
      iVar5 = *(int *)((longlong)param_3 + 0xc);
      *(int *)((longlong)param_3 + 0xc) = iVar5 + -1;
    } while (0 < iVar5);
  }
  if (&local_58 < pbVar7) {
    do {
      bVar2 = pbVar7[-1];
      pbVar7 = pbVar7 + -1;
      if (bVar2 == 0x2e) {
        FUN_1400028b0(param_3);
      }
      else if (bVar2 == 0x2c) {
        local_5a = *(short *)(param_3 + 4);
        if (local_5a != 0) {
          FUN_140002a70((longlong)&local_5a,1,param_3);
        }
      }
      else {
        FUN_140002630((short)(char)bVar2,param_3);
      }
    } while (pbVar7 != &local_58);
  }
  while (iVar5 = *(int *)(param_3 + 2), *(int *)(param_3 + 2) = iVar5 + -1, 0 < iVar5) {
    FUN_140002630(L'0',param_3);
  }
  FUN_140002630((ushort)*(undefined4 *)(param_3 + 1) & 0x20 | 0x50,param_3);
  *(int *)((longlong)param_3 + 0xc) = *(int *)((longlong)param_3 + 0xc) + iVar13;
  *(uint *)(param_3 + 1) = *(uint *)(param_3 + 1) | 0x1c0;
  FUN_140003640(uVar12,param_3);
  return;
}




void FUN_140003ec0(int param_1,char *param_2,int param_3,undefined8 *param_4)

{
  uint uVar1;
  ulonglong uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 1;
  iVar3 = param_3 + -1;
  uVar2 = (ulonglong)iVar3;
  while (iVar3 = iVar3 / 10, iVar3 != 0) {
    iVar4 = iVar4 + 1;
  }
  iVar3 = *(int *)((longlong)param_4 + 0x2c);
  if (iVar3 == -1) {
    *(undefined4 *)((longlong)param_4 + 0x2c) = 2;
    iVar3 = 2;
  }
  if (iVar3 <= iVar4) {
    iVar3 = iVar4;
  }
  iVar4 = *(int *)((longlong)param_4 + 0xc) - (iVar3 + 2);
  if (*(int *)((longlong)param_4 + 0xc) <= iVar3 + 2) {
    iVar4 = -1;
  }
  *(int *)((longlong)param_4 + 0xc) = iVar4;
  FUN_140002c40(param_1,param_2,1,param_4);
  uVar1 = *(uint *)(param_4 + 1);
  *(undefined4 *)(param_4 + 2) = *(undefined4 *)((longlong)param_4 + 0x2c);
  *(uint *)(param_4 + 1) = uVar1 | 0x1c0;
  FUN_140002630((ushort)uVar1 & 0x20 | 0x45,param_4);
  *(int *)((longlong)param_4 + 0xc) = *(int *)((longlong)param_4 + 0xc) + iVar3 + 1;
  FUN_140003640(uVar2,param_4);
  return;
}




void FUN_140003fa0(undefined1 (*param_1) [10],undefined8 *param_2)

{
  char *pcVar1;
  uint uVar2;
  undefined1 local_38 [2] [10];
  uint local_20;
  uint local_1c;
  
  local_38[0] = *param_1;
  if (*(int *)(param_2 + 2) < 0) {
    *(undefined4 *)(param_2 + 2) = 6;
    uVar2 = 7;
  }
  else {
    uVar2 = *(int *)(param_2 + 2) + 1;
  }
  pcVar1 = (char *)FUN_140002980(2,(ulonglong *)local_38,uVar2,&local_1c,&local_20);
  if (local_1c == 0xffff8000) {
    FUN_140002810(local_20,(longlong)pcVar1,param_2);
    FUN_140004cf0((longlong)pcVar1);
    return;
  }
  FUN_140003ec0(local_20,pcVar1,local_1c,param_2);
  FUN_140004cf0((longlong)pcVar1);
  return;
}




void FUN_140004040(undefined1 (*param_1) [10],undefined8 *param_2)

{
  int iVar1;
  char *_Str;
  size_t sVar2;
  uint uVar3;
  undefined1 local_48 [2] [10];
  uint local_30;
  uint local_2c [3];
  
  uVar3 = *(uint *)(param_2 + 2);
  local_48[0] = *param_1;
  if ((int)uVar3 < 0) {
    *(undefined4 *)(param_2 + 2) = 6;
    uVar3 = 6;
  }
  else if (uVar3 == 0) {
    *(undefined4 *)(param_2 + 2) = 1;
    uVar3 = 1;
  }
  _Str = (char *)FUN_140002980(2,(ulonglong *)local_48,uVar3,local_2c,&local_30);
  if (local_2c[0] == 0xffff8000) {
    FUN_140002810(local_30,(longlong)_Str,param_2);
  }
  else if (((int)local_2c[0] < -3) || (*(int *)(param_2 + 2) < (int)local_2c[0])) {
    if ((*(uint *)(param_2 + 1) & 0x800) == 0) {
      sVar2 = strlen(_Str);
      iVar1 = (int)sVar2;
    }
    else {
      iVar1 = *(int *)(param_2 + 2);
    }
    *(int *)(param_2 + 2) = iVar1 + -1;
    FUN_140003ec0(local_30,_Str,local_2c[0],param_2);
  }
  else {
    if ((*(uint *)(param_2 + 1) & 0x800) == 0) {
      sVar2 = strlen(_Str);
      iVar1 = (int)sVar2 - local_2c[0];
      *(int *)(param_2 + 2) = iVar1;
      if ((iVar1 < 0) && (0 < *(int *)((longlong)param_2 + 0xc))) {
        *(int *)((longlong)param_2 + 0xc) = iVar1 + *(int *)((longlong)param_2 + 0xc);
      }
    }
    else {
      *(uint *)(param_2 + 2) = *(int *)(param_2 + 2) - local_2c[0];
    }
    FUN_140002c40(local_30,_Str,local_2c[0],param_2);
    while (iVar1 = *(int *)((longlong)param_2 + 0xc), *(int *)((longlong)param_2 + 0xc) = iVar1 + -1
          , 0 < iVar1) {
      FUN_140002630(L' ',param_2);
    }
  }
  FUN_140004cf0((longlong)_Str);
  return;
}




int FUN_1400041a0(uint param_1,undefined8 param_2,undefined4 param_3,ushort *param_4,double *param_5
                 )

{
  int iVar1;
  int iVar2;
  ulonglong *puVar3;
  longlong *plVar4;
  uint extraout_EAX;
  int *piVar5;
  lconv *plVar6;
  longlong lVar7;
  char *pcVar8;
  size_t sVar9;
  uint uVar10;
  ushort *puVar11;
  ushort uVar12;
  ushort uVar13;
  ushort *puVar14;
  uint uVar15;
  uint uVar16;
  wchar_t *_Str;
  int iVar17;
  ulonglong local_c8;
  ushort uStack_c0;
  undefined1 local_a8 [3] [10];
  WCHAR local_8a;
  double local_88;
  longlong local_80;
  undefined8 local_78;
  uint local_70;
  int local_6c;
  int aiStack_68 [2];
  undefined2 local_60;
  int local_5c;
  WCHAR local_58;
  int local_54;
  undefined4 local_50;
  undefined4 local_4c;
  
  piVar5 = _errno();
  uVar15 = param_1 & 0x6000;
  iVar1 = *piVar5;
  local_50 = param_3;
  puVar14 = param_4 + 1;
  aiStack_68[1] = 0xfffffffd;
  local_60 = 0;
  uVar12 = *param_4;
  local_5c = 0;
  local_58 = L'\0';
  local_54 = 0;
  local_4c = 0xffffffff;
  if (uVar12 == 0) {
    return 0;
  }
  puVar11 = (ushort *)0x0;
  local_78 = param_2;
  local_70 = uVar15;
LAB_14000424b:
  if (uVar12 == 0x25) {
    if (puVar11 != (ushort *)0x0) {
      local_6c = -1;
      aiStack_68[0] = -1;
      FUN_140002a70((longlong)puVar11,(int)((longlong)puVar14 - (longlong)puVar11 >> 1) - 1,
                    &local_78);
    }
    uVar12 = *puVar14;
    local_6c = -1;
    aiStack_68[0] = -1;
    if (uVar12 == 0) {
      return local_54;
    }
    iVar17 = 0;
    uVar16 = 0;
    puVar11 = puVar14;
    piVar5 = &local_6c;
    local_70 = uVar15;
    do {
      param_4 = puVar11 + 1;
      uVar10 = (uint)uVar12;
      switch(uVar12) {
      case 0x20:
        if (uVar16 != 0) goto LAB_140004340;
        uVar12 = puVar11[1];
        local_70 = local_70 | 0x40;
        break;
      default:
        if ((9 < (ushort)(uVar12 - 0x30)) || (3 < uVar16)) {
LAB_1400047e7:
          local_6c = -1;
          aiStack_68[0] = -1;
          FUN_140002a70(0x14000946e,1,&local_78);
          param_4 = puVar14;
          goto LAB_140004470;
        }
        if (uVar16 == 0) {
          uVar16 = 1;
        }
        else {
LAB_14000459d:
          if (uVar16 == 2) {
            uVar16 = 3;
          }
        }
        if (piVar5 != (int *)0x0) {
          if (*piVar5 < 0) {
            uVar12 = puVar11[1];
            *piVar5 = uVar10 - 0x30;
            break;
          }
          *piVar5 = (uVar10 - 0x30) + *piVar5 * 10;
        }
LAB_140004340:
        uVar12 = puVar11[1];
        break;
      case 0x23:
        if (uVar16 != 0) goto LAB_140004340;
        uVar12 = puVar11[1];
        local_70 = local_70 | 0x800;
        break;
      case 0x25:
        goto switchD_1400042bc_caseD_5;
      case 0x27:
        if (uVar16 != 0) goto LAB_140004340;
        local_70 = local_70 | 0x1000;
        local_88 = (double)((ulonglong)local_88 & 0xffffffff00000000);
        plVar6 = localeconv();
        lVar7 = FUN_1400075f0(&local_8a,(byte *)plVar6->thousands_sep,0x10,(byte *)&local_88);
        if (0 < (int)lVar7) {
          local_58 = local_8a;
        }
        uVar12 = puVar11[1];
        local_5c = (int)lVar7;
        break;
      case 0x2a:
        if (piVar5 == (int *)0x0) {
LAB_140004572:
          uVar12 = puVar11[1];
          uVar16 = 4;
        }
        else if ((uVar16 & 0xfffffffd) == 0) {
          iVar2 = *(int *)param_5;
          *piVar5 = iVar2;
          if (iVar2 < 0) {
            if (uVar16 != 0) {
              uVar12 = puVar11[1];
              aiStack_68[0] = -1;
              piVar5 = (int *)0x0;
              uVar16 = 2;
              param_5 = param_5 + 1;
              break;
            }
            local_70 = local_70 | 0x400;
            local_6c = -local_6c;
          }
          uVar12 = puVar11[1];
          piVar5 = (int *)0x0;
          param_5 = param_5 + 1;
        }
        else {
          uVar12 = puVar11[1];
          piVar5 = (int *)0x0;
          uVar16 = 4;
        }
        break;
      case 0x2b:
        if (uVar16 != 0) goto LAB_140004340;
        uVar12 = puVar11[1];
        local_70 = local_70 | 0x100;
        break;
      case 0x2d:
        if (uVar16 != 0) goto LAB_140004340;
        uVar12 = puVar11[1];
        local_70 = local_70 | 0x400;
        break;
      case 0x2e:
        if (1 < uVar16) goto LAB_140004572;
        uVar12 = puVar11[1];
        aiStack_68[0] = 0;
        piVar5 = aiStack_68;
        uVar16 = 2;
        break;
      case 0x30:
        if (uVar16 != 0) {
          if (uVar16 < 4) {
            uVar10 = 0x30;
            goto LAB_14000459d;
          }
          goto LAB_1400047e7;
        }
        uVar12 = puVar11[1];
        local_70 = local_70 | 0x200;
        break;
      case 0x41:
        goto LAB_1400045b2;
      case 0x43:
        goto LAB_14000464e;
      case 0x45:
        goto LAB_1400046d3;
      case 0x46:
        goto LAB_140004676;
      case 0x47:
        goto LAB_1400046ad;
      case 0x49:
        uVar12 = puVar11[1];
        if (uVar12 == 0x36) {
          if (puVar11[2] != 0x34) goto LAB_1400047e7;
          uVar12 = puVar11[3];
          iVar17 = 3;
          param_4 = puVar11 + 3;
          uVar16 = 4;
        }
        else if (uVar12 == 0x33) {
          if (puVar11[2] != 0x32) goto LAB_1400047e7;
          uVar12 = puVar11[3];
          iVar17 = 2;
          param_4 = puVar11 + 3;
          uVar16 = 4;
        }
        else {
          iVar17 = 3;
          uVar16 = 4;
        }
        break;
      case 0x4c:
        uVar12 = puVar11[1];
        local_70 = local_70 | 4;
        uVar16 = 4;
        break;
      case 0x53:
LAB_1400049d0:
        _Str = (wchar_t *)*param_5;
        if (_Str == (wchar_t *)0x0) {
          _Str = L"(null)";
        }
        if (aiStack_68[0] < 0) {
          sVar9 = wcslen(_Str);
          FUN_140002a70((longlong)_Str,(uint)sVar9,&local_78);
        }
        else {
          FUN_140007320((longlong)_Str,(longlong)aiStack_68[0]);
          FUN_140002a70((longlong)_Str,extraout_EAX,&local_78);
        }
        goto LAB_140004892;
      case 0x58:
      case 0x6f:
      case 0x75:
      case 0x78:
        local_70 = local_70 & 0xfffffeff;
        if (iVar17 == 3) {
          local_88 = *param_5;
        }
        else if (iVar17 == 2) {
          local_88 = (double)(ulonglong)*(uint *)param_5;
        }
        else {
          uVar16 = *(uint *)param_5;
          local_88 = (double)(ulonglong)(uVar16 & 0xffff);
          if (iVar17 != 1) {
            local_88 = (double)(ulonglong)uVar16;
            if (iVar17 == 5) {
              local_88 = (double)(ulonglong)(uVar16 & 0xff);
            }
          }
        }
        if (uVar10 == 0x75) {
          FUN_140003640((ulonglong)local_88,&local_78);
        }
        else {
          FUN_140003110(uVar10,(ulonglong)local_88,&local_78);
        }
        goto LAB_1400046a0;
      case 0x61:
        local_70 = local_70 | 0x20;
LAB_1400045b2:
        puVar3 = (ulonglong *)*param_5;
        if ((local_70 & 4) == 0) {
          uVar16 = (uint)puVar3;
          uVar10 = (uint)((ulonglong)puVar3 >> 0x20);
          if ((int)(0x7ff00000 - ((-uVar16 | uVar16) >> 0x1f | uVar10 & 0x7fffffff)) < 0)
          goto LAB_140004adf;
          local_c8 = SUB108((float10)(double)puVar3,0);
          uStack_c0 = (ushort)((unkuint10)(float10)(double)puVar3 >> 0x40);
          if ((short)uStack_c0 < 0) {
            local_70 = local_70 | 0x80;
          }
          if (((uVar10 & 0x7ff00000) == 0x7ff00000 &&
               (((ulonglong)puVar3 & 0xfffff00000000) == 0 && uVar16 == 0)) &&
             ((((ulonglong)puVar3 & 0xfffff00000000) != 0 || uVar16 != 0) ||
              ((ulonglong)puVar3 & 0x7ff0000000000000) != 0)) {
            FUN_140002810(uStack_c0 & 0x8000,0x140009476,&local_78);
            goto LAB_1400046a0;
          }
          uVar12 = uStack_c0 & 0x7fff;
          if ((uStack_c0 & 0x7fff) == 0) {
LAB_140004b42:
            if (local_c8 != 0) {
              uVar12 = 0xfc05;
            }
          }
          else {
            if (uVar12 < 0x3c01) {
              local_c8 = local_c8 >> ((byte)(0x3c01 - uVar12) & 0x3f);
              uVar12 = (0x3c01 - uVar12) + uVar12;
            }
            else if ((uStack_c0 & 0x7fff) == 0) goto LAB_140004b42;
            uVar12 = uVar12 + 0xc004;
          }
          local_c8 = local_c8 >> 3;
        }
        else {
          local_c8 = *puVar3;
          uVar13 = (ushort)puVar3[1];
          uVar16 = (uint)(local_c8 >> 0x20) & 0x7fffffff | (uint)local_c8;
          if (0xfffe - ((-uVar16 | uVar16) >> 0x1f | (short)uVar13 * 2 & 0xffffU) >> 0x10 != 0) {
LAB_140004adf:
            FUN_140002810(0,0x140009472,&local_78);
            goto LAB_1400046a0;
          }
          if ((short)uVar13 < 0) {
            local_70 = local_70 | 0x80;
          }
          uVar12 = uVar13 & 0x7fff;
          if (((uint)puVar3[1] & 0x7fff) == 0) {
            if (local_c8 != 0) {
              uVar12 = 0xc002;
            }
          }
          else {
            if ((uVar12 == 0x7fff) && (uVar16 == 0)) {
              FUN_140002810((int)(short)uVar13 & 0x8000,0x140009476,&local_78);
              goto LAB_1400046a0;
            }
            uVar12 = uVar12 + 0xc001;
          }
        }
        FUN_140003a00(local_c8,uVar12,&local_78);
        goto LAB_1400046a0;
      case 99:
        aiStack_68[0] = -1;
        if (iVar17 - 2U < 2) {
LAB_14000464e:
          aiStack_68[0] = -1;
          local_88 = (double)CONCAT62(local_88._2_6_,(short)*(undefined4 *)param_5);
          FUN_140002a70((longlong)&local_88,1,&local_78);
          param_5 = param_5 + 1;
        }
        else {
          local_88 = (double)CONCAT71(local_88._1_7_,(char)*(undefined4 *)param_5);
          FUN_140002690((byte *)&local_88,1,&local_78);
          param_5 = param_5 + 1;
        }
        goto LAB_140004470;
      case 100:
      case 0x69:
        local_70 = local_70 | 0x80;
        if (iVar17 == 3) {
          local_88 = *param_5;
        }
        else {
          iVar2 = *(int *)param_5;
          local_88 = (double)(longlong)iVar2;
          if (iVar17 != 2) {
            if (iVar17 == 1) {
              local_88 = (double)(longlong)(short)iVar2;
            }
            else if (iVar17 == 5) {
              local_88 = (double)(longlong)(char)iVar2;
            }
          }
        }
        local_80 = (longlong)local_88 >> 0x3f;
        FUN_140003640((ulonglong)local_88,&local_78);
        param_5 = param_5 + 1;
        goto LAB_140004470;
      case 0x65:
        local_70 = local_70 | 0x20;
LAB_1400046d3:
        if ((local_70 & 4) == 0) {
          local_a8[0] = (undefined1  [10])(float10)*param_5;
          FUN_140003fa0(local_a8,&local_78);
        }
        else {
          local_a8[0] = *(undefined1 (*) [10])*param_5;
          FUN_140003fa0(local_a8,&local_78);
        }
        goto LAB_1400046a0;
      case 0x66:
        local_70 = local_70 | 0x20;
LAB_140004676:
        if ((local_70 & 4) == 0) {
          local_a8[0] = (undefined1  [10])(float10)*param_5;
          FUN_140003020(local_a8,&local_78);
        }
        else {
          local_a8[0] = *(undefined1 (*) [10])*param_5;
          FUN_140003020(local_a8,&local_78);
        }
        goto LAB_1400046a0;
      case 0x67:
        local_70 = local_70 | 0x20;
LAB_1400046ad:
        if ((local_70 & 4) == 0) {
          local_a8[0] = (undefined1  [10])(float10)*param_5;
          FUN_140004040(local_a8,&local_78);
        }
        else {
          local_a8[0] = *(undefined1 (*) [10])*param_5;
          FUN_140004040(local_a8,&local_78);
        }
        goto LAB_1400046a0;
      case 0x68:
        uVar12 = puVar11[1];
        if (uVar12 == 0x68) {
          uVar12 = puVar11[2];
          iVar17 = 5;
          param_4 = puVar11 + 2;
          uVar16 = 4;
        }
        else {
          iVar17 = 1;
          uVar16 = 4;
        }
        break;
      case 0x6a:
      case 0x74:
      case 0x7a:
        uVar12 = puVar11[1];
        iVar17 = 3;
        uVar16 = 4;
        break;
      case 0x6c:
        uVar12 = puVar11[1];
        if (uVar12 == 0x6c) {
          uVar12 = puVar11[2];
          iVar17 = 3;
          param_4 = puVar11 + 2;
          uVar16 = 4;
        }
        else {
          iVar17 = 2;
          uVar16 = 4;
        }
        break;
      case 0x6d:
        pcVar8 = strerror(iVar1);
        FUN_140002930(pcVar8,&local_78);
        goto LAB_140004470;
      case 0x6e:
        plVar4 = (longlong *)*param_5;
        if (iVar17 == 5) {
          *(char *)plVar4 = (char)local_54;
        }
        else if (iVar17 == 1) {
          *(short *)plVar4 = (short)local_54;
        }
        else if ((iVar17 == 2) || (iVar17 != 3)) {
          *(int *)plVar4 = local_54;
        }
        else {
          *plVar4 = (longlong)local_54;
        }
LAB_1400046a0:
        param_5 = param_5 + 1;
        goto LAB_140004470;
      case 0x70:
        if ((uVar16 == 0) && (local_70 == uVar15)) {
          aiStack_68[0] = 0x10;
          local_70 = uVar15 | 0x200;
        }
        local_80 = 0;
        local_88 = *param_5;
        FUN_140003110(0x78,(ulonglong)local_88,&local_78);
        param_5 = param_5 + 1;
        goto LAB_140004470;
      case 0x73:
        if (iVar17 - 2U < 2) goto LAB_1400049d0;
        FUN_140002930((char *)*param_5,&local_78);
LAB_140004892:
        param_5 = param_5 + 1;
        goto LAB_140004470;
      }
      puVar11 = param_4;
      if (uVar12 == 0) {
        return local_54;
      }
    } while( true );
  }
  uVar12 = *puVar14;
  if (puVar11 == (ushort *)0x0) {
    puVar11 = param_4;
  }
  param_4 = puVar14;
  goto LAB_140004243;
switchD_1400042bc_caseD_5:
  local_6c = -1;
  aiStack_68[0] = -1;
  FUN_140002a70(0x14000946e,1,&local_78);
LAB_140004470:
  uVar12 = *param_4;
  puVar11 = (ushort *)0x0;
LAB_140004243:
  puVar14 = param_4 + 1;
  if (uVar12 == 0) {
    if (puVar11 != (ushort *)0x0) {
      local_6c = -1;
      aiStack_68[0] = -1;
      FUN_140002a70((longlong)puVar11,(int)((longlong)puVar14 - (longlong)puVar11 >> 1) - 1,
                    &local_78);
    }
    return local_54;
  }
  goto LAB_14000424b;
}




int * FUN_140004c30(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0x1b < param_1) {
    iVar1 = 4;
    do {
      iVar1 = iVar1 * 2;
      iVar3 = iVar3 + 1;
    } while (iVar1 + 0x17 < param_1);
  }
  piVar2 = (int *)FUN_140006750(iVar3);
  *piVar2 = iVar3;
  return piVar2 + 1;
}




int * FUN_140004c70(char *param_1,undefined8 *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  
  if (param_3 < 0x1c) {
    iVar5 = 0;
  }
  else {
    iVar2 = 4;
    iVar5 = 0;
    do {
      iVar2 = iVar2 * 2;
      iVar5 = iVar5 + 1;
    } while (iVar2 + 0x17 < param_3);
  }
  piVar3 = (int *)FUN_140006750(iVar5);
  *piVar3 = iVar5;
  cVar1 = *param_1;
  *(char *)(piVar3 + 1) = cVar1;
  piVar4 = piVar3 + 1;
  while (cVar1 != '\0') {
    param_1 = param_1 + 1;
    cVar1 = *param_1;
    piVar4 = (int *)((longlong)piVar4 + 1);
    *(char *)piVar4 = cVar1;
  }
  if (param_2 != (undefined8 *)0x0) {
    *param_2 = piVar4;
  }
  return piVar3 + 1;
}




void FUN_140004cf0(longlong param_1)

{
  *(ulonglong *)(param_1 + 4) =
       CONCAT44(1 << ((byte)*(undefined4 *)(param_1 + -4) & 0x1f),*(undefined4 *)(param_1 + -4));
  FUN_140006850((undefined8 *)(param_1 + -4));
  return;
}




int FUN_140004d20(longlong param_1,longlong param_2)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  ulonglong uVar4;
  longlong lVar5;
  uint *puVar6;
  ulonglong uVar7;
  uint *puVar8;
  ulonglong uVar9;
  int iVar10;
  uint *puVar11;
  uint *puVar12;
  ulonglong uVar13;
  int local_4c;
  
  if (*(int *)(param_1 + 0x14) < *(int *)(param_2 + 0x14)) {
    return 0;
  }
  iVar10 = *(int *)(param_2 + 0x14) + -1;
  puVar6 = (uint *)(param_2 + 0x18);
  puVar1 = (uint *)(param_1 + 0x18);
  puVar2 = puVar6 + iVar10;
  puVar8 = puVar1 + iVar10;
  uVar9 = (ulonglong)*puVar8 / (ulonglong)(*puVar2 + 1);
  local_4c = (int)uVar9;
  if (*puVar2 + 1 <= *puVar8) {
    uVar13 = 0;
    uVar7 = 0;
    puVar11 = puVar1;
    puVar12 = puVar6;
    do {
      uVar3 = *puVar12;
      puVar12 = puVar12 + 1;
      uVar4 = uVar3 * uVar9 + uVar13;
      uVar13 = uVar4 >> 0x20;
      lVar5 = ((ulonglong)*puVar11 - (uVar4 & 0xffffffff)) - uVar7;
      *puVar11 = (uint)lVar5;
      uVar7 = (ulonglong)((uint)((ulonglong)lVar5 >> 0x20) & 1);
      puVar11 = puVar11 + 1;
    } while (puVar12 <= puVar2);
    if (*puVar8 == 0) {
      while ((puVar8 = puVar8 + -1, puVar1 < puVar8 && (*puVar8 == 0))) {
        iVar10 = iVar10 + -1;
      }
      *(int *)(param_1 + 0x14) = iVar10;
      uVar3 = FUN_140006e70(param_1,param_2);
      goto joined_r0x000140004de3;
    }
  }
  uVar3 = FUN_140006e70(param_1,param_2);
joined_r0x000140004de3:
  if (-1 < (int)uVar3) {
    uVar9 = 0;
    puVar8 = puVar1;
    do {
      uVar3 = *puVar6;
      puVar6 = puVar6 + 1;
      lVar5 = ((ulonglong)*puVar8 - (ulonglong)uVar3) - uVar9;
      *puVar8 = (uint)lVar5;
      uVar9 = (ulonglong)((uint)((ulonglong)lVar5 >> 0x20) & 1);
      puVar8 = puVar8 + 1;
    } while (puVar6 <= puVar2);
    puVar6 = puVar1 + iVar10;
    if (*puVar6 == 0) {
      while ((puVar6 = puVar6 + -1, puVar1 < puVar6 && (*puVar6 == 0))) {
        iVar10 = iVar10 + -1;
      }
      *(int *)(param_1 + 0x14) = iVar10;
      local_4c = local_4c + 1;
    }
    else {
      local_4c = local_4c + 1;
    }
  }
  return local_4c;
}




/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_140004ea0(int *param_1,int param_2,uint *param_3,uint *param_4,uint param_5,uint param_6,
                   uint *param_7,undefined8 *param_8)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  undefined8 *puVar10;
  uint *puVar11;
  longlong lVar12;
  int *piVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  byte bVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  uint uVar22;
  char *pcVar23;
  int iVar24;
  uint uVar25;
  uint uVar26;
  uint *puVar27;
  byte *pbVar28;
  byte *pbVar29;
  int iVar30;
  uint uVar31;
  longlong lVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  ulonglong uVar36;
  byte *pbVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double dVar41;
  double dVar42;
  uint local_d8;
  uint local_bc;
  byte *local_a8;
  uint local_80;
  uint local_7c;
  uint local_4c [3];
  
  uVar35 = *param_4;
  local_7c = param_6;
  *param_4 = uVar35 & 0xffffffcf;
  uVar6 = uVar35 & 7;
  if (uVar6 == 3) {
    iVar7 = 8;
    pcVar23 = "Infinity";
    *param_7 = 0xffff8000;
  }
  else {
    uVar8 = uVar35 & 4;
    if ((uVar35 & 4) == 0) {
      if (uVar6 != 0) {
        iVar7 = *param_1;
        iVar24 = 0x20;
        iVar19 = 0;
        if (0x20 < iVar7) {
          do {
            iVar24 = iVar24 * 2;
            iVar19 = iVar19 + 1;
          } while (iVar24 < iVar7);
        }
        puVar10 = (undefined8 *)FUN_140006750(iVar19);
        lVar32 = (longlong)(iVar7 + -1 >> 5);
        puVar11 = param_3;
        puVar27 = (uint *)(puVar10 + 3);
        do {
          uVar6 = *puVar11;
          puVar11 = puVar11 + 1;
          *puVar27 = uVar6;
          puVar27 = puVar27 + 1;
        } while (puVar11 <= param_3 + lVar32);
        lVar12 = lVar32 * 4 + 4;
        if ((longlong)(param_3 + lVar32) + 1U < (longlong)param_3 + 1U) {
          lVar12 = 4;
        }
        lVar32 = lVar12 + (longlong)puVar10;
        uVar36 = lVar12 >> 2;
LAB_140004fad:
        iVar24 = (int)uVar36;
        uVar6 = iVar24 - 1;
        uVar36 = (ulonglong)uVar6;
        if (*(int *)(lVar32 + 0x14) == 0) goto LAB_140004fa0;
        *(int *)((longlong)puVar10 + 0x14) = iVar24;
        puVar11 = (uint *)((longlong)puVar10 + (longlong)(int)uVar6 * 4 + 0x18);
        uVar6 = 0x1f;
        if (*puVar11 != 0) {
          for (; *puVar11 >> uVar6 == 0; uVar6 = uVar6 - 1) {
          }
        }
        iVar24 = iVar24 * 0x20 - (uVar6 ^ 0x1f);
        goto LAB_140004fd4;
      }
      goto LAB_140005188;
    }
    if (uVar6 != 4) {
      return (int *)0x0;
    }
    iVar7 = 3;
    pcVar23 = "NaN";
    *param_7 = 0xffff8000;
  }
  piVar13 = FUN_140004c70(pcVar23,param_8,iVar7);
  return piVar13;
LAB_140004fa0:
  lVar32 = lVar32 + -4;
  if (uVar6 == 0) goto LAB_1400051f0;
  goto LAB_140004fad;
code_r0x0001400054a1:
  bVar18 = (char)uVar22 + 1;
LAB_1400054a8:
  *pbVar28 = bVar18;
  local_7c = uVar31 + 1;
  uVar8 = 0x20;
  pbVar29 = local_a8;
  local_a8 = pbVar37;
  goto LAB_140005676;
code_r0x0001400059ef:
  puVar10 = FUN_1400068c0(puVar10,10,0);
  if (puVar15 == puVar14) {
    puVar15 = FUN_1400068c0(puVar15,10,0);
    puVar14 = puVar15;
  }
  else {
    puVar15 = FUN_1400068c0(puVar15,10,0);
    puVar14 = FUN_1400068c0(puVar14,10,0);
  }
  local_4c[0] = local_4c[0] + 1;
  pbVar28 = pbVar37;
  goto LAB_140005a3a;
LAB_1400051f0:
  *(undefined4 *)((longlong)puVar10 + 0x14) = 0;
  iVar24 = 0;
LAB_140004fd4:
  local_4c[0] = FUN_1400065d0((longlong)puVar10);
  iVar19 = param_2;
  if (local_4c[0] != 0) {
    FUN_1400064c0((longlong)puVar10,local_4c[0]);
    iVar19 = param_2 + local_4c[0];
    iVar24 = iVar24 - local_4c[0];
  }
  if (*(int *)((longlong)puVar10 + 0x14) == 0) {
    FUN_140006850(puVar10);
LAB_140005188:
    *param_7 = 1;
    piVar13 = FUN_140004c70("0",param_8,1);
    return piVar13;
  }
  uVar36 = FUN_140007090((longlong)puVar10,(int *)local_4c);
  iVar30 = iVar19 + iVar24;
  iVar20 = iVar30 + -1;
  uVar6 = (uint)(uVar36 >> 0x20) & 0xfffff | 0x3ff00000;
  iVar21 = 1 - iVar30;
  if (-1 < iVar20) {
    iVar21 = iVar20;
  }
  dVar38 = ((double)(uVar36 & 0xffffffff | (ulonglong)uVar6 << 0x20) - _DAT_140009600) *
           _DAT_140009608 + _DAT_140009610 + (double)iVar20 * _DAT_140009618;
  if (0 < iVar21 + -0x435) {
    dVar38 = dVar38 + (double)(iVar21 + -0x435) * _DAT_140009620;
  }
  uVar33 = (uint)dVar38;
  if ((dVar38 < 0.0) && ((double)(int)uVar33 != dVar38)) {
    uVar33 = uVar33 - 1;
  }
  dVar38 = (double)(uVar36 & 0xffffffff | (ulonglong)(uVar6 + iVar20 * 0x100000) << 0x20);
  iVar20 = iVar24 - iVar20;
  uVar6 = iVar20 - 1;
  if (uVar33 < 0x17) {
    if (dVar38 < *(double *)(PTR_DAT_1400098f0 + (longlong)(int)uVar33 * 8)) {
      bVar4 = false;
      uVar33 = uVar33 - 1;
      goto LAB_140005227;
    }
    bVar4 = false;
    uVar25 = 0;
    if (iVar20 < 1) {
      uVar6 = 0;
      uVar25 = 1 - iVar20;
    }
LAB_140005128:
    uVar6 = uVar6 + uVar33;
    local_bc = 0;
    uVar34 = uVar33;
  }
  else {
    bVar4 = true;
LAB_140005227:
    uVar25 = 0;
    if ((int)uVar6 < 0) {
      uVar6 = 0;
      uVar25 = 1 - iVar20;
    }
    if (-1 < (int)uVar33) goto LAB_140005128;
    uVar25 = uVar25 - uVar33;
    local_bc = -uVar33;
    uVar34 = 0;
  }
  uVar26 = local_bc;
  uVar9 = uVar25;
  if (param_5 < 10) {
    if ((int)param_5 < 6) {
      bVar2 = iVar30 + 0x3fdU < 0x7f8;
      if (param_5 == 4) goto LAB_1400058e4;
      if (param_5 == 5) goto LAB_140005cff;
      bVar5 = false;
      if (param_5 == 2) goto LAB_1400058eb;
      if (param_5 == 3) goto LAB_1400052c0;
      goto LAB_1400054e0;
    }
    bVar2 = false;
    param_5 = param_5 - 4;
    if (param_5 == 4) {
LAB_1400058e4:
      bVar5 = true;
LAB_1400058eb:
      local_4c[0] = 1;
      if (0 < (int)param_6) {
        local_4c[0] = param_6;
      }
      local_d8 = local_4c[0];
      local_7c = local_4c[0];
      uVar1 = local_4c[0];
    }
    else {
      if (param_5 == 5) {
LAB_140005cff:
        bVar5 = true;
      }
      else {
        bVar5 = false;
        if (param_5 == 2) goto LAB_1400058eb;
        param_5 = 3;
      }
LAB_1400052c0:
      uVar1 = uVar33 + param_6 + 1;
      local_4c[0] = 1;
      if (0 < (int)uVar1) {
        local_4c[0] = uVar1;
      }
      local_d8 = uVar33 + param_6;
    }
    local_a8 = (byte *)FUN_140004c30(local_4c[0]);
    local_80 = param_1[3] - 1;
    if (local_80 != 0) goto LAB_14000530f;
LAB_140005334:
    dVar41 = DAT_140009638;
    bVar2 = (bool)(bVar2 & uVar1 < 0xf);
    if ((bVar2) && (!(uVar33 != 0 || local_80 != 0))) {
      local_4c[0] = 0;
      if ((bVar4) && (dVar38 < DAT_140009630)) {
        if (uVar1 == 0) {
          dVar41 = dVar38 + dVar38 + _DAT_140009648;
          dVar40 = (double)((ulonglong)dVar41 & 0xffffffff |
                           (ulonglong)((int)((ulonglong)dVar41 >> 0x20) + 0xfcc00000) << 0x20);
          goto LAB_1400056cf;
        }
        if (0 < (int)local_d8) {
          dVar39 = dVar38 * DAT_140009638;
          uVar31 = 0xffffffff;
          dVar40 = DAT_140009640 * dVar39 + _DAT_140009648;
          dVar40 = (double)((ulonglong)dVar40 & 0xffffffff |
                           (ulonglong)((int)((ulonglong)dVar40 >> 0x20) + 0xfcc00000) << 0x20);
          uVar35 = local_d8;
          goto LAB_1400053be;
        }
LAB_1400056f8:
        local_80 = 0;
        goto LAB_140005700;
      }
      dVar40 = dVar38 + dVar38 + _DAT_140009648;
      dVar40 = (double)((ulonglong)dVar40 & 0xffffffff |
                       (ulonglong)((int)((ulonglong)dVar40 >> 0x20) + 0xfcc00000) << 0x20);
      if (uVar1 != 0) {
        uVar31 = 0;
        uVar35 = uVar1;
        dVar39 = dVar38;
LAB_1400053be:
        if (bVar5) {
          pbVar28 = local_a8 + 1;
          dVar40 = DAT_140009670 / *(double *)(PTR_DAT_1400098f0 + (longlong)(int)(uVar35 - 1) * 8)
                   - dVar40;
          *local_a8 = (char)(int)dVar39 + 0x30;
          dVar42 = DAT_140009638;
          dVar41 = DAT_140009630;
          dVar39 = dVar39 - (double)(int)dVar39;
          pbVar37 = pbVar28;
          if (dVar40 <= dVar39) {
            do {
              if (dVar41 - dVar39 < dVar40) {
                uVar22 = (uint)pbVar37[-1];
                goto LAB_140005498;
              }
              local_4c[0] = local_4c[0] + 1;
              if ((int)uVar35 <= (int)local_4c[0]) goto LAB_1400056f8;
              dVar39 = dVar39 * dVar42;
              pbVar28 = pbVar37 + 1;
              dVar40 = dVar40 * dVar42;
              iVar21 = (int)dVar39;
              *pbVar37 = (char)iVar21 + 0x30;
              dVar39 = dVar39 - (double)iVar21;
              pbVar37 = pbVar28;
            } while (dVar40 <= dVar39);
          }
          uVar8 = (uint)NAN(dVar39);
          if (dVar39 != 0.0) {
            uVar8 = 1;
          }
          uVar8 = uVar8 << 4;
          local_7c = uVar31 + 1;
          pbVar29 = local_a8;
          local_a8 = pbVar28;
          goto LAB_140005676;
        }
        dVar40 = dVar40 * *(double *)(PTR_DAT_1400098f0 + (longlong)(int)(uVar35 - 1) * 8);
        local_4c[0] = 1;
        pbVar28 = local_a8;
        dVar42 = dVar39;
        bVar5 = false;
        while( true ) {
          iVar7 = (int)dVar42;
          if (iVar7 != 0) {
            dVar42 = dVar42 - (double)iVar7;
            bVar5 = bVar2;
          }
          pbVar37 = pbVar28 + 1;
          uVar22 = iVar7 + 0x30;
          *pbVar28 = (byte)uVar22;
          if (local_4c[0] == uVar35) break;
          dVar42 = dVar42 * dVar41;
          local_4c[0] = local_4c[0] + 1;
          pbVar28 = pbVar37;
          bVar5 = bVar2;
        }
        if (!bVar5) {
          dVar42 = dVar39;
        }
        if (dVar40 + DAT_140009670 < dVar42) {
LAB_140005498:
          do {
            pbVar28 = pbVar37 + -1;
            if ((char)uVar22 != '9') goto code_r0x0001400054a1;
            if (pbVar28 == local_a8) {
              uVar31 = uVar31 + 1;
              bVar18 = 0x31;
              goto LAB_1400054a8;
            }
            uVar22 = (uint)pbVar37[-2];
            pbVar37 = pbVar28;
          } while( true );
        }
        if (dVar42 < DAT_140009670 - dVar40) {
          uVar8 = (uint)NAN(dVar42);
          if (dVar42 != 0.0) {
            uVar8 = 1;
          }
          uVar8 = uVar8 << 4;
LAB_1400062d0:
          do {
            pbVar28 = pbVar37;
            pbVar37 = pbVar28 + -1;
          } while (pbVar28[-1] == 0x30);
          local_7c = uVar31 + 1;
          pbVar29 = local_a8;
          local_a8 = pbVar28;
          goto LAB_140005676;
        }
        if ((-1 < iVar19) && (-1 < param_1[5])) {
          local_80 = 0;
          dVar41 = *(double *)PTR_DAT_1400098f0;
          goto LAB_140005dcc;
        }
        local_80 = 0;
        puVar14 = (undefined8 *)0x0;
        bVar2 = false;
        goto LAB_14000579e;
      }
LAB_1400056cf:
      if (dVar40 < dVar38 - _DAT_140009650) {
        local_7c = 2;
        puVar16 = (undefined8 *)0x0;
        puVar14 = (undefined8 *)0x0;
        goto LAB_140005652;
      }
      if ((double)((ulonglong)dVar40 ^ _DAT_140009660) <= dVar38 - _DAT_140009650)
      goto LAB_1400056f8;
LAB_14000590b:
      puVar16 = (undefined8 *)0x0;
      puVar14 = (undefined8 *)0x0;
LAB_140005910:
      uVar8 = 0x10;
      local_7c = -local_7c;
      pbVar29 = local_a8;
      goto LAB_140005661;
    }
LAB_140005700:
    if (-1 < iVar19) goto LAB_1400055f0;
LAB_14000570b:
    if (bVar5) {
LAB_140005716:
      local_4c[0] = (iVar7 - iVar24) + 1;
      if (iVar19 - (iVar7 - iVar24) < param_1[1]) {
        if ((param_5 - 3 & 0xfffffffd) == 0) goto LAB_140005cca;
        local_4c[0] = (iVar19 - param_1[1]) + 1;
        if (((int)param_5 < 2 || (int)uVar1 < 1) || ((int)local_4c[0] <= (int)uVar1))
        goto LAB_140005768;
        if ((int)(uVar1 - 1) <= (int)local_bc) {
          uVar26 = local_bc - (uVar1 - 1);
          uVar6 = uVar6 + uVar1;
          local_4c[0] = uVar1;
          uVar9 = uVar25 + uVar1;
          goto LAB_14000577a;
        }
LAB_140005ee9:
        uVar26 = 0;
        uVar6 = uVar6 + uVar1;
        uVar34 = uVar34 + ((uVar1 - 1) - local_bc);
        local_bc = uVar1 - 1;
        local_4c[0] = uVar1;
        uVar9 = uVar1 + uVar25;
      }
      else if ((int)param_5 < 2) {
LAB_140005768:
        uVar6 = uVar6 + local_4c[0];
        uVar9 = local_4c[0] + uVar25;
      }
      else {
LAB_140005cca:
        if ((int)local_bc < (int)(uVar1 - 1)) goto LAB_140005ee9;
        uVar26 = local_bc - (uVar1 - 1);
        if ((int)uVar1 < 0) {
          local_4c[0] = 0;
          uVar25 = uVar25 - uVar1;
        }
        else {
          uVar6 = uVar6 + uVar1;
          uVar9 = uVar1 + uVar25;
          local_4c[0] = uVar1;
        }
      }
LAB_14000577a:
      puVar14 = (undefined8 *)FUN_140006980(1);
      bVar2 = true;
    }
    else {
      puVar14 = (undefined8 *)0x0;
      bVar2 = false;
    }
LAB_14000579e:
    if ((0 < (int)uVar25) && (0 < (int)uVar6)) {
      local_4c[0] = uVar6;
      if ((int)uVar25 <= (int)uVar6) {
        local_4c[0] = uVar25;
      }
      uVar9 = uVar9 - local_4c[0];
      uVar6 = uVar6 - local_4c[0];
      uVar25 = uVar25 - local_4c[0];
    }
    puVar15 = puVar10;
    if (local_bc != 0) {
      if ((bVar2) && (uVar26 != 0)) {
        puVar14 = FUN_140006bb0(puVar14,uVar26);
        puVar15 = (undefined8 *)FUN_140006a40((longlong)puVar14,(longlong)puVar10);
        FUN_140006850(puVar10);
        local_bc = local_bc - uVar26;
        if (local_bc == 0) goto LAB_1400057f2;
      }
      puVar15 = FUN_140006bb0(puVar15,local_bc);
    }
LAB_1400057f2:
    puVar16 = (undefined8 *)FUN_140006980(1);
    if (uVar34 == 0) {
      bVar5 = false;
      if ((((int)param_5 < 2) && (iVar24 == 1)) && (param_1[1] + 1 < param_2)) {
        uVar9 = uVar9 + 1;
        bVar5 = true;
        uVar6 = uVar6 + 1;
      }
      uVar35 = 0x1f;
    }
    else {
      puVar16 = FUN_140006bb0(puVar16,uVar34);
      if ((((int)param_5 < 2) && (iVar24 == 1)) && (param_1[1] + 1 < param_2)) {
        uVar9 = uVar9 + 1;
        bVar5 = true;
        uVar6 = uVar6 + 1;
      }
      else {
        bVar5 = false;
      }
      puVar11 = (uint *)((longlong)puVar16 +
                        (longlong)(*(int *)((longlong)puVar16 + 0x14) + -1) * 4 + 0x18);
      uVar35 = 0x1f;
      if (*puVar11 != 0) {
        for (; *puVar11 >> uVar35 == 0; uVar35 = uVar35 - 1) {
        }
      }
      uVar35 = uVar35 ^ 0x1f;
    }
    uVar35 = (uVar35 - uVar6) - 4 & 0x1f;
    puVar10 = puVar15;
    local_4c[0] = uVar35;
    if (0 < (int)(uVar9 + uVar35)) {
      puVar10 = (undefined8 *)FUN_140006d40(puVar15,uVar9 + uVar35);
    }
    if (0 < (int)(uVar6 + local_4c[0])) {
      puVar16 = (undefined8 *)FUN_140006d40(puVar16,uVar6 + local_4c[0]);
    }
    bVar3 = 2 < (int)param_5;
    if ((bVar4) && (uVar6 = FUN_140006e70((longlong)puVar10,(longlong)puVar16), (int)uVar6 < 0)) {
      uVar6 = uVar33 - 1;
      puVar10 = FUN_1400068c0(puVar10,10,0);
      if (bVar2) {
        puVar14 = FUN_1400068c0(puVar14,10,0);
        if (!bVar3 || 0 < (int)local_d8) {
          local_7c = uVar33;
          goto LAB_140005954;
        }
      }
      else if (!bVar3 || 0 < (int)local_d8) {
        local_7c = uVar33;
        goto LAB_140005bb0;
      }
LAB_1400058a4:
      if (local_d8 == 0) {
        puVar16 = FUN_1400068c0(puVar16,5,0);
        uVar35 = FUN_140006e70((longlong)puVar10,(longlong)puVar16);
        if (0 < (int)uVar35) {
          local_7c = uVar6 + 2;
          goto LAB_140005652;
        }
      }
      goto LAB_140005910;
    }
    local_d8 = uVar1;
    if (((int)uVar1 < 1) && (uVar6 = uVar33, bVar3)) goto LAB_1400058a4;
    local_7c = uVar33 + 1;
    if (bVar2) {
LAB_140005954:
      puVar15 = puVar14;
      if (0 < (int)(uVar35 + uVar25)) {
        puVar15 = (undefined8 *)FUN_140006d40(puVar14,uVar35 + uVar25);
      }
      puVar14 = puVar15;
      if (bVar5) {
        puVar14 = (undefined8 *)FUN_140006750(*(int *)(puVar15 + 1));
        memcpy(puVar14 + 2,puVar15 + 2,(longlong)*(int *)((longlong)puVar15 + 0x14) * 4 + 8);
        puVar14 = (undefined8 *)FUN_140006d40(puVar14,1);
      }
      local_4c[0] = 1;
      pbVar28 = local_a8;
LAB_140005a3a:
      iVar7 = FUN_140004d20((longlong)puVar10,(longlong)puVar16);
      uVar35 = iVar7 + 0x30;
      uVar6 = FUN_140006e70((longlong)puVar10,(longlong)puVar15);
      puVar17 = (undefined8 *)FUN_140006ec0((longlong)puVar16,(longlong)puVar14);
      bVar18 = (byte)uVar35;
      if (*(int *)(puVar17 + 2) == 0) {
        uVar33 = FUN_140006e70((longlong)puVar10,(longlong)puVar17);
        FUN_140006850(puVar17);
        if ((uVar33 == 0 && param_5 == 0) && (uVar33 = 0, (*param_3 & 1) == 0 && local_80 == 0)) {
          if (uVar35 == 0x39) {
            pbVar37 = pbVar28 + 1;
            goto LAB_14000644b;
          }
          if ((int)uVar6 < 1) {
            uVar8 = 0x10;
            if (*(int *)((longlong)puVar10 + 0x14) < 2) {
              uVar8 = (uint)(*(int *)(puVar10 + 3) != 0) << 4;
            }
          }
          else {
            uVar8 = 0x20;
            bVar18 = (char)iVar7 + 0x31;
          }
          *pbVar28 = bVar18;
          pbVar37 = pbVar28 + 1;
          goto LAB_140005af0;
        }
      }
      else {
        FUN_140006850(puVar17);
        uVar33 = 1;
      }
      if (((int)uVar6 < 0) || ((uVar6 == 0 && param_5 == 0 && ((*param_3 & 1) == 0)))) {
        if (local_80 == 0) {
          if (0 < (int)uVar33) goto LAB_1400061fd;
        }
        else {
          if ((1 < *(int *)((longlong)puVar10 + 0x14)) || (*(int *)(puVar10 + 3) != 0)) {
            if (local_80 == 2) goto LAB_140006258;
            while( true ) {
              pbVar37 = pbVar28 + 1;
              uVar6 = FUN_140006e70((longlong)puVar16,(longlong)puVar14);
              if ((int)uVar6 < 1) break;
              *pbVar28 = (byte)uVar35;
              puVar17 = FUN_1400068c0(puVar14,10,0);
              if (puVar15 == puVar14) {
                puVar15 = puVar17;
              }
              puVar10 = FUN_1400068c0(puVar10,10,0);
              iVar7 = FUN_140004d20((longlong)puVar10,(longlong)puVar16);
              uVar35 = iVar7 + 0x30;
              puVar14 = puVar17;
              pbVar28 = pbVar37;
            }
            if (uVar35 == 0x39) {
LAB_14000644b:
              *pbVar28 = 0x39;
              pbVar28 = pbVar37;
              goto LAB_140005eb9;
            }
            uVar35 = uVar35 + 1;
            local_80 = 0x20;
LAB_1400060e5:
            *pbVar28 = (byte)uVar35;
            uVar8 = local_80;
            goto LAB_140005af0;
          }
          if ((int)uVar33 < 1) {
            pbVar37 = pbVar28 + 1;
            local_80 = uVar8;
            goto LAB_1400060e5;
          }
LAB_1400061fd:
          puVar10 = (undefined8 *)FUN_140006d40(puVar10,1);
          uVar6 = FUN_140006e70((longlong)puVar10,(longlong)puVar16);
          if (((int)uVar6 < 1) && ((uVar6 != 0 || ((uVar35 & 1) == 0)))) {
            local_80 = 0x20;
            goto LAB_14000624e;
          }
          if (uVar35 == 0x39) {
            pbVar37 = pbVar28 + 1;
            goto LAB_14000644b;
          }
          local_80 = 0x20;
          uVar35 = iVar7 + 0x31;
        }
LAB_14000624e:
        if (*(int *)((longlong)puVar10 + 0x14) < 2) {
          if (*(int *)(puVar10 + 3) == 0) {
            pbVar37 = pbVar28 + 1;
          }
          else {
            local_80 = 0x10;
            pbVar37 = pbVar28 + 1;
          }
        }
        else {
LAB_140006258:
          pbVar37 = pbVar28 + 1;
          local_80 = 0x10;
        }
        goto LAB_1400060e5;
      }
      pbVar37 = pbVar28 + 1;
      if ((0 < (int)uVar33) && (local_80 != 2)) {
        if (uVar35 == 0x39) goto LAB_14000644b;
        *pbVar28 = (char)iVar7 + 0x31;
        uVar8 = 0x20;
        goto LAB_140005af0;
      }
      *pbVar28 = bVar18;
      if (local_4c[0] != local_d8) goto code_r0x0001400059ef;
      goto LAB_140005c06;
    }
LAB_140005bb0:
    local_4c[0] = 1;
    pbVar28 = local_a8;
    while( true ) {
      pbVar37 = pbVar28 + 1;
      iVar7 = FUN_140004d20((longlong)puVar10,(longlong)puVar16);
      uVar35 = iVar7 + 0x30;
      *pbVar28 = (byte)uVar35;
      if ((int)local_d8 <= (int)local_4c[0]) break;
      puVar10 = FUN_1400068c0(puVar10,10,0);
      local_4c[0] = local_4c[0] + 1;
      pbVar28 = pbVar37;
    }
    puVar15 = (undefined8 *)0x0;
LAB_140005c06:
    if (local_80 == 0) {
      puVar10 = (undefined8 *)FUN_140006d40(puVar10,1);
      uVar6 = FUN_140006e70((longlong)puVar10,(longlong)puVar16);
      if (((int)uVar6 < 1) && ((uVar6 != 0 || ((uVar35 & 1) == 0)))) goto LAB_140005ffa;
LAB_140005ea6:
      pbVar28 = pbVar37;
LAB_140005eb9:
      do {
        pbVar37 = pbVar28;
        pbVar28 = pbVar37 + -1;
        if (pbVar37[-1] != 0x39) {
          *pbVar28 = pbVar37[-1] + 1;
          uVar8 = 0x20;
          goto LAB_140005af0;
        }
      } while (pbVar28 != local_a8);
      local_7c = local_7c + 1;
      *local_a8 = 0x31;
      uVar8 = 0x20;
    }
    else {
      if (local_80 == 2) {
LAB_140005ffa:
        uVar8 = 0x10;
        pbVar28 = pbVar37;
        if (*(int *)((longlong)puVar10 + 0x14) < 2) {
          iVar7 = *(int *)(puVar10 + 3);
          goto LAB_140005c31;
        }
      }
      else {
        if ((1 < *(int *)((longlong)puVar10 + 0x14)) || (iVar7 = 0, *(int *)(puVar10 + 3) != 0))
        goto LAB_140005ea6;
LAB_140005c31:
        uVar8 = (uint)(iVar7 != 0) << 4;
        pbVar28 = pbVar37;
      }
      do {
        pbVar37 = pbVar28;
        pbVar28 = pbVar37 + -1;
      } while (pbVar37[-1] == 0x30);
    }
LAB_140005af0:
    FUN_140006850(puVar16);
    pbVar29 = local_a8;
    local_a8 = pbVar37;
    if (puVar14 == (undefined8 *)0x0) goto LAB_140005676;
    if ((puVar15 != (undefined8 *)0x0) && (puVar15 != puVar14)) {
      FUN_140006850(puVar15);
    }
  }
  else {
    param_5 = 0;
    bVar2 = iVar30 + 0x3fdU < 0x7f8;
LAB_1400054e0:
    local_4c[0] = (int)((double)iVar7 * _DAT_140009628) + 3;
    local_a8 = (byte *)FUN_140004c30(local_4c[0]);
    local_80 = param_1[3] - 1;
    if (local_80 != 0) {
      local_7c = 0;
      bVar5 = true;
      local_d8 = 0xffffffff;
      uVar1 = 0xffffffff;
LAB_14000530f:
      uVar31 = 2;
      if (-1 < (int)local_80) {
        uVar31 = local_80;
      }
      local_80 = uVar31;
      if ((uVar35 & 8) != 0) {
        local_80 = 3 - uVar31;
        goto LAB_140005334;
      }
      goto LAB_140005700;
    }
    local_7c = 0;
    if (iVar19 < 0) {
      local_d8 = 0xffffffff;
      uVar1 = 0xffffffff;
      goto LAB_140005716;
    }
    bVar5 = true;
    local_d8 = 0xffffffff;
    uVar1 = 0xffffffff;
LAB_1400055f0:
    if (param_1[5] < (int)uVar33) goto LAB_14000570b;
    dVar41 = *(double *)(PTR_DAT_1400098f0 + (longlong)(int)uVar33 * 8);
    if ((-1 < (int)local_7c) || (0 < (int)uVar1)) {
LAB_140005dcc:
      local_4c[0] = 1;
      uVar35 = (uint)(dVar38 / dVar41);
      *local_a8 = (char)uVar35 + 0x30;
      dVar40 = DAT_140009638;
      local_7c = uVar33 + 1;
      dVar38 = dVar38 - (double)(int)uVar35 * dVar41;
      pbVar28 = local_a8;
      while( true ) {
        pbVar37 = pbVar28 + 1;
        pbVar29 = local_a8;
        if (dVar38 == 0.0) break;
        if (local_4c[0] == uVar1) {
          uVar31 = uVar33;
          if (local_80 != 0) {
            if (local_80 == 1) {
              uVar22 = (uint)*pbVar28;
              goto LAB_140005498;
            }
            uVar8 = 0x10;
            local_a8 = pbVar37;
            goto LAB_140005676;
          }
          uVar22 = (uint)*pbVar28;
          if ((dVar41 < dVar38 + dVar38) || ((dVar38 + dVar38 == dVar41 && ((uVar35 & 1) != 0))))
          goto LAB_140005498;
          uVar8 = 0x10;
          goto LAB_1400062d0;
        }
        local_4c[0] = local_4c[0] + 1;
        uVar35 = (uint)((dVar38 * dVar40) / dVar41);
        *pbVar37 = (char)uVar35 + 0x30;
        dVar38 = dVar38 * dVar40 - (double)(int)uVar35 * dVar41;
        pbVar28 = pbVar37;
      }
      local_a8 = pbVar37;
      goto LAB_140005676;
    }
    if ((uVar1 != 0) || (dVar38 <= dVar41 * _DAT_140009650)) goto LAB_14000590b;
    local_7c = uVar33 + 2;
    puVar16 = (undefined8 *)0x0;
    puVar14 = (undefined8 *)0x0;
LAB_140005652:
    *local_a8 = 0x31;
    uVar8 = 0x20;
    pbVar29 = local_a8;
    local_a8 = local_a8 + 1;
LAB_140005661:
    FUN_140006850(puVar16);
    if (puVar14 == (undefined8 *)0x0) goto LAB_140005676;
  }
  FUN_140006850(puVar14);
LAB_140005676:
  FUN_140006850(puVar10);
  *local_a8 = 0;
  *param_7 = local_7c;
  if (param_8 != (undefined8 *)0x0) {
    *param_8 = local_a8;
  }
  *param_4 = *param_4 | uVar8;
  return (int *)pbVar29;
}




void FUN_1400064c0(longlong param_1,uint param_2)

{
  uint *puVar1;
  sbyte sVar2;
  int iVar3;
  uint *puVar4;
  longlong lVar5;
  uint *puVar6;
  uint *puVar7;
  uint *puVar8;
  uint uVar9;
  longlong lVar10;
  
  lVar5 = (longlong)*(int *)(param_1 + 0x14);
  if ((int)param_2 >> 5 < *(int *)(param_1 + 0x14)) {
    puVar1 = (uint *)(param_1 + 0x18);
    lVar10 = (longlong)((int)param_2 >> 5);
    puVar4 = puVar1 + lVar5;
    puVar7 = puVar1 + lVar10;
    if ((param_2 & 0x1f) == 0) {
      puVar6 = puVar1;
      if (puVar4 <= puVar7) goto LAB_1400064df;
      do {
        puVar8 = puVar7 + 1;
        *puVar6 = *puVar7;
        puVar7 = puVar8;
        puVar6 = puVar6 + 1;
      } while (puVar8 < puVar4);
      puVar4 = puVar1 + (lVar5 - lVar10);
    }
    else {
      sVar2 = (sbyte)(param_2 & 0x1f);
      uVar9 = *puVar7 >> sVar2;
      if (puVar7 + 1 < puVar4) {
        puVar6 = puVar1;
        puVar7 = puVar7 + 1;
        do {
          puVar8 = puVar7 + 1;
          *puVar6 = *puVar7 << (0x20U - sVar2 & 0x1f) | uVar9;
          uVar9 = *puVar7 >> sVar2;
          puVar6 = puVar6 + 1;
          puVar7 = puVar8;
        } while (puVar8 < puVar4);
        puVar4 = (uint *)(param_1 + 0x14 + (lVar5 - lVar10) * 4);
        *puVar4 = uVar9;
        if (uVar9 == 0) goto LAB_140006596;
      }
      else {
        *(uint *)(param_1 + 0x18) = uVar9;
        if (uVar9 == 0) goto LAB_1400064df;
        puVar4 = puVar1;
      }
      puVar4 = puVar4 + 1;
    }
LAB_140006596:
    iVar3 = (int)((longlong)puVar4 - (longlong)puVar1 >> 2);
    *(int *)(param_1 + 0x14) = iVar3;
    if (iVar3 != 0) {
      return;
    }
  }
  else {
LAB_1400064df:
    *(undefined4 *)(param_1 + 0x14) = 0;
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  return;
}




int FUN_1400065d0(longlong param_1)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  
  puVar4 = (uint *)(param_1 + 0x18);
  puVar1 = puVar4 + *(int *)(param_1 + 0x14);
  iVar5 = 0;
  while( true ) {
    if (puVar1 <= puVar4) {
      return iVar5;
    }
    if (*puVar4 != 0) break;
    puVar4 = puVar4 + 1;
    iVar5 = iVar5 + 0x20;
  }
  if (puVar1 <= puVar4) {
    return iVar5;
  }
  iVar3 = 0;
  for (uVar2 = *puVar4; (uVar2 & 1) == 0; uVar2 = uVar2 >> 1 | 0x80000000) {
    iVar3 = iVar3 + 1;
  }
  return iVar5 + iVar3;
}




/* WARNING: Removing unreachable block (ram,0x0001400066e3) */
/* WARNING: Removing unreachable block (ram,0x0001400066c8) */
/* WARNING: Removing unreachable block (ram,0x0001400066d4) */

void FUN_140006610(int param_1)

{
  if (DAT_14000caf0 != 2) {
    if (DAT_14000caf0 != 0) {
      if (DAT_14000caf0 == 1) {
        do {
          Sleep(1);
        } while (DAT_14000caf0 == 1);
        if (DAT_14000caf0 == 2) goto LAB_1400066a6;
      }
      return;
    }
    LOCK();
    DAT_14000caf0 = 1;
    UNLOCK();
    InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb00);
    InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb28);
    FUN_140001440(FUN_140006700);
    DAT_14000caf0 = 2;
  }
LAB_1400066a6:
                    /* WARNING: Could not recover jumptable at 0x0001400066ba. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  EnterCriticalSection((LPCRITICAL_SECTION)(&DAT_14000cb00 + (-param_1 & 0x28)));
  return;
}




void FUN_140006700(void)

{
  int iVar1;
  
  iVar1 = DAT_14000caf0;
  LOCK();
  DAT_14000caf0 = 3;
  UNLOCK();
  if (iVar1 == 2) {
    DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb00);
                    /* WARNING: Could not recover jumptable at 0x000140006748. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    DeleteCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb28);
    return;
  }
  return;
}




void FUN_140006750(int param_1)

{
  int iVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  int iVar4;
  
  FUN_140006610(0);
  iVar1 = DAT_14000caf0;
  if (param_1 < 10) {
    puVar2 = *(undefined8 **)(&DAT_14000caa0 + (longlong)param_1 * 8);
    if (puVar2 != (undefined8 *)0x0) {
      *(undefined8 *)(&DAT_14000caa0 + (longlong)param_1 * 8) = *puVar2;
      goto joined_r0x0001400067df;
    }
    iVar4 = 1 << ((byte)param_1 & 0x1f);
    uVar3 = (longlong)(iVar4 + -1) * 4 + 0x27U >> 3;
    if (0x120 < ((longlong)(PTR_DAT_140008060 + -0x14000c1a0) >> 3) + uVar3) goto LAB_1400067c4;
    puVar2 = (undefined8 *)PTR_DAT_140008060;
    PTR_DAT_140008060 = PTR_DAT_140008060 + uVar3 * 8;
  }
  else {
    iVar4 = 1 << ((byte)param_1 & 0x1f);
    uVar3 = (longlong)(iVar4 + -1) * 4 + 0x27U >> 3 & 0xffffffff;
LAB_1400067c4:
    puVar2 = malloc(uVar3 << 3);
    if (puVar2 == (undefined8 *)0x0) {
      return;
    }
  }
  iVar1 = DAT_14000caf0;
  *(int *)(puVar2 + 1) = param_1;
  *(int *)((longlong)puVar2 + 0xc) = iVar4;
joined_r0x0001400067df:
  if (iVar1 == 2) {
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb00);
  }
  puVar2[2] = 0;
  return;
}




void FUN_140006850(undefined8 *param_1)

{
  undefined8 uVar1;
  bool bVar2;
  
  if (param_1 != (undefined8 *)0x0) {
    if (9 < *(int *)(param_1 + 1)) {
      free(param_1);
      return;
    }
    FUN_140006610(0);
    bVar2 = DAT_14000caf0 == 2;
    uVar1 = *(undefined8 *)(&DAT_14000caa0 + (longlong)*(int *)(param_1 + 1) * 8);
    *(undefined8 **)(&DAT_14000caa0 + (longlong)*(int *)(param_1 + 1) * 8) = param_1;
    *param_1 = uVar1;
    if (bVar2) {
                    /* WARNING: Could not recover jumptable at 0x0001400068b5. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb00);
      return;
    }
  }
  return;
}




undefined8 * FUN_1400068c0(undefined8 *param_1,int param_2,int param_3)

{
  int iVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  longlong lVar4;
  undefined4 uVar5;
  ulonglong uVar6;
  
  iVar1 = *(int *)((longlong)param_1 + 0x14);
  uVar6 = (ulonglong)param_3;
  lVar4 = 0;
  do {
    uVar2 = (ulonglong)*(uint *)((longlong)param_1 + lVar4 * 4 + 0x18) * (longlong)param_2 + uVar6;
    *(int *)((longlong)param_1 + lVar4 * 4 + 0x18) = (int)uVar2;
    lVar4 = lVar4 + 1;
    uVar6 = uVar2 >> 0x20;
  } while ((int)lVar4 < iVar1);
  puVar3 = param_1;
  if (uVar6 != 0) {
    uVar5 = (undefined4)(uVar2 >> 0x20);
    if (iVar1 < *(int *)((longlong)param_1 + 0xc)) {
      *(undefined4 *)((longlong)param_1 + (longlong)iVar1 * 4 + 0x18) = uVar5;
      *(int *)((longlong)param_1 + 0x14) = iVar1 + 1;
    }
    else {
      puVar3 = (undefined8 *)FUN_140006750(*(int *)(param_1 + 1) + 1);
      if (puVar3 != (undefined8 *)0x0) {
        memcpy(puVar3 + 2,param_1 + 2,(longlong)*(int *)((longlong)param_1 + 0x14) * 4 + 8);
        FUN_140006850(param_1);
        *(undefined4 *)((longlong)puVar3 + (longlong)iVar1 * 4 + 0x18) = uVar5;
        *(int *)((longlong)puVar3 + 0x14) = iVar1 + 1;
      }
    }
  }
  return puVar3;
}




void FUN_140006980(undefined4 param_1)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  
  FUN_140006610(0);
  if (DAT_14000caa8 == (undefined8 *)0x0) {
    if (((longlong)(PTR_DAT_140008060 + -0x14000c1a0) >> 3) + 5U < 0x121) {
      puVar3 = (undefined8 *)PTR_DAT_140008060;
      PTR_DAT_140008060 = PTR_DAT_140008060 + 0x28;
    }
    else {
      puVar3 = malloc(0x28);
      if (puVar3 == (undefined8 *)0x0) {
        return;
      }
    }
    iVar1 = DAT_14000caf0;
    puVar3[1] = DAT_1400097c8;
  }
  else {
    puVar3 = DAT_14000caa8;
    DAT_14000caa8 = (undefined8 *)*DAT_14000caa8;
    iVar1 = DAT_14000caf0;
  }
  if (iVar1 == 2) {
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb00);
  }
  uVar2 = DAT_1400097d0;
  *(undefined4 *)(puVar3 + 3) = param_1;
  puVar3[2] = uVar2;
  return;
}




longlong FUN_140006a40(longlong param_1,longlong param_2)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  longlong lVar7;
  ulonglong uVar8;
  int iVar9;
  uint *puVar10;
  uint *puVar11;
  int iVar12;
  uint *puVar13;
  ulonglong uVar14;
  longlong lVar15;
  uint *puVar16;
  uint *puVar17;
  
  iVar3 = *(int *)(param_1 + 0x14);
  iVar9 = *(int *)(param_2 + 0x14);
  lVar15 = param_1;
  iVar4 = iVar9;
  if (iVar9 <= iVar3) {
    lVar15 = param_2;
    param_2 = param_1;
    iVar4 = iVar3;
    iVar3 = iVar9;
  }
  iVar9 = *(int *)(param_2 + 8);
  iVar12 = iVar4 + iVar3;
  if (*(int *)(param_2 + 0xc) < iVar12) {
    iVar9 = iVar9 + 1;
  }
  lVar7 = FUN_140006750(iVar9);
  if (lVar7 != 0) {
    puVar17 = (uint *)(lVar7 + 0x18);
    puVar13 = puVar17 + iVar12;
    if (puVar17 < puVar13) {
      memset(puVar17,0,((longlong)puVar13 + (-0x19 - lVar7) & 0xfffffffffffffffcU) + 4);
    }
    puVar16 = (uint *)(lVar15 + 0x18);
    puVar1 = puVar16 + iVar3;
    puVar2 = (uint *)(param_2 + 0x18) + iVar4;
    if (puVar16 < puVar1) {
      lVar15 = 4;
      if ((uint *)(param_2 + 0x19U) <= puVar2) {
        lVar15 = ((longlong)puVar2 + (-0x19 - param_2) & 0xfffffffffffffffcU) + 4;
      }
      do {
        while( true ) {
          uVar5 = *puVar16;
          puVar16 = puVar16 + 1;
          if (uVar5 == 0) break;
          uVar14 = 0;
          puVar10 = puVar17;
          puVar11 = (uint *)(param_2 + 0x18);
          do {
            uVar6 = *puVar11;
            puVar11 = puVar11 + 1;
            uVar8 = (ulonglong)uVar6 * (ulonglong)uVar5 + (ulonglong)*puVar10 + uVar14;
            *puVar10 = (uint)uVar8;
            uVar14 = uVar8 >> 0x20;
            puVar10 = puVar10 + 1;
          } while (puVar11 < puVar2);
          *(int *)((longlong)puVar17 + lVar15) = (int)(uVar8 >> 0x20);
          puVar17 = puVar17 + 1;
          if (puVar1 <= puVar16) goto LAB_140006b78;
        }
        puVar17 = puVar17 + 1;
      } while (puVar16 < puVar1);
    }
LAB_140006b78:
    if (0 < iVar12) {
      do {
        puVar17 = puVar13 + -1;
        puVar13 = puVar13 + -1;
        if (*puVar17 != 0) break;
        iVar12 = iVar12 + -1;
      } while (iVar12 != 0);
    }
    *(int *)(lVar7 + 0x14) = iVar12;
  }
  return lVar7;
}




undefined8 * FUN_140006bb0(undefined8 *param_1,uint param_2)

{
  uint uVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  uint uVar4;
  
  if (((param_2 & 3) == 0) ||
     (param_1 = FUN_1400068c0(param_1,*(int *)(&DAT_140009680 +
                                              (longlong)(int)((param_2 & 3) - 1) * 4),0),
     param_1 != (undefined8 *)0x0)) {
    uVar4 = (int)param_2 >> 2;
    if (uVar4 == 0) {
      return param_1;
    }
    puVar3 = DAT_14000c180;
    if (DAT_14000c180 == (undefined8 *)0x0) {
      FUN_140006610(1);
      puVar3 = DAT_14000c180;
      if (DAT_14000c180 == (undefined8 *)0x0) {
        puVar3 = (undefined8 *)FUN_140006750(1);
        if (puVar3 == (undefined8 *)0x0) {
          DAT_14000c180 = (undefined8 *)0x0;
          goto LAB_140006cb8;
        }
        DAT_14000c180 = puVar3;
        *(undefined8 *)((longlong)puVar3 + 0x14) = 0x27100000001;
        *puVar3 = 0;
      }
      if (DAT_14000caf0 == 2) {
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb28);
      }
    }
    while( true ) {
      uVar1 = uVar4 & 1;
      uVar4 = (int)uVar4 >> 1;
      if (uVar1 != 0) {
        puVar2 = (undefined8 *)FUN_140006a40((longlong)param_1,(longlong)puVar3);
        if (puVar2 == (undefined8 *)0x0) goto LAB_140006cb8;
        FUN_140006850(param_1);
        param_1 = puVar2;
      }
      if (uVar4 == 0) break;
      puVar2 = (undefined8 *)*puVar3;
      if (puVar2 == (undefined8 *)0x0) {
        FUN_140006610(1);
        puVar2 = (undefined8 *)*puVar3;
        if (puVar2 == (undefined8 *)0x0) {
          puVar2 = (undefined8 *)FUN_140006a40((longlong)puVar3,(longlong)puVar3);
          *puVar3 = puVar2;
          if (puVar2 == (undefined8 *)0x0) goto LAB_140006cb8;
          *puVar2 = 0;
        }
        if (DAT_14000caf0 == 2) {
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_14000cb28);
        }
      }
      puVar3 = puVar2;
    }
  }
  else {
LAB_140006cb8:
    param_1 = (undefined8 *)0x0;
  }
  return param_1;
}




longlong FUN_140006d40(undefined8 *param_1,uint param_2)

{
  uint *puVar1;
  int iVar2;
  sbyte sVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint *puVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  int iVar13;
  
  iVar6 = *(int *)(param_1 + 1);
  uVar8 = (int)param_2 >> 5;
  iVar7 = *(int *)((longlong)param_1 + 0x14) + uVar8;
  iVar13 = iVar7 + 1;
  for (iVar2 = *(int *)((longlong)param_1 + 0xc); iVar2 < iVar13; iVar2 = iVar2 * 2) {
    iVar6 = iVar6 + 1;
  }
  lVar4 = FUN_140006750(iVar6);
  if (lVar4 == 0) {
    return 0;
  }
  puVar10 = (uint *)(lVar4 + 0x18);
  puVar11 = puVar10;
  if (0 < (int)uVar8) {
    puVar11 = puVar10 + uVar8;
    memset(puVar10,0,(ulonglong)uVar8 * 4);
  }
  puVar10 = (uint *)(param_1 + 3);
  puVar1 = puVar10 + *(int *)((longlong)param_1 + 0x14);
  if ((param_2 & 0x1f) == 0) {
    do {
      puVar9 = puVar11 + 1;
      puVar12 = puVar10 + 1;
      *puVar11 = *puVar10;
      if (puVar1 <= puVar12) break;
      puVar11 = puVar11 + 2;
      puVar10 = puVar10 + 2;
      *puVar9 = *puVar12;
    } while (puVar10 < puVar1);
  }
  else {
    uVar8 = 0;
    sVar3 = (sbyte)(param_2 & 0x1f);
    puVar12 = puVar11;
    do {
      puVar9 = puVar10 + 1;
      *puVar12 = *puVar10 << sVar3 | uVar8;
      uVar8 = *puVar10 >> (0x20U - sVar3 & 0x1f);
      puVar10 = puVar9;
      puVar12 = puVar12 + 1;
    } while (puVar9 < puVar1);
    lVar5 = ((longlong)puVar1 + (-0x19 - (longlong)param_1) & 0xfffffffffffffffcU) + 4;
    if (puVar1 < (uint *)((longlong)param_1 + 0x19U)) {
      lVar5 = 4;
    }
    *(uint *)((longlong)puVar11 + lVar5) = uVar8;
    if (uVar8 != 0) goto LAB_140006e32;
  }
  iVar13 = iVar7;
LAB_140006e32:
  *(int *)(lVar4 + 0x14) = iVar13;
  FUN_140006850(param_1);
  return lVar4;
}




uint FUN_140006e70(longlong param_1,longlong param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint uVar4;
  
  iVar1 = *(int *)(param_2 + 0x14);
  uVar4 = *(int *)(param_1 + 0x14) - iVar1;
  if (uVar4 == 0) {
    puVar2 = (uint *)(param_1 + 0x18) + iVar1;
    puVar3 = (uint *)(param_2 + 0x18 + (longlong)iVar1 * 4);
    do {
      puVar2 = puVar2 + -1;
      puVar3 = puVar3 + -1;
      if (*puVar2 != *puVar3) {
        return -(uint)(*puVar2 < *puVar3) | 1;
      }
    } while ((uint *)(param_1 + 0x18) < puVar2);
  }
  return uVar4;
}




longlong FUN_140006ec0(longlong param_1,longlong param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  longlong lVar5;
  ulonglong uVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  uint *puVar10;
  ulonglong uVar11;
  int *piVar12;
  undefined4 uVar13;
  uint uVar14;
  uint *puVar15;
  ulonglong uVar16;
  bool bVar17;
  
  iVar3 = *(int *)(param_2 + 0x14);
  lVar8 = param_1;
  if (*(int *)(param_1 + 0x14) == iVar3) {
    puVar4 = (uint *)(param_1 + 0x18U) + iVar3;
    puVar10 = (uint *)(param_2 + 0x18 + (longlong)iVar3 * 4);
    do {
      puVar4 = puVar4 + -1;
      puVar10 = puVar10 + -1;
      if (*puVar4 != *puVar10) {
        uVar13 = 1;
        if (*puVar10 <= *puVar4) goto LAB_140006f1e;
        goto LAB_140006f29;
      }
    } while ((uint *)(param_1 + 0x18U) < puVar4);
    lVar5 = FUN_140006750(0);
    if (lVar5 != 0) {
      *(undefined8 *)(lVar5 + 0x14) = 1;
    }
  }
  else {
    uVar13 = 1;
    if (-1 < *(int *)(param_1 + 0x14) - iVar3) {
LAB_140006f1e:
      uVar13 = 0;
      lVar8 = param_2;
      param_2 = param_1;
    }
LAB_140006f29:
    lVar5 = FUN_140006750(*(int *)(param_2 + 8));
    if (lVar5 != 0) {
      *(undefined4 *)(lVar5 + 0x10) = uVar13;
      uVar14 = *(uint *)(param_2 + 0x14);
      uVar6 = (ulonglong)(int)uVar14;
      lVar9 = 0x18;
      uVar11 = 0;
      puVar4 = (uint *)(param_2 + 0x18 + uVar6 * 4);
      uVar16 = lVar8 + 0x18 + (longlong)*(int *)(lVar8 + 0x14) * 4;
      do {
        lVar7 = ((ulonglong)*(uint *)(param_2 + lVar9) - (ulonglong)*(uint *)(lVar8 + lVar9)) -
                uVar11;
        iVar3 = (int)lVar7;
        *(int *)(lVar5 + lVar9) = iVar3;
        lVar9 = lVar9 + 4;
        uVar11 = (ulonglong)((uint)((ulonglong)lVar7 >> 0x20) & 1);
      } while ((ulonglong)(lVar9 + lVar8) < uVar16);
      bVar17 = uVar16 < lVar8 + 0x19U;
      uVar16 = (uVar16 - lVar8) - 0x19 >> 2;
      lVar8 = uVar16 * 4 + 4;
      if (bVar17) {
        lVar8 = 4;
      }
      puVar15 = (uint *)(param_2 + 0x18 + lVar8);
      piVar1 = (int *)(lVar5 + 0x18 + lVar8);
      puVar10 = puVar15;
      piVar12 = piVar1;
      if (puVar15 < puVar4) {
        do {
          uVar2 = *puVar10;
          puVar10 = puVar10 + 1;
          iVar3 = (int)(uVar2 - uVar11);
          *piVar12 = iVar3;
          uVar11 = (ulonglong)((uint)(uVar2 - uVar11 >> 0x20) & 1);
          piVar12 = piVar12 + 1;
        } while (puVar10 < puVar4);
        lVar8 = (longlong)piVar1 +
                ((longlong)puVar4 + (-1 - (longlong)puVar15) & 0xfffffffffffffffcU);
      }
      else {
        lVar8 = uVar16 << 2;
        if (bVar17) {
          lVar8 = 0;
        }
        lVar8 = lVar5 + 0x18 + lVar8;
      }
      while (iVar3 == 0) {
        piVar1 = (int *)(lVar8 + -4);
        lVar8 = lVar8 + -4;
        uVar14 = (int)uVar6 - 1;
        uVar6 = (ulonglong)uVar14;
        iVar3 = *piVar1;
      }
      *(uint *)(lVar5 + 0x14) = uVar14;
    }
  }
  return lVar5;
}




ulonglong FUN_140007090(longlong param_1,int *param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  byte bVar4;
  uint uVar5;
  ulonglong uVar6;
  uint uVar7;
  
  uVar1 = param_1 + 0x18;
  lVar2 = uVar1 + (longlong)*(int *)(param_1 + 0x14) * 4;
  uVar3 = *(uint *)(lVar2 + -4);
  uVar7 = 0x1f;
  if (uVar3 != 0) {
    for (; uVar3 >> uVar7 == 0; uVar7 = uVar7 - 1) {
    }
  }
  uVar7 = uVar7 ^ 0x1f;
  *param_2 = 0x20 - uVar7;
  if ((int)uVar7 < 0xb) {
    uVar5 = 0;
    bVar4 = 0xb - (char)uVar7;
    if (uVar1 < lVar2 - 4U) {
      uVar5 = *(uint *)(lVar2 + -8) >> (bVar4 & 0x1f);
    }
    return CONCAT44(uVar3 >> (bVar4 & 0x1f),uVar3 << ((char)uVar7 + 0x15U & 0x1f) | uVar5) |
           0x3ff0000000000000;
  }
  bVar4 = (byte)(uVar7 - 0xb);
  if (uVar1 < lVar2 - 4U) {
    uVar5 = *(uint *)(lVar2 + -8);
    uVar6 = (ulonglong)uVar5;
    if (uVar7 - 0xb != 0) {
      uVar3 = uVar3 << (bVar4 & 0x1f) | uVar5 >> (0x20 - bVar4 & 0x1f);
      uVar5 = uVar5 << (bVar4 & 0x1f);
      uVar6 = (ulonglong)uVar5;
      if (uVar1 < lVar2 - 8U) {
        return CONCAT44(uVar3,uVar5 | *(uint *)(lVar2 + -0xc) >> (0x20 - bVar4 & 0x1f)) |
               0x3ff0000000000000;
      }
    }
  }
  else {
    uVar6 = 0;
    if (uVar7 != 0xb) {
      return (ulonglong)(uVar3 << (bVar4 & 0x1f) | 0x3ff00000) << 0x20;
    }
  }
  return (ulonglong)(uVar3 | 0x3ff00000) << 0x20 | uVar6;
}




longlong FUN_1400071a0(undefined8 param_1,int *param_2,int *param_3)

{
  uint *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  longlong lVar7;
  byte bVar8;
  uint uVar9;
  uint uVar10;
  
  lVar7 = FUN_140006750(1);
  if (lVar7 != 0) {
    uVar9 = (uint)((ulonglong)param_1 >> 0x20);
    uVar10 = uVar9 & 0xfffff;
    uVar9 = uVar9 >> 0x14 & 0x7ff;
    if (uVar9 != 0) {
      uVar10 = uVar10 | 0x100000;
    }
    uVar5 = (uint)param_1;
    if (uVar5 == 0) {
      iVar6 = 1;
      iVar3 = 0;
      for (uVar5 = uVar10; (uVar5 & 1) == 0; uVar5 = uVar5 >> 1 | 0x80000000) {
        iVar3 = iVar3 + 1;
      }
      *(undefined4 *)(lVar7 + 0x14) = 1;
      iVar2 = iVar3 + 0x20;
      *(uint *)(lVar7 + 0x18) = uVar10 >> ((byte)iVar3 & 0x1f);
    }
    else {
      iVar2 = 0;
      for (uVar4 = uVar5; (uVar4 & 1) == 0; uVar4 = uVar4 >> 1 | 0x80000000) {
        iVar2 = iVar2 + 1;
      }
      bVar8 = (byte)iVar2;
      uVar5 = uVar5 >> (bVar8 & 0x1f);
      if (iVar2 != 0) {
        uVar5 = uVar5 | uVar10 << (0x20 - bVar8 & 0x1f);
        uVar10 = uVar10 >> (bVar8 & 0x1f);
      }
      *(uint *)(lVar7 + 0x18) = uVar5;
      iVar6 = 2 - (uint)(uVar10 == 0);
      *(uint *)(lVar7 + 0x1c) = uVar10;
      *(int *)(lVar7 + 0x14) = iVar6;
    }
    if (uVar9 != 0) {
      *param_2 = (uVar9 - 0x433) + iVar2;
      *param_3 = 0x35 - iVar2;
      return lVar7;
    }
    puVar1 = (uint *)(lVar7 + 0x14 + (longlong)iVar6 * 4);
    uVar10 = 0x1f;
    if (*puVar1 != 0) {
      for (; *puVar1 >> uVar10 == 0; uVar10 = uVar10 - 1) {
      }
    }
    *param_2 = iVar2 + -0x432;
    *param_3 = iVar6 * 0x20 - (uVar10 ^ 0x1f);
  }
  return lVar7;
}




void FUN_1400072c0(char *param_1,char *param_2)

{
  char cVar1;
  
  cVar1 = *param_2;
  *param_1 = cVar1;
  while (cVar1 != '\0') {
    param_2 = param_2 + 1;
    cVar1 = *param_2;
    param_1 = param_1 + 1;
    *param_1 = cVar1;
  }
  return;
}




ulonglong FUN_1400072f0(char *param_1,ulonglong param_2)

{
  char *pcVar1;
  ulonglong uVar2;
  
  uVar2 = 0;
  pcVar1 = param_1;
  if (param_2 != 0) {
    do {
      if (*pcVar1 == '\0') {
        return uVar2;
      }
      pcVar1 = pcVar1 + 1;
      uVar2 = (longlong)pcVar1 - (longlong)param_1;
    } while (uVar2 < param_2);
  }
  return uVar2;
}




longlong FUN_140007320(longlong param_1,longlong param_2)

{
  longlong lVar1;
  
  lVar1 = 0;
  if (param_2 != 0) {
    do {
      if (*(short *)(param_1 + lVar1 * 2) == 0) {
        return param_2;
      }
      lVar1 = lVar1 + 1;
    } while (param_2 != lVar1);
  }
  return param_2;
}




undefined * FUN_140007350(void)

{
  return *(undefined **)PTR___imp__fmode_140009870;
}




undefined * FUN_140007360(void)

{
  return *(undefined **)PTR___imp__commode_140009860;
}




void FUN_140007370(FILE *param_1)

{
  FILE *pFVar1;
  
  pFVar1 = FUN_140007470(0);
  if (pFVar1 <= param_1) {
    pFVar1 = FUN_140007470(0x13);
    if (param_1 <= pFVar1) {
      pFVar1 = FUN_140007470(0);
      _lock((int)((longlong)param_1 - (longlong)pFVar1 >> 4) * -0x55555555 + 0x10);
      param_1->_flag = param_1->_flag | 0x8000;
      return;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x0001400073a3. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  EnterCriticalSection((LPCRITICAL_SECTION)(param_1 + 1));
  return;
}




void FUN_1400073e0(FILE *param_1)

{
  FILE *pFVar1;
  
  pFVar1 = FUN_140007470(0);
  if (pFVar1 <= param_1) {
    pFVar1 = FUN_140007470(0x13);
    if (param_1 <= pFVar1) {
      param_1->_flag = param_1->_flag & 0xffff7fff;
      pFVar1 = FUN_140007470(0);
      _unlock((int)((longlong)param_1 - (longlong)pFVar1 >> 4) * -0x55555555 + 0x10);
      return;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x000140007413. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  LeaveCriticalSection((LPCRITICAL_SECTION)(param_1 + 1));
  return;
}




undefined8 FUN_140007450(void)

{
  return DAT_14000cb60;
}




undefined8 FUN_140007460(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = DAT_14000cb60;
  LOCK();
  DAT_14000cb60 = param_1;
  UNLOCK();
  return uVar1;
}




FILE * FUN_140007470(uint param_1)

{
  FILE *pFVar1;
  
  pFVar1 = __iob_func();
  return pFVar1 + param_1;
}




undefined8
FUN_1400074a0(LPWSTR param_1,byte *param_2,longlong param_3,byte *param_4,UINT param_5,uint param_6)

{
  byte TestChar;
  uint uVar1;
  char cVar2;
  BOOL BVar3;
  int iVar4;
  int *piVar5;
  undefined4 local_1c;
  
  if (param_2 == (byte *)0x0) {
    return 0;
  }
  if (param_3 == 0) {
    return 0xfffffffe;
  }
  local_1c = *(undefined4 *)param_4;
  TestChar = *param_2;
  param_4[0] = 0;
  param_4[1] = 0;
  param_4[2] = 0;
  param_4[3] = 0;
  if (TestChar == 0) {
    *param_1 = L'\0';
    return 0;
  }
  if (param_6 < 2) {
LAB_140007550:
    if (param_5 == 0) {
      *param_1 = (ushort)*param_2;
      return 1;
    }
    iVar4 = MultiByteToWideChar(param_5,8,(LPCSTR)param_2,1,param_1,1);
    if (iVar4 != 0) {
      return 1;
    }
  }
  else {
    cVar2 = (char)local_1c;
    if (cVar2 == '\0') {
      BVar3 = IsDBCSLeadByteEx(param_5,TestChar);
      if (BVar3 == 0) goto LAB_140007550;
      if (param_3 == 1) {
        *param_4 = *param_2;
        return 0xfffffffe;
      }
    }
    else {
      uVar1 = (uint)local_1c >> 0x10;
      local_1c._2_2_ = (undefined2)uVar1;
      local_1c._0_2_ = CONCAT11(TestChar,cVar2);
      param_2 = (byte *)&local_1c;
    }
    iVar4 = MultiByteToWideChar(param_5,8,(LPCSTR)param_2,2,param_1,1);
    if (iVar4 != 0) {
      return 2;
    }
  }
  piVar5 = _errno();
  *piVar5 = 0x2a;
  return 0xffffffff;
}




longlong FUN_1400075f0(LPWSTR param_1,byte *param_2,longlong param_3,byte *param_4)

{
  uint uVar1;
  UINT UVar2;
  undefined8 uVar3;
  byte *pbVar4;
  WCHAR local_3a [5];
  
  local_3a[0] = L'\0';
  if (param_1 == (LPWSTR)0x0) {
    param_1 = local_3a;
  }
  uVar1 = ___mb_cur_max_func();
  UVar2 = ___lc_codepage_func();
  pbVar4 = &DAT_14000cb78;
  if (param_4 != (byte *)0x0) {
    pbVar4 = param_4;
  }
  uVar3 = FUN_1400074a0(param_1,param_2,param_3,pbVar4,UVar2,uVar1);
  return (longlong)(int)uVar3;
}




ulonglong FUN_140007660(LPWSTR param_1,longlong *param_2,ulonglong param_3,byte *param_4)

{
  UINT UVar1;
  uint uVar2;
  int iVar3;
  undefined8 uVar4;
  byte *pbVar5;
  ulonglong uVar6;
  WCHAR local_4a [5];
  
  if (param_4 == (byte *)0x0) {
    param_4 = &DAT_14000cb74;
  }
  UVar1 = ___lc_codepage_func();
  uVar2 = ___mb_cur_max_func();
  if ((param_2 == (longlong *)0x0) || (pbVar5 = (byte *)*param_2, pbVar5 == (byte *)0x0)) {
    uVar6 = 0;
  }
  else if (param_1 == (LPWSTR)0x0) {
    uVar6 = 0;
    local_4a[0] = L'\0';
    while( true ) {
      uVar4 = FUN_1400074a0(local_4a,pbVar5 + uVar6,(ulonglong)uVar2,param_4,UVar1,uVar2);
      if ((int)uVar4 < 1) break;
      pbVar5 = (byte *)*param_2;
      uVar6 = uVar6 + (longlong)(int)uVar4;
    }
  }
  else {
    uVar6 = 0;
    if (param_3 != 0) {
      do {
        uVar4 = FUN_1400074a0(param_1,pbVar5,param_3 - uVar6,param_4,UVar1,uVar2);
        iVar3 = (int)uVar4;
        if (iVar3 < 1) {
          if (param_3 <= uVar6) {
            return uVar6;
          }
          if (iVar3 == 0) {
            *param_2 = 0;
            return uVar6;
          }
          return uVar6;
        }
        param_1 = param_1 + 1;
        uVar6 = uVar6 + (longlong)iVar3;
        pbVar5 = (byte *)(*param_2 + (longlong)iVar3);
        *param_2 = (longlong)pbVar5;
      } while (uVar6 < param_3);
    }
  }
  return uVar6;
}




longlong FUN_140007780(byte *param_1,longlong param_2,byte *param_3)

{
  uint uVar1;
  UINT UVar2;
  undefined8 uVar3;
  WCHAR local_2a;
  
  local_2a = L'\0';
  uVar1 = ___mb_cur_max_func();
  UVar2 = ___lc_codepage_func();
  if (param_3 == (byte *)0x0) {
    param_3 = &DAT_14000cb70;
  }
  uVar3 = FUN_1400074a0(&local_2a,param_1,param_2,param_3,UVar2,uVar1);
  return (longlong)(int)uVar3;
}




undefined8 FUN_140007950(void)

{
  FUN_1400015a0();
  FUN_140001480(L"%ls %ls %ls\n",2.65251304285064e-314,L"203.0.113.78",
                L"HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce\\WideSvc");
  return 0;
}



/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */
/* section .data @ 0x140008000 (4096 bytes) */
static const unsigned char data_140008010[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00};
static const unsigned char data_140008030[] = {0xff, 0xff, 0xff, 0xff, 0x00};
static const unsigned char data_140008044[] = {0xc3, 0xbf, 0xff, 0xff, 0xc0, 0x3f, 0x00};
/* bytes 140008000:c079 140008003:4001 140008020:02 140008040:40 14000804c:01 140008054:0e 140008060:a0c1 140008063:4001 140008070:5073 140008073:4001 140008080:6073 140008083:4001 */
/* bytes 140008090:e073 140008093:4001 140008098:7073 14000809b:4001 1400080a0:5074 1400080a3:4001 1400080a8:6074 1400080ab:4001 1400080b0:7074 1400080b3:4001 */
/* section .rdata @ 0x140009000 (4096 bytes) */
static const wchar_t data_140009000[] = L"%ls %ls %ls";
static const wchar_t data_140009020[] = L"HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce\\WideSvc";
static const wchar_t data_14000909e[] = L"203.0.113.78";
static const wchar_t data_1400090b8[] = L"wide-c2.test";
static const char data_140009140[] = "Argument domain error (DOMAIN)";
static const char data_14000915f[] = "Argument singularity (SIGN)";
static const char data_140009180[] = "Overflow range error (OVERFLOW)";
static const char data_1400091a0[] = "Partial loss of significance (PLOSS)";
static const char data_1400091c8[] = "Total loss of significance (TLOSS)";
static const char data_1400091f0[] = "The result is too small to be represented (UNDERFLOW)";
static const char data_140009226[] = "Unknown error";
static const char data_140009238[] = "_matherr(): %s in %s(%g, %g)  (retval=%g)\x0a";
static const unsigned char data_140009264[] = {0x28, 0x85, 0xff, 0xff, 0xdc, 0x84, 0xff, 0xff, 0x74, 0x84, 0xff, 0xff, 0xfc, 0x84, 0xff, 0xff, 0x0c, 0x85, 0xff, 0xff, 0x1c, 0x85, 0xff, 0xff, 0xec, 0x84, 0xff, 0xff, 0x4d, 0x69, 0x6e, 0x67, 0x77, 0x2d, 0x77, 0x36, 0x34, 0x20, 0x72, 0x75, 0x6e, 0x74, 0x69, 0x6d, 0x65, 0x20, 0x66, 0x61, 0x69, 0x6c, 0x75, 0x72, 0x65, 0x3a, 0x0a, 0x00};
static const char data_1400092a0[] = "Address %p has no image-section";
static const char data_1400092c0[] = "  VirtualQuery failed for %d bytes at address %p";
static const char data_1400092f8[] = "  VirtualProtect failed with code 0x%x";
static const char data_140009320[] = "  Unknown pseudo relocation protocol version %d.\x0a";
static const char data_140009358[] = "  Unknown pseudo relocation bit size %d.\x0a";
static const char data_140009388[] = "%d bit pseudo relocation at %p out of range, targeting %p, yielding the value %p.\x0a";
static const unsigned char data_1400093e0[] = {0xb8, 0x89, 0xff, 0xff, 0xb8, 0x89, 0xff, 0xff, 0xb8, 0x89, 0xff, 0xff, 0xb8, 0x89, 0xff, 0xff, 0xb8, 0x89, 0xff, 0xff, 0x30, 0x8a, 0xff, 0xff, 0xb8, 0x89, 0xff, 0xff, 0x70, 0x8a, 0xff, 0xff, 0x30, 0x8a, 0xff, 0xff, 0x0b, 0x8a, 0xff, 0xff, 0x00};
static const wchar_t data_140009410[] = L"%*.*S";
static const wchar_t data_14000941c[] = L"%-*.*S";
static const wchar_t data_14000942a[] = L"%.*S";
static const char data_140009434[] = "(null)";
static const wchar_t data_14000943c[] = L"%*.*s";
static const wchar_t data_140009448[] = L"%-*.*s";
static const wchar_t data_140009456[] = L"%.*s";
static const wchar_t data_140009460[] = L"(null)";
static const unsigned char data_14000947c[] = {0x7a, 0xb2, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x94, 0xb2, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xfe, 0xaf, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x1d, 0xb0, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x8a, 0xb0, 0xff, 0xff, 0xb2, 0xb0, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xcf, 0xb0, 0xff, 0xff, 0xec, 0xb0, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x09, 0xb1, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x33, 0xb1, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xc3, 0xb1, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x54, 0xb2, 0xff, 0xff, 0xf7, 0xb1, 0xff, 0xff, 0x2e, 0xb2, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x46, 0xb3, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x94, 0xb3, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x4c, 0xb5, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xab, 0xb3, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xb9, 0xb3, 0xff, 0xff, 0x52, 0xaf, 0xff, 0xff, 0x3b, 0xb4, 0xff, 0xff, 0x1f, 0xb4, 0xff, 0xff, 0x2d, 0xb4, 0xff, 0xff, 0xb1, 0xb2, 0xff, 0xff, 0x52, 0xaf, 0xff, 0xff, 0x2d, 0xaf, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xd4, 0xb2, 0xff, 0xff, 0xf7, 0xb2, 0xff, 0xff, 0x10, 0xb3, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0xaa, 0xaf, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xf5, 0xb3, 0xff, 0xff, 0x2d, 0xaf, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0xd4, 0xae, 0xff, 0xff, 0x84, 0xae, 0xff, 0xff, 0x2d, 0xaf, 0xff, 0xff, 0x00};
static const char data_1400095f0[] = "Infinity";
static const unsigned char data_140009606[] = {0xf8, 0x3f, 0x61, 0x43, 0x6f, 0x63, 0xa7, 0x87, 0xd2, 0x3f, 0xb3, 0xc8, 0x60, 0x8b, 0x28, 0x8a, 0xc6, 0x3f, 0xfb, 0x79, 0x9f, 0x50, 0x13, 0x44, 0xd3, 0x3f, 0x04, 0xfa, 0x7d, 0x9d, 0x16, 0x2d, 0x94, 0x3c, 0x32, 0x5a, 0x47, 0x55, 0x13, 0x44, 0xd3, 0x3f, 0x00};
static const unsigned char data_1400096d4[] = {0x80, 0x84, 0x2e, 0x41, 0x00};
static const unsigned char data_1400096dc[] = {0xd0, 0x12, 0x63, 0x41, 0x00};
static const unsigned char data_1400096e4[] = {0x84, 0xd7, 0x97, 0x41, 0x00};
static const unsigned char data_1400096ec[] = {0x65, 0xcd, 0xcd, 0x41, 0x00};
static const unsigned char data_1400096f3[] = {0x20, 0x5f, 0xa0, 0x02, 0x42, 0x00};
static const unsigned char data_1400096fb[] = {0xe8, 0x76, 0x48, 0x37, 0x42, 0x00};
static const unsigned char data_140009703[] = {0xa2, 0x94, 0x1a, 0x6d, 0x42, 0x00};
static const unsigned char data_14000970a[] = {0x40, 0xe5, 0x9c, 0x30, 0xa2, 0x42, 0x00};
static const unsigned char data_140009712[] = {0x90, 0x1e, 0xc4, 0xbc, 0xd6, 0x42, 0x00};
static const unsigned char data_14000971a[] = {0x34, 0x26, 0xf5, 0x6b, 0x0c, 0x43, 0x00};
static const unsigned char data_140009721[] = {0x80, 0xe0, 0x37, 0x79, 0xc3, 0x41, 0x43, 0x00};
static const unsigned char data_140009729[] = {0xa0, 0xd8, 0x85, 0x57, 0x34, 0x76, 0x43, 0x00};
static const unsigned char data_140009731[] = {0xc8, 0x4e, 0x67, 0x6d, 0xc1, 0xab, 0x43, 0x00};
static const unsigned char data_140009739[] = {0x3d, 0x91, 0x60, 0xe4, 0x58, 0xe1, 0x43, 0x40, 0x8c, 0xb5, 0x78, 0x1d, 0xaf, 0x15, 0x44, 0x50, 0xef, 0xe2, 0xd6, 0xe4, 0x1a, 0x4b, 0x44, 0x92, 0xd5, 0x4d, 0x06, 0xcf, 0xf0, 0x80, 0x44, 0x00};
static const unsigned char data_140009760[] = {0xbc, 0x89, 0xd8, 0x97, 0xb2, 0xd2, 0x9c, 0x3c, 0x33, 0xa7, 0xa8, 0xd5, 0x23, 0xf6, 0x49, 0x39, 0x3d, 0xa7, 0xf4, 0x44, 0xfd, 0x0f, 0xa5, 0x32, 0x9d, 0x97, 0x8c, 0xcf, 0x08, 0xba, 0x5b, 0x25, 0x43, 0x6f, 0xac, 0x64, 0x28, 0x06, 0xc8, 0x0a, 0x00};
static const unsigned char data_1400097a1[] = {0x80, 0xe0, 0x37, 0x79, 0xc3, 0x41, 0x43, 0x17, 0x6e, 0x05, 0xb5, 0xb5, 0xb8, 0x93, 0x46, 0xf5, 0xf9, 0x3f, 0xe9, 0x03, 0x4f, 0x38, 0x4d, 0x32, 0x1d, 0x30, 0xf9, 0x48, 0x77, 0x82, 0x5a, 0x3c, 0xbf, 0x73, 0x7f, 0xdd, 0x4f, 0x15, 0x75, 0x01, 0x00};
static const char data_1400099a0[] = "GCC: (GNU) 13-win32";
static const char data_1400099c0[] = "GCC: (GNU) 13-win32";
static const char data_1400099e0[] = "GCC: (GNU) 13-win32";
static const char data_140009a00[] = "GCC: (GNU) 13-win32";
static const char data_140009a20[] = "GCC: (GNU) 13-win32";
static const char data_140009a40[] = "GCC: (GNU) 13-win32";
static const char data_140009a60[] = "GCC: (GNU) 13-win32";
static const char data_140009a80[] = "GCC: (GNU) 13-win32";
static const char data_140009aa0[] = "GCC: (GNU) 13-win32";
static const char data_140009ac0[] = "GCC: (GNU) 13-win32";
static const char data_140009ae0[] = "GCC: (GNU) 13-win32";
static const char data_140009b00[] = "GCC: (GNU) 13-win32";
static const char data_140009b20[] = "GCC: (GNU) 13-win32";
static const char data_140009b40[] = "GCC: (GNU) 13-win32";
static const char data_140009b60[] = "GCC: (GNU) 13-win32";
static const char data_140009b80[] = "GCC: (GNU) 13-win32";
static const char data_140009ba0[] = "GCC: (GNU) 13-win32";
static const char data_140009bc0[] = "GCC: (GNU) 13-win32";
static const char data_140009be0[] = "GCC: (GNU) 13-win32";
static const char data_140009c00[] = "GCC: (GNU) 13-win32";
static const char data_140009c20[] = "GCC: (GNU) 13-win32";
static const char data_140009c40[] = "GCC: (GNU) 13-win32";
static const char data_140009c60[] = "GCC: (GNU) 13-win32";
static const char data_140009c80[] = "GCC: (GNU) 13-win32";
static const char data_140009ca0[] = "GCC: (GNU) 13-win32";
static const char data_140009cc0[] = "GCC: (GNU) 13-win32";
static const char data_140009ce0[] = "GCC: (GNU) 13-win32";
static const char data_140009d00[] = "GCC: (GNU) 13-win32";
static const char data_140009d20[] = "GCC: (GNU) 13-win32";
static const char data_140009d40[] = "GCC: (GNU) 13-win32";
static const char data_140009d60[] = "GCC: (GNU) 13-win32";
static const char data_140009d80[] = "GCC: (GNU) 13-win32";
static const char data_140009da0[] = "GCC: (GNU) 13-win32";
static const char data_140009dc0[] = "GCC: (GNU) 13-win32";
static const char data_140009de0[] = "GCC: (GNU) 13-win32";
static const char data_140009e00[] = "GCC: (GNU) 13-win32";
static const char data_140009e20[] = "GCC: (GNU) 13-win32";
static const char data_140009e40[] = "GCC: (GNU) 13-win32";
static const char data_140009e60[] = "GCC: (GNU) 13-win32";
/* bytes 140009016:0a 1400090e1:16 1400090e3:4001 140009101:f0 140009103:4001 140009108:08f0 14000910b:4001 140009110:7cc0 140009113:4001 140009118:38e0 14000911b:4001 14000946e:25 */
/* bytes 140009472:4e614e 140009476:496e66 1400095f9:4e614e 1400095fd:30 140009636:f03f 14000963e:2440 140009646:0840 14000964e:1c40 140009656:1440 140009667:80 140009676:e03f 140009680:05 */
/* bytes 140009684:19 140009688:7d 1400096a6:f03f 1400096ae:2440 1400096b6:5940 1400096bd:408f40 1400096c5:88c340 1400096cd:6af840 1400097cc:02 1400097d4:01 1400097e0:2080 1400097e3:4001 */
/* bytes 1400097f0:3080 1400097f3:4001 140009800:a079 140009803:4001 140009810:809e 140009813:4001 140009820:809e 140009823:4001 140009830:e090 140009833:4001 140009843:4001 140009850:50d2 */
/* bytes 140009853:4001 140009860:80d2 140009863:4001 140009870:98d2 140009873:4001 140009880:90c0 140009883:4001 140009890:78c0 140009893:4001 1400098a0:74c0 1400098a3:4001 1400098b0:70c0 */
/* bytes 1400098b3:4001 1400098c0:d0c0 1400098c3:4001 1400098d0:40c0 1400098d3:4001 1400098e0:48c0 1400098e3:4001 1400098f0:a096 1400098f3:4001 140009901:e0 140009903:4001 140009910:10e0 */
/* bytes 140009913:4001 140009920:18e0 140009923:4001 140009930:28e0 140009933:4001 140009940:80c0 140009943:4001 140009950:50c0 140009953:4001 140009960:c0c0 140009963:4001 140009970:401d */
/* bytes 140009973:4001 140009980:a016 140009983:4001 140009990:60c0 140009993:4001 */
