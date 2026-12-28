#pragma once
#include <windows.h>
#include <cstdio>

// Injected only into the two disposable test builds.
inline void traceKey(BYTE key, BYTE, DWORD flags, ULONG_PTR) {
    FILE* log = nullptr;
    if (!_wfopen_s(&log, L"actions.txt", L"a")) {
        fprintf(log, "%c%u\n", flags ? '-' : '+', key);
        fclose(log);
    }
}
inline BOOL traceMove(LPCWSTR oldPath, LPCWSTR newPath) {
    BOOL ok = MoveFileW(oldPath, newPath);
    FILE* log = nullptr;
    if (!_wfopen_s(&log, L"actions.txt", L"a")) {
        fprintf(log, "%s%ls\n", ok ? "" : "!", wcsrchr(newPath, L'\\') + 1);
        fclose(log);
    }
    return ok;
}
#define keybd_event traceKey
#undef MoveFile
#define MoveFile traceMove
