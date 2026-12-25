#pragma once
#include <ctime>
using std::asctime;
using std::clock;
using std::clock_t;
using std::ctime;
using std::difftime;
using std::gmtime;
using std::localtime;
using std::mktime;
using std::size_t;
using std::strftime;
using std::time;
using std::time_t;
using std::timespec;
using std::timespec_get;
using std::tm;
#if defined(__linux__) && (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) || \
                           (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
using clockid_t = int;
using std::__cf::clock_getres;
using std::__cf::clock_gettime;
#if __cplusplus < 202603L
using std::__cf::localtime_r;
inline tm *gmtime_r(const time_t *t, tm *out) {
  return std::__cf::write_utc(*t, out) ? out : nullptr;
}
#endif
#endif
#if __cplusplus >= 202603L
using std::gmtime_r;
using std::localtime_r;
using std::timegm;
using std::timespec_getres;
#endif
