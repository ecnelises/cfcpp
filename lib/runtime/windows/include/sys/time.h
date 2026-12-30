#pragma once
// WinSock's timeval uses 32-bit long fields on both Windows x64 ABIs.
// The SDK's definition is unconditional, so when the SDK is on the
// search path use its own header even if sys/time.h is included first.
extern "C++" {
#include <errno.h>
#include <limits.h>
#include <time.h>
#if defined(_MSC_EXTENSIONS) && !defined(_WINSOCKAPI_) &&                      \
    !defined(_WINSOCK2API_) && __has_include(<winsock2.h>)
#include <winsock2.h>
#endif

#if !defined(_TIMEVAL_DEFINED) && !defined(_WINSOCKAPI_) &&                    \
    !defined(_WINSOCK2API_)
#define _TIMEVAL_DEFINED
struct timeval {
  long tv_sec;
  long tv_usec;
};
#endif
}

extern "C" inline int gettimeofday(struct timeval *out, void *zone) {
  if (!out || zone) {
    errno = EINVAL;
    return -1;
  }
  timespec now;
  if (timespec_get(&now, TIME_UTC) != TIME_UTC) {
    errno = EIO;
    return -1;
  }
  if (now.tv_sec < LONG_MIN || now.tv_sec > LONG_MAX) {
    errno = EOVERFLOW;
    return -1;
  }
  out->tv_sec = static_cast<long>(now.tv_sec);
  out->tv_usec = now.tv_nsec / 1000;
  return 0;
}
