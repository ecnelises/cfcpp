// C time tags have a single ABI identity, including when a client has
// already forward-declared the tags before including the C++ header.
#ifndef PROVIDER
struct tm;
struct timespec;
#endif
#include <ctime>

namespace api {
#ifdef PROVIDER
std::tm shift(std::tm input, const std::timespec &by) {
  input.tm_sec += int(by.tv_sec);
  input.tm_min += int(by.tv_nsec / 1000000);
  return input;
}
std::timespec stamp(const std::tm *input) {
  return {input->tm_year, input->tm_yday};
}
#else
::tm shift(::tm, const ::timespec &);
::timespec stamp(const ::tm *);
#endif
} // namespace api

#ifndef PROVIDER
int main() {
  std::tm input{};
  input.tm_sec = 13;
  input.tm_min = 7;
  input.tm_year = 124;
  input.tm_yday = 256;
  auto result = api::shift(input, {9, 13000000});
  auto stamp = api::stamp(&result);
  if (stamp.tv_sec != 124 || stamp.tv_nsec != 256 || input.tm_sec != 13)
    return 1;
  return result.tm_sec + result.tm_min;
}
#endif
