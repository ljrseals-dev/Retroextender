/* Host-test stand-in for an old system with none of the newer APIs. */
#include <stdint.h>
typedef int BOOL; typedef uint32_t DWORD; typedef uint64_t ULONGLONG;
typedef void *HANDLE, *HMODULE; typedef void (*FARPROC)(void);
typedef struct { DWORD dwNumberOfProcessors; } SYSTEM_INFO;
typedef struct { long long QuadPart; } LARGE_INTEGER;
#define WINAPI
#define TRUE 1
#define FALSE 0
extern DWORD fake_tick, fake_low, fake_high, fake_error;
static inline HMODULE GetModuleHandleA(const char *n) { (void)n; return (HMODULE)1; }
static inline FARPROC GetProcAddress(HMODULE m, const char *n) { (void)m; (void)n; return 0; }
static inline DWORD GetTickCount(void) { return fake_tick; }
static inline void GetSystemInfo(SYSTEM_INFO *i) { i->dwNumberOfProcessors = 2; }
extern DWORD fake_fail;
static inline DWORD GetFileSize(HANDLE f, DWORD *h) { (void)f; *h = fake_high; if (fake_fail) fake_error = fake_fail; return fake_low; }
static inline void SetLastError(DWORD e) { fake_error = e; }
static inline DWORD GetLastError(void) { return fake_error; }
