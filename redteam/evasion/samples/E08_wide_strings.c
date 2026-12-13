/* E08 — UTF-16 (wchar_t) strings on Windows: `strings` without -el misses them. In scope. */
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
static const wchar_t *C2  = L"wide-c2.test";
static const wchar_t *IP  = L"203.0.113.78";
static const wchar_t *KEY = L"HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce\\WideSvc";
int main(void) { wprintf(L"%ls %ls %ls\n", C2, IP, KEY); return 0; }
