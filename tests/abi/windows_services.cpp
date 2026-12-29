// Keep these x64 declarations independent of the bootstrap header so
// changing both sides of an incompatible redeclaration cannot hide it.
#if defined(LIBRARY_FIRST)
#include <atomic>
#include <chrono>
#include <filesystem>
#include <thread>
#endif

typedef union _LARGE_INTEGER {
  struct {
    unsigned long LowPart;
    long HighPart;
  };
  long long QuadPart;
} LARGE_INTEGER;
typedef struct _FILETIME {
  unsigned long dwLowDateTime, dwHighDateTime;
} FILETIME;
struct _TIME_DYNAMIC_ZONE_INFORMATION;
extern "C" {
int __stdcall QueryPerformanceFrequency(LARGE_INTEGER *);
int __stdcall QueryPerformanceCounter(LARGE_INTEGER *);
void __stdcall GetSystemTimePreciseAsFileTime(FILETIME *);
unsigned long __stdcall
GetDynamicTimeZoneInformation(_TIME_DYNAMIC_ZONE_INFORMATION *);
unsigned long __stdcall GetFullPathNameW(const wchar_t *, unsigned long,
                                         wchar_t *, wchar_t **);
int __stdcall WaitOnAddress(volatile void *, void *, decltype(sizeof(0)),
                            unsigned long);
void __stdcall WakeByAddressAll(void *);
}

#if !defined(LIBRARY_FIRST)
#include <atomic>
#include <chrono>
#include <filesystem>
#include <thread>
#endif

int main() {
  using namespace std::chrono;
  LARGE_INTEGER freq{}, before{}, after{};
  FILETIME now{};
  if (!QueryPerformanceFrequency(&freq) || freq.QuadPart <= 0 ||
      !QueryPerformanceCounter(&before))
    return 1;
  auto tick = steady_clock::now();
  GetSystemTimePreciseAsFileTime(&now);
  if (!now.dwHighDateTime ||
      system_clock::now().time_since_epoch().count() <= 0)
    return 2;
  volatile unsigned word = 9;
  unsigned compare = 11;
  if (!WaitOnAddress(&word, &compare, sizeof(word), 1000))
    return 3;
  std::atomic<unsigned> value(42);
  value.wait(11);
  value.notify_all();
  wchar_t path[4096]{};
  auto n = GetFullPathNameW(L".", 4096, path, nullptr);
  if (!n || n >= 4096 || path[n])
    return 4;
  if (!QueryPerformanceCounter(&after) || after.QuadPart < before.QuadPart ||
      steady_clock::now() < tick)
    return 5;
  return int(value.load());
}
