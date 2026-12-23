#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;

namespace {
int check(long long seconds_value, const char *text) {
  std::istringstream in(text);
  sys_days target{floor<days>(seconds(seconds_value))};
  year_month_day civil{target};
  for (auto format : {"%Y-%j", "%G-%V-%u", "%Y-%U-%w", "%Y-%W-%w"}) {
    year_month_day date;
    if (!(in >> parse(format, date)) || date != civil || in.get() != ';')
      return 1;
  }
  sys_time<microseconds> stamp;
  if (!(in >> parse("%FT%T%Ez", stamp)))
    return 2;
  auto expected =
      sys_time<microseconds>(microseconds(seconds_value * 1000000 + 123456));
  return stamp == expected ? 0 : 3;
}
} // namespace
int main() {
  long long seconds_value;
  char text[128];
  int count = 0;
  while (std::scanf("%lld%127s", &seconds_value, text) == 2) {
    int failure = check(seconds_value, text);
    if (failure) {
      std::printf("case %d check %d epoch %lld text %s\n", count, failure,
                  seconds_value, text);
      return failure;
    }
    ++count;
  }
  std::printf("%d dates\n", count);
}
