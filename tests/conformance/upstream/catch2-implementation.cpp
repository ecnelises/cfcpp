// The audit appends the same test case used for the public header.
#ifdef CFCPP_CATCH_COMPAT
#include <math.h>
#include <ctype.h>
#include <time.h>
#if defined(__CFCPP__) && __cplusplus < 202603L
// The older VM profiles expose only std::gmtime.
inline tm *gmtime_r(const time_t *time, tm *out) {
  auto utc = std::gmtime(time);
  if (!utc) return nullptr;
  *out = *utc;
  return out;
}
#endif
#endif
#include <catch_amalgamated.cpp>
