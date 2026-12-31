#pragma once
extern "C++" {
#include <ctime>
#if (defined(__linux__) || defined(__APPLE__)) &&                              \
    (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) ||                       \
     defined(_DARWIN_C_SOURCE) ||                                              \
     (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
#define CLOCK_REALTIME 0
#ifdef __APPLE__
#define CLOCK_MONOTONIC 6
#else
#define CLOCK_MONOTONIC 1
#endif
using clockid_t = int;
using std::__cf::clock_getres;
using std::__cf::clock_gettime;
#if __cplusplus < 202603L
using std::__cf::localtime_r;
inline tm *gmtime_r(const time_t *t, tm *out) {
  return std::__cf::write_utc(*t, out) ? out : nullptr;
}
#endif
#elif defined(_WIN32) && __STDC_HOSTED__ && __cplusplus < 202603L
#if defined(_CRT_DECLARE_NONSTDC_NAMES) ? _CRT_DECLARE_NONSTDC_NAMES : !__STDC__
// Older dialects expose the reentrant interface as a C header
// extension. The caller supplies storage regardless of the Annex K ABI.
inline tm *localtime_r(const time_t *t, tm *out) {
  return std::__cf::read_local(t, out);
}
inline tm *gmtime_r(const time_t *t, tm *out) {
  return std::__cf::write_utc(*t, out) ? out : nullptr;
}
#endif
#endif
}
