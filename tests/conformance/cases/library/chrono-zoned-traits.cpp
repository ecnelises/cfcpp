/* cf-test
purpose = "A specialized zone handle supplies its own default and lookup rules."
clauses = ["time.zone.zonedtraits", "time.zone.zonedtime.ctor", "time.zone.zonedtime.members", "time.zone.zonedtime.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
using namespace std::chrono;

struct Handle {
  const time_zone *ptr;
  const time_zone *operator->() const { return ptr; }
  bool operator==(const Handle &) const = default;
};
namespace std::chrono {
template <> struct zoned_traits<Handle> {
  static Handle default_zone() { return {locate_zone("home").ptr}; }
  static Handle locate_zone(std::string_view name) {
    return {std::chrono::locate_zone(name == "home" ? "Asia/Tokyo"
                                                    : "Pacific/Honolulu")};
  }
};
} // namespace std::chrono
int main() {
  using Stamp = zoned_time<seconds, Handle>;
  Stamp x;
  Stamp y("away", local_seconds{});
  if (x.get_local_time().time_since_epoch() != hours(9) ||
      y.get_sys_time().time_since_epoch() != hours(10))
    return 1;
  auto z = x.get_time_zone();
  zoned_time a(z, sys_seconds{});
  static_assert(std::is_same_v<decltype(a), Stamp>);
  return a == x && x != y ? 42 : 2;
}
