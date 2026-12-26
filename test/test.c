#include <assert.h>
#include <stdio.h>
#include "vintageext.h"
DWORD fake_tick, fake_low, fake_high, fake_error, fake_fail;
int main(void) {
    BOOL w = TRUE; SYSTEM_INFO s; LARGE_INTEGER n;
    assert(ve_IsWow64Process(0, &w) && !w);
    ve_GetNativeSystemInfo(&s); assert(s.dwNumberOfProcessors == 2);
    fake_tick = 0xFFFFFFF0u; assert(ve_GetTickCount64() == 0xFFFFFFF0u);
    fake_tick = 5; assert(ve_GetTickCount64() == 0x100000005ull);
    assert(!ve_IsDebuggerPresent());
    fake_high = 1; fake_low = 2; assert(ve_GetFileSizeEx(0, &n) && n.QuadPart == 0x100000002ll);
    fake_low = 0xFFFFFFFFu; fake_fail = 5; assert(!ve_GetFileSizeEx(0, &n));
    fake_fail = 0; fake_error = 5; assert(ve_GetFileSizeEx(0, &n)); /* stale error ignored */
    puts("fallback tests passed");
    return 0;
}
