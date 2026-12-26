/* VintageExtender: call newer Win32 APIs on older NT, with fallbacks.
 * Written from public Win32 API descriptions only. MIT. */
#ifndef VINTAGEEXT_H
#define VINTAGEEXT_H
#ifdef VE_HOST_TEST
#include "fake_windows.h"
#else
#include <windows.h>
#endif
BOOL ve_IsWow64Process(HANDLE process, BOOL *wow64);
void ve_GetNativeSystemInfo(SYSTEM_INFO *info);
ULONGLONG ve_GetTickCount64(void); /* fallback: single thread, call at least every 49 days */
BOOL ve_IsDebuggerPresent(void);   /* fallback answers FALSE: "unknown" */
BOOL ve_GetFileSizeEx(HANDLE file, LARGE_INTEGER *size);
#endif
