#pragma once
#include <windows.h>
#include <cstdio>

// Keep timestamps separate so the archived action stream stays byte-for-byte comparable.
inline void traceTime() {
    LARGE_INTEGER t, frequency;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&frequency);
    FILE* log = nullptr;
    if (!_wfopen_s(&log, L"times.txt", L"a")) {
        fprintf(log, "%.3f\n", t.QuadPart * 1000.0 / frequency.QuadPart);
        fclose(log);
    }
}

inline void traceKey(BYTE key, BYTE, DWORD flags, ULONG_PTR) {
    FILE* log = nullptr;
    traceTime();
    if (!_wfopen_s(&log, L"actions.txt", L"a")) {
        fprintf(log, "%c%u\n", flags ? '-' : '+', key);
        fclose(log);
    }
}
inline BOOL traceMove(LPCWSTR oldPath, LPCWSTR newPath) {
    BOOL ok = MoveFileW(oldPath, newPath);
    FILE* log = nullptr;
    traceTime();
    if (!_wfopen_s(&log, L"actions.txt", L"a")) {
        fprintf(log, "%s%ls\n", ok ? "" : "!", wcsrchr(newPath, L'\\') + 1);
        fclose(log);
    }
    return ok;
}
#define keybd_event traceKey
#undef MoveFile
#define MoveFile traceMove
