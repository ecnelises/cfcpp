#include <cstdio>
#include <ctime>

int main() {
  // The caller provides the transition rules in TZ. The two pairs
  // straddle a missing hour and distinguish the two repeated hours.
  std::time_t stamps[] = {1710064799, 1710064800, 1730622600, 1730626200};
  std::tm local[4];
  for (int i = 0; i < 4; ++i)
    if (std::localtime_r(&stamps[i], &local[i]) != &local[i])
      return 1;
  for (int i = 0; i < 4; ++i) {
    char text[80];
    if (!std::strftime(text, sizeof(text), "%F %T %Z %z", &local[i]))
      return 2;
    std::puts(text);
    if (std::mktime(&local[i]) != stamps[i])
      return 3;
  }
  std::tm partial;
  partial.tm_year = 124;
  partial.tm_mon = 2;
  partial.tm_mday = 10;
  partial.tm_hour = 3;
  partial.tm_min = 0;
  partial.tm_sec = 0;
  partial.tm_isdst = -1;
  if (std::mktime(&partial) != stamps[1] || partial.tm_wday != 0 ||
      partial.tm_yday != 69)
    return 4;
}
