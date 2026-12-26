#include "vintageext.h"
static FARPROC k32(const char *name) {
    HMODULE m = GetModuleHandleA("kernel32.dll");
    return m ? GetProcAddress(m, name) : 0;
}
BOOL ve_IsWow64Process(HANDLE process, BOOL *wow64) {
    BOOL (WINAPI *f)(HANDLE, BOOL *) = (BOOL (WINAPI *)(HANDLE, BOOL *))k32("IsWow64Process");
    if (!wow64) return FALSE;
    if (f) return f(process, wow64);
    *wow64 = FALSE;
    return TRUE;
}
void ve_GetNativeSystemInfo(SYSTEM_INFO *info) {
    void (WINAPI *f)(SYSTEM_INFO *) = (void (WINAPI *)(SYSTEM_INFO *))k32("GetNativeSystemInfo");
    if (f) f(info); else GetSystemInfo(info);
}
ULONGLONG ve_GetTickCount64(void) {
    ULONGLONG (WINAPI *f)(void) = (ULONGLONG (WINAPI *)(void))k32("GetTickCount64");
    static DWORD last;
    static ULONGLONG high;
    DWORD now;
    if (f) return f();
    now = GetTickCount();
    if (now < last) high += (ULONGLONG)1 << 32;
    last = now;
    return high + now;
}
BOOL ve_IsDebuggerPresent(void) {
    BOOL (WINAPI *f)(void) = (BOOL (WINAPI *)(void))k32("IsDebuggerPresent");
    return f ? f() : FALSE;
}
BOOL ve_GetFileSizeEx(HANDLE file, LARGE_INTEGER *size) {
    BOOL (WINAPI *f)(HANDLE, LARGE_INTEGER *) = (BOOL (WINAPI *)(HANDLE, LARGE_INTEGER *))k32("GetFileSizeEx");
    DWORD low, high = 0;
    if (!size) return FALSE;
    if (f) return f(file, size);
    SetLastError(0);
    low = GetFileSize(file, &high);
    if (low == 0xFFFFFFFFu && GetLastError() != 0) return FALSE;
    size->QuadPart = (long long)(((ULONGLONG)high << 32) | low);
    return TRUE;
}
