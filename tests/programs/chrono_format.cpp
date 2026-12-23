#include <chrono>
#include <cstdio>
#include <format>
using namespace std::chrono;

int main() {
  long long epoch;
  char text[128];
  int count = 0;
  while (std::scanf("%lld%127s", &epoch, text) == 2) {
    sys_seconds instant{seconds(epoch)};
    auto offset = minutes((count * 239 % 105 - 48) * 15);
    seconds delta = offset;
    auto local = local_seconds{instant.time_since_epoch()} + offset + 123456us;
    auto actual =
        std::format("{0:%Y-%j;%G-%V-%u;%Y-%U-%w;%Y-%W-%w};{1:%FT%T%Ez}",
                    instant, local_time_format(local, nullptr, &delta));
    if (actual != text) {
      std::printf("case %d epoch %lld expected %s got %s\n", count, epoch, text,
                  actual.c_str());
      return 1;
    }
    ++count;
  }
  std::printf("%d dates\n", count);
}
