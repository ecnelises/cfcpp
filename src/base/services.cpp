#include "base/services.hpp"
#include <cerrno>

namespace cf {
const GuestServices &GuestServices::fixed() {
  static const GuestServices services;
  return services;
}

bool GuestServices::local_time(int64_t seconds, Calendar &out) const {
  std::time_t value = seconds;
  if (!gmtime_r(&value, &out.fields))
    return false;
  out.zone = "UTC";
  out.offset = 0;
  return true;
}

std::optional<int64_t> GuestServices::make_time(Calendar &inout) const {
  // Convert and normalize directly in UTC. Never change the process TZ.
  int saved = errno;
  errno = 0;
  auto value = timegm(&inout.fields);
  bool overflow = value == -1 && errno == EOVERFLOW;
  errno = saved;
  if (overflow)
    return std::nullopt;
  inout.zone = "UTC";
  inout.offset = 0;
  return value;
}
} // namespace cf
