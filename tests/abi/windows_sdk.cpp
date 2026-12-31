#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#ifdef SDK_FIRST
#include <corecrt.h>
#include <mbstring.h>
#include <windows.h>
#include <winsock2.h>
#endif
#ifdef __CFCPP__
#include <sys/time.h>
#endif
#include <atomic>
#include <charconv>
#include <chrono>
#include <compare>
#include <cstdio>
#include <cwchar>
#include <cwctype>
#include <intrin.h>
#include <random>
#include <thread>
#include <wchar.h>
#include <wctype.h>
#ifndef SDK_FIRST
#include <corecrt.h>
#include <mbstring.h>
#include <windows.h>
#include <winsock2.h>
#endif
int main() {
  static_assert(sizeof(TIMEVAL) == 8 && sizeof(timeval::tv_sec) == 4);
#ifdef __CFCPP__
  TIMEVAL stamp{};
  if (gettimeofday(&stamp, nullptr)
          ? errno != EOVERFLOW
          : stamp.tv_usec < 0 || stamp.tv_usec >= 1000000)
    return 9;
#endif
  static_assert(std::is_same_v<std::FILE, ::_iobuf>);
  static_assert(std::is_same_v<std::FILE, ::FILE>);
  static_assert(std::is_same_v<std::mbstate_t, ::mbstate_t>);
  static_assert(std::is_same_v<std::wctype_t, ::wctype_t>);
  static_assert(std::is_same_v<std::wctrans_t, ::wctrans_t>);
  if (!std::iswctype(L'4', ::wctype("digit")) ||
      ::towctrans(L'A', std::wctrans("tolower")) != L'a')
    return 10;
  static_assert(sizeof(std::mbstate_t) == 8 && alignof(std::mbstate_t) == 4);
  std::mbstate_t state{};
  if (!std::mbsinit(&state))
    return 8;
  using namespace std::chrono;
  int leaf[4], counted[4];
  __cpuid(leaf, 0);
  __cpuidex(counted, 0, 0);
  for (int i = 0; i < 4; ++i)
    if (leaf[i] != counted[i])
      return 6;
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
  static_assert(
      std::is_same_v<std::common_comparison_category_t<std::weak_ordering,
                                                       std::strong_ordering>,
                     std::weak_ordering>);
  std::mt19937 rnd;
  if (rnd() != 3499211612u)
    return 6;
  char buffer[16]{};
  auto result = std::to_chars(buffer, buffer + 16, 4.25);
  if (result.ptr != buffer + 4 || buffer[3] != '5')
    return 7;
  return int(value.load());
}
