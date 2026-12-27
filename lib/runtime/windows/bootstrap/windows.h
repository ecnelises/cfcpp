#pragma once
// Only for building the compiler itself with the x64 Windows profiles.
#include <cstddef>
#include <ctime>

using DWORD = unsigned long;
using ULONG = unsigned long;
using HANDLE = void *;
struct FILETIME {
  DWORD dwLowDateTime, dwHighDateTime;
};
struct LARGE_INTEGER {
  long long QuadPart;
};
struct STARTUPINFOW {
  DWORD cb;
  wchar_t *lpReserved, *lpDesktop, *lpTitle;
  DWORD dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars;
  DWORD dwFillAttribute, dwFlags;
  unsigned short wShowWindow, cbReserved2;
  unsigned char *lpReserved2;
  HANDLE hStdInput, hStdOutput, hStdError;
};
struct PROCESS_INFORMATION {
  HANDLE hProcess, hThread;
  DWORD dwProcessId, dwThreadId;
};
static_assert(sizeof(STARTUPINFOW) == 104 && sizeof(PROCESS_INFORMATION) == 24);
static_assert(offsetof(STARTUPINFOW, hStdInput) == 80);

#define TRUE 1
#define CREATE_UNICODE_ENVIRONMENT 0x400
#define INFINITE 0xffffffffUL
#define WAIT_OBJECT_0 0
#define CSTR_EQUAL 2

extern "C" {
int CompareStringOrdinal(const wchar_t *, int, const wchar_t *, int, int);
DWORD GetModuleFileNameW(HANDLE, wchar_t *, DWORD);
int CreateProcessW(const wchar_t *, wchar_t *, void *, void *, int, DWORD,
                   void *, const wchar_t *, STARTUPINFOW *, PROCESS_INFORMATION *);
int CloseHandle(HANDLE);
DWORD WaitForSingleObject(HANDLE, DWORD);
int GetExitCodeProcess(HANDLE, DWORD *);
DWORD GetLastError();
wchar_t *GetEnvironmentStringsW();
int FreeEnvironmentStringsW(wchar_t *);
HANDLE GetCurrentProcess();
int GetProcessTimes(HANDLE, FILETIME *, FILETIME *, FILETIME *, FILETIME *);
int QueryPerformanceFrequency(long long *);
int _wcsnicmp(const wchar_t *, const wchar_t *, std::size_t);
}

inline int QueryPerformanceFrequency(LARGE_INTEGER *value) {
  return QueryPerformanceFrequency(&value->QuadPart);
}
using std::__cf::_get_dstbias;
using std::__cf::_get_timezone;
using std::__cf::_get_tzname;
inline int localtime_s(std::tm *out, const std::time_t *time) {
  return std::__cf::_localtime64_s(out, time);
}
