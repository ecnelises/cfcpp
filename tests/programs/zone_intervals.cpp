#include <chrono>
#include <cstdio>
using namespace std::chrono;
namespace {
int check(const time_zone &zone, long long t, long long shift, long long save,
          const char *text, int boundary, long long wall, int result,
          long long first, long long second, long long gap) {
  auto clock = sys_seconds(seconds(t));
  auto info = zone.get_info(clock);
  if (info.offset.count() != shift || info.abbrev != text)
    return 1;
  if (info.save.count() != save)
    return 2;
  if (info.begin > clock || info.end <= clock)
    return 3;
  if ((boundary & 1) && info.begin != clock)
    return 4;
  if ((boundary & 2) && info.end != clock + seconds(1))
    return 5;
  auto point = zone.to_local(clock);
  if (point.time_since_epoch().count() != t + shift)
    return 6;
  local_seconds input{seconds(wall)};
  auto local = zone.get_info(input);
  if (local.result != result || local.first.offset.count() != first)
    return 7;
  if (result != local_info::unique && local.second.offset.count() != second)
    return 8;
  auto early = zone.to_sys(input, choose::earliest);
  auto late = zone.to_sys(input, choose::latest);
  if (result == local_info::nonexistent) {
    if (early != late || early != sys_seconds(seconds(gap)))
      return 9;
  } else if (early.time_since_epoch().count() != wall - first ||
             late.time_since_epoch().count() != wall - second)
    return 10;
  return 0;
}
} // namespace
int main() {
  const auto &db = get_tzdb();
  int i, boundary, result;
  long long t, offset, save, wall, first, second, gap;
  char name[16];
  int samples = 0;
  while (std::scanf("%d%lld%lld%lld%15s%d%lld%d%lld%lld%lld", &i, &t, &offset,
                    &save, name, &boundary, &wall, &result, &first, &second,
                    &gap) == 11) {
    auto &zone = db.zones.at(i);
    int err = check(zone, t, offset, save, name, boundary, wall, result, first,
                    second, gap);
    if (err) {
      auto info = zone.get_info(sys_seconds(seconds(t)));
      auto local = zone.get_info(local_seconds(seconds(wall)));
      std::printf("case %d check %d zone %s epoch %lld wall %lld\n", samples,
                  err, std::string(zone.name()).c_str(), t, wall);
      std::printf("expected %lld %lld %s local %d %lld %lld\n", offset, save,
                  name, result, first, second);
      std::printf("actual %lld %lld %s local %d %lld %lld\n",
                  info.offset.count(), info.save.count(), info.abbrev.c_str(),
                  local.result, local.first.offset.count(),
                  local.second.offset.count());
      return err;
    }
    ++samples;
  }
  std::printf("%d samples across %zu zones\n", samples, db.zones.size());
}
