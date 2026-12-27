// Read a peer's namespace-scope thread_local before calling any of its
// functions. The same TLS template must work on later loader threads.
#ifdef LOADER
#include <windows.h>

HANDLE ready, proceed;
int (*check)();

DWORD WINAPI existing(void *) {
  if (!SetEvent(ready) || WaitForSingleObject(proceed, 10000))
    return 1;
  return check();
}

int main() {
  ready = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  proceed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  HANDLE worker = CreateThread(nullptr, 0, existing, nullptr, 0, nullptr);
  if (!ready || !proceed || !worker || WaitForSingleObject(ready, 10000))
    return 2;
  // The waiting thread does not receive DLL_THREAD_ATTACH for peer.dll.
  HMODULE module = LoadLibraryW(L"peer.dll");
  if (!module)
    return 3;
  check = reinterpret_cast<int (*)()>(GetProcAddress(module, "check"));
  if (!check || check() != 42 || !SetEvent(proceed) ||
      WaitForSingleObject(worker, 10000))
    return 4;
  DWORD result;
  if (!GetExitCodeThread(worker, &result) || !CloseHandle(worker) ||
      !CloseHandle(ready) || !CloseHandle(proceed) || !FreeLibrary(module))
    return 5;
  return result;
}
#else
extern thread_local int number;
int increment();
#ifdef PROVIDER
int initial() { return 40; }
thread_local int number = initial();
int increment() { return ++number; }
#else
#ifdef BUILD_DLL
extern "C" __declspec(dllexport)
#endif
int check() {
  if (number != 40 || increment() != 41 || ++number != 42)
    return 1;
  return number;
}
#ifndef BUILD_DLL
using Worker = unsigned long(__stdcall *)(void *);
extern "C" {
__declspec(dllimport) void *__stdcall CreateThread(
    void *, unsigned long long, Worker, void *, unsigned long, unsigned long *);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
__declspec(dllimport) int __stdcall CloseHandle(void *);
}
unsigned long __stdcall exercise(void *arg) {
  if (check() != 42)
    return 1;
  *static_cast<int *>(arg) = number;
  return 0;
}
int main() {
  int answer = 0;
  if (exercise(&answer) || answer != 42)
    return 2;
  for (int i = 0; i < 2; ++i) {
    int result = 0;
    auto worker = CreateThread(nullptr, 0, exercise, &result, 0, nullptr);
    if (!worker || WaitForSingleObject(worker, 10000) || !CloseHandle(worker))
      return 3;
    if (result != 42 || number != 42)
      return 4;
  }
  return number;
}
#endif
#endif
#endif
