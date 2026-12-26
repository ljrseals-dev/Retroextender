/* RetroExtender: call newer Win32 APIs on older NT, with fallbacks.
 * Written from public Win32 API descriptions only. MIT. */
#ifndef RETROEXT_H
#define RETROEXT_H
#ifdef RE_HOST_TEST
#include "fake_windows.h"
#else
#include <windows.h>
#endif
BOOL re_IsWow64Process(HANDLE process, BOOL *wow64);
void re_GetNativeSystemInfo(SYSTEM_INFO *info);
ULONGLONG re_GetTickCount64(void); /* fallback: single thread, call at least every 49 days */
BOOL re_IsDebuggerPresent(void);   /* fallback answers FALSE: "unknown" */
BOOL re_GetFileSizeEx(HANDLE file, LARGE_INTEGER *size);
#endif
