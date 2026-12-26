#include <assert.h>
#include <stdio.h>
#include "retroext.h"
DWORD fake_tick, fake_low, fake_high, fake_error;
int main(void) {
    BOOL w = TRUE; SYSTEM_INFO s; LARGE_INTEGER n;
    assert(re_IsWow64Process(0, &w) && !w);
    re_GetNativeSystemInfo(&s); assert(s.dwNumberOfProcessors == 2);
    fake_tick = 0xFFFFFFF0u; assert(re_GetTickCount64() == 0xFFFFFFF0u);
    fake_tick = 5; assert(re_GetTickCount64() == 0x100000005ull);
    assert(!re_IsDebuggerPresent());
    fake_high = 1; fake_low = 2; assert(re_GetFileSizeEx(0, &n) && n.QuadPart == 0x100000002ll);
    fake_low = 0xFFFFFFFFu; fake_error = 5; assert(!re_GetFileSizeEx(0, &n));
    puts("fallback tests passed");
    return 0;
}
