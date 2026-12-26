# VintageExtender

Call newer Win32 APIs on older Windows NT, with fallbacks. Target: NT 3.1 through XP x64.

| Function | Fallback when the API is missing |
|---|---|
| `ve_IsWow64Process` | reports FALSE |
| `ve_GetNativeSystemInfo` | `GetSystemInfo` |
| `ve_GetTickCount64` | counts 32-bit wraps; not thread-safe; call at least every 49 days |
| `ve_IsDebuggerPresent` | FALSE ("unknown") |
| `ve_GetFileSizeEx` | `GetFileSize` |

`make test` runs host tests with stand-ins. `make lib` needs MinGW-w64.

## Status
Host-tested only. Never built with a Windows toolchain or run on Windows.
NT 3.1 also needs subsystem 3.10 and a C runtime that imports nothing newer; not verified.

## Contributing
Do not use leaked Microsoft source or anything derived from it.
Add a test with each new function.
