#ifdef LIBRARY_FIRST
#include <cstdlib>
static_assert(_OUT_TO_STDERR == 1 && _REPORT_ERRMODE == 3);
static_assert(_WRITE_ABORT_MSG == 1 && _CALL_REPORTFAULT == 2);
static_assert(sizeof(&_set_error_mode) == sizeof(&_set_abort_behavior));
#include <thread>
#endif
#include <atomic>
#include <cstddef>
#include <malloc.h>
#include <process.h>
#ifndef LIBRARY_FIRST
#include <stdlib.h>
#endif
#include <string.h>
#ifndef LIBRARY_FIRST
#include <thread>
#endif
#ifdef _MSC_VER
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
extern "C" unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" int __stdcall CloseHandle(void *);
#endif

static_assert(sizeof(_HEAPINFO) == 24 && alignof(_HEAPINFO) == 8);
static_assert(offsetof(_HEAPINFO, _size) == 8 &&
              offsetof(_HEAPINFO, _useflag) == 16);

unsigned __stdcall run(void *p) {
  auto &value = *static_cast<std::atomic<unsigned> *>(p);
  value.store(42);
  return 0;
}

int main() {
  if (!_getpid() || !_get_heap_handle() || _heapchk() != _HEAPOK)
    return 1;
  _HEAPINFO item{};
  int status = _heapwalk(&item);
  if (status != _HEAPOK && status != _HEAPEND && status != _HEAPEMPTY)
    return 2;
  if (status == _HEAPOK && item._useflag != _FREEENTRY &&
      item._useflag != _USEDENTRY)
    return 3;
  if (_set_error_mode(_REPORT_ERRMODE) < 0)
    return 4;
  unsigned old = _set_abort_behavior(0, 0);
  if (_set_abort_behavior(0, 0) != old)
    return 5;
  std::atomic<unsigned> result{0};
  unsigned id = 0;
  _beginthreadex_proc_type fn = run;
  auto handle = _beginthreadex(nullptr, 0, fn, &result, 0, &id);
  if (!handle)
    return 6;
  auto h = reinterpret_cast<void *>(handle);
  auto rc = WaitForSingleObject(h, 10000);
  if (!CloseHandle(h) || rc || !id)
    return 7;
  wchar_t copy[6]{};
  if (wcslen(wcscpy(copy, L"hello")) != 5 || std::wcslen(copy) != 5)
    return 8;
  return int(result.load());
}
