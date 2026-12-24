#include <ctime>
int main() {
  std::timespec t{};
  if (!std::timespec_get(&t, TIME_MONOTONIC) || t.tv_nsec < 0 ||
      t.tv_nsec >= 1000000000)
    return 1;
  if (!std::timespec_getres(&t, TIME_MONOTONIC))
    return 2;
  return 42;
}
